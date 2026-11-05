# 架构

本文件回答：系统如何分层、模块之间如何依赖、一次请求如何走到数据源。

## 技术栈与运行形态

| 项目 | 内容 | 依据 |
| --- | --- | --- |
| 语言标准 | C++14 | `CMakeLists.txt` |
| 主程序 | 单个可执行文件 `banyan_simulator` | `src/CMakeLists.txt` |
| 事件循环 | libevent | `lib/daqbase_common/event_loop.cpp` |
| HTTP 服务 | cpp-httplib 0.10.3，独立线程 | `src/api_service.cpp` |
| TCP 服务 | libevent `evconnlistener` + `bufferevent` | `src/acceptor/tcp_acceptor.cpp`、`src/session/tcp_session.cpp` |
| 动态表达式 | 嵌入式 Python 3 + pybind11 2.9.1 | `src/data_provider/python_data_provider.cpp` |
| JSON | nlohmann/json 3.10.5 | `3rdparty/CMakeLists.txt` |
| 日志 | spdlog 1.9.2 | `src/main.cpp` |
| 部署 | systemd 服务或 Docker 镜像 | `systemd/banyan_simulator.service`、`docker/` |

- 进程启动后，主线程运行 libevent 事件循环，负责 TCP 连接与信号处理。
- HTTP 服务在独立线程中监听，通过 `SimulatorInterface` 回到 `Simulator` 操作数据。
- 所有数据保存在进程内存中，进程重启后恢复为配置初值。

## 分层图

```mermaid
flowchart TD
    A[main.cpp 入口] --> B[Simulator 编排]
    B --> C[Config 配置解析]
    B --> D[APIService HTTP 服务]
    B --> E[AcceptorFactory / Acceptor]
    B --> F[DataProviderFactory / DataProvider]
    E --> G[TcpAcceptor]
    G --> H[TcpSession]
    H --> I[SimulatorProtocol]
    I --> J[SimulatorInterface]
    D --> J
    J --> B
    F --> K[MemoryDataProvider]
    F --> L[PythonDataProvider]
    L --> M[嵌入式 Python 解释器]
    B --> N[EventLoop / Timer]
```

- 入口层：`src/main.cpp`，解析日志级别和配置路径，创建 `Simulator`。
- 编排层：`Simulator`，持有事件循环、HTTP 服务、监听器和数据源。
- 接入层：`APIService` 处理 HTTP，`TcpAcceptor`/`TcpSession`/`SimulatorProtocol` 处理 TCP。
- 数据层：`DataProvider` 及其 `memory`、`python` 实现。
- 基础层：`lib/daqbase_common` 提供事件循环、定时器和字符串工具，`3rdparty/` 提供外部库。

## 模块依赖关系

```mermaid
flowchart LR
    main[main.cpp] --> sim[Simulator]
    sim --> cfg[Config]
    sim --> api[APIService]
    sim --> af[AcceptorFactory]
    sim --> pf[DataProviderFactory]
    sim --> proto[SimulatorProtocol]
    sim --> loop[EventLoop]
    api --> iface[SimulatorInterface]
    proto --> iface
    iface -. 由 Simulator 实现 .-> sim
    af --> acc[Acceptor]
    acc --> sess[Session]
    acc --> tacc[TcpAcceptor]
    tacc --> tsess[TcpSession]
    tsess --> sess
    pf --> dp[DataProvider]
    dp --> mem[MemoryDataProvider]
    dp --> py[PythonDataProvider]
    loop --> ev[libevent]
    tacc --> ev
```

- `main.cpp → Simulator → 各子模块` 是唯一的主依赖方向。
- `APIService` 和 `SimulatorProtocol` 只依赖 `SimulatorInterface`，不直接包含 `Simulator`。
- `TcpAcceptor` 只依赖 `Acceptor`、`Session`、`Config`，不感知 `Simulator`；会话建立后的协议绑定由 `Simulator` 通过回调完成。
- `DataProvider` 不依赖接入层，两种实现互不依赖。
- 禁止循环依赖：接入层不得反向包含 `Simulator` 头文件，跨层交互统一走 `SimulatorInterface` 或回调。

## 关键数据流

### HTTP 请求

1. 客户端请求 `GET /providers/{provider}/{key}`，进入 `APIService` 注册的路由。
2. 路由拆分路径段，调用 `SimulatorInterface::get_providers_key`。
3. `Simulator` 加锁查找数据源，调用 `DataProvider::read`。
4. Python 数据源执行表达式并返回结果。
5. 结果被包装为 `{"code": 200, "body": ...}`。
6. `APIService` 把 `code` 写入 HTTP 状态码，把完整 JSON 写入响应体。

### TCP 请求

1. 客户端连接 TCP 端口，`evconnlistener` 回调创建 `TcpSession`。
2. `Simulator` 在会话加入时创建 `SimulatorProtocol`，并绑定读、写、改名回调。
3. 会话读到字节后交给协议层，协议按 `\r\n` 分帧并缓存未完成数据。
4. 每帧解析为 JSON，按 `cmd` 分发到 `SimulatorInterface` 的对应方法。
5. 响应序列化为一行 JSON，追加 `\r\n` 后写回连接。

### Python 表达式求值

1. `PythonDataProvider::read` 在首次调用时启动进程级 Python 解释器，并导入内嵌模块 `simulator`。
2. 每次读取创建 `ExprManager`，并把所有数据的 `updated` 标记清零。
3. `expr.calc(key)` 命中已计算值则直接返回，否则执行该 key 对应的表达式。
4. 表达式不含 `expr.set` 时，被包装为 `expr.set(<表达式>)` 执行；含 `expr.set` 时原样执行。
5. `expr.set(value)` 把值写到当前计算栈顶的 key。
6. 表达式异常时记录警告，该值为 `null`，本次读取返回失败。

## 外部依赖与边界

| 依赖 | 用途 | 引入位置 |
| --- | --- | --- |
| libevent | 事件循环、监听、缓冲读写、定时器 | `cmake/FindLibevent.cmake` |
| Python 3 | 执行模拟表达式 | `src/CMakeLists.txt` |
| pybind11 | 嵌入解释器并暴露 `ExprManager` | `3rdparty/pybind11-2.9.1` |
| cpp-httplib | HTTP 服务端 | `3rdparty/cpp-httplib-0.10.3` |
| nlohmann/json | 配置、协议、API 的 JSON 处理 | `3rdparty/nlohmann-json-3.10.5` |
| spdlog | 日志 | `3rdparty/spdlog-1.9.2` |
| Boost headers | `boost::noncopyable` | `install_dev_deps.sh` |

- 输入边界：配置文件 `simulator.json` 是唯一的外部数据输入。
- 输出边界：HTTP 端口和 TCP 端口，端口由配置决定，默认 6340 和 6341。
- 无数据库、消息队列或外部服务调用；运行状态仅在内存中。
- 操作系统边界：依赖 Linux 套接字、libevent 和 systemd，目标平台为 amd64 与 armv7。

## 构建与部署形态

- 根 `CMakeLists.txt` 依次加入 `3rdparty`、`lib`、`src`，并配置安装与 DEB 打包。
- 安装前缀为 `/usr`，程序安装到 `/usr/local/banyan/simulator`，配置和 CLI 一并安装。
- systemd 单元以 `conf/simulator.json` 启动，失败后 5 秒重启。
- Docker 镜像暴露 6340 和 6341，默认执行 `banyan_simulator`。
- 具体命令见 [README.md](../README.md) 与 [Makefile](../Makefile)。
