# Simulator 模块

本文件回答：`Simulator` 如何加载配置、创建监听器与数据源、实现对外操作，以及它的生命周期。

## 职责

- 程序编排中心，由 `src/main.cpp` 创建并调用 `load`、`exec`。
- 持有主线程 `EventLoop`、独立线程的 `APIService`、监听器列表和 data provider 映射。
- 实现 `SimulatorInterface`，同时服务 HTTP 与 TCP 两个入口。
- 管理会话与协议的绑定：会话建立时创建 `SimulatorProtocol`，并连接读写回调。
- 负责数据源的新增、读取、修改、删除和枚举。
- 源文件：`src/simulator.h`、`src/simulator.cpp`。

## 关键接口

### 生命周期

| 接口 | 行为 |
| --- | --- |
| `bool load(path)` | 先 `unload()`，再解析配置、初始化 HTTP 服务、创建全部监听器和数据源；任一步失败返回 `false` |
| `void reload()` | 用最近一次加载的路径重新执行 `load` |
| `void unload()` | 依次清空数据源、清空监听器、停止 HTTP 服务 |
| `int exec()` | 注册 `SIGTERM`、`SIGINT` 退出回调，进入 libevent 事件循环 |

- `load` 创建监听器时，通过 `Acceptor::set_on_session_added` 注册回调。
- 回调内创建 `SimulatorProtocol`，并绑定 `on_write_data`、`on_read_ready`、`on_id_changed`。
- `reload()` 只在内部调用 `load`，当前代码中没有调用点。

### 对外操作

所有操作返回统一 JSON 包装，成功为 `{"code": 200, "body": ...}`，失败为 `{"code": <错误码>, "error": "..."}`。

| 接口 | 说明 |
| --- | --- |
| `get_acceptors()` | 返回监听器列表，监听器内含会话列表 |
| `get_sessions()` | 汇总所有监听器下的会话 |
| `get_sessions(id)` | 按会话 id 查询，未找到返回 404 |
| `get_providers()` | 返回全部数据源及其数据 |
| `get_providers(provider)` | 返回单个数据源，未找到返回 404 |
| `get_providers_key(provider, key)` | 读取单个 key，读取失败返回 500 |
| `put_providers(provider, datas)` | 批量修改已存在的 key |
| `put_providers_key(provider, data)` | 修改单个已存在的 key |
| `post_providers(provider, type, datas)` | 数据源不存在时按 `type` 创建；已存在时向其中写入 key |
| `post_providers_key(provider, data)` | 向已存在的数据源写入单个 key |
| `delete_providers(provider)` | 删除整个数据源，未找到返回 404 |
| `delete_providers_key(provider, key)` | 删除单个 key |
| `delete_sessions(id)` | 断开指定会话 |
| `post_rename_sessions(id, new_id)` | 修改会话 id，新 id 已存在时返回 500 |
| `post_action_sessions(id, action)` | 对会话执行动作，当前支持 `close` |

- 除 `get_sessions()` 外，对外操作都用 `m_mutex` 串行化。
- `get_sessions()` 复用 `get_acceptors()` 的结果，加锁发生在后者内部。
- 数据源操作的具体语义由 `DataProvider` 实现决定，见 [data-provider.md](data-provider.md)。

## 依赖

- `Config`：解析 `simulator.json`，见 [config.md](config.md)。
- `APIService`：HTTP 服务，见 [api-service.md](api-service.md)。
- `AcceptorFactory`、`Acceptor`、`TcpSession`：监听与会话，见 [acceptor-session.md](acceptor-session.md)。
- `SimulatorProtocol`：TCP 协议处理，见 [simulator-protocol.md](simulator-protocol.md)。
- `DataProviderFactory`、`DataProvider`：数据源，见 [data-provider.md](data-provider.md)。
- `EventLoop`、`Session::write`：事件循环与响应写回，见 [../common/daqbase-common.md](../common/daqbase-common.md)。
- `utils.cpp`：`result_wrapper`、`error_wrapper` 响应包装。
- 第三方：nlohmann/json、boost noncopyable、spdlog。

## 会话绑定细节

- `on_read_ready` 读取当前可读的全部字节，追加到协议缓冲区。
- `on_write_data` 直接调用 `Session::write` 写回客户端。
- `on_id_changed` 把新 id 同步给协议对象。
- 协议对象由 `std::shared_ptr` 捕获在会话回调中，随会话销毁而释放。
