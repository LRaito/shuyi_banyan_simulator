# Acceptor 与 Session 模块

本文件回答：TCP 端口如何监听、连接如何表示、会话如何读写和断开。

## 职责

- `Acceptor`：持有某个监听的连接会话集合，负责增删和查找。
- `TcpAcceptor`：基于 libevent 监听 TCP 端口，接受连接并创建 `TcpSession`。
- `Session`：会话抽象，定义 id、读写、断连和回调接口。
- `TcpSession`：用 `bufferevent` 实现 TCP 会话。
- 源文件：`src/acceptor/`、`src/session/`。

## 关键接口

### 工厂与监听

| 接口 | 行为 |
| --- | --- |
| `AcceptorFactory::create(base, config)` | 按 `config.type` 创建监听器，当前只支持 `tcp` |
| `TcpAcceptor::init(base, config)` | 解析 `listen` 为 `host:port`，创建监听并开始接受连接 |
| `TcpAcceptor::to_json()` | 输出 `type`、`listen` 和 `sessions` |

- `listen` 必须能按 `:` 拆成两段，否则初始化失败。
- 地址通过 `inet_pton(AF_INET, ...)` 解析，只支持 IPv4。
- 监听失败时，等待 5 秒后自动重试。
- 监听套接字使用 `LEV_OPT_CLOSE_ON_FREE` 和 `LEV_OPT_REUSEABLE`。

### 会话集合

| 接口 | 行为 |
| --- | --- |
| `add_session(session)` | 加入集合，并触发 `on_session_added` 回调 |
| `get_session(id)` | 按 id 查找，未找到返回空指针 |
| `remove_session(id)` | 从集合移除，销毁会话对象 |
| `set_on_session_added(callback)` | 设置新会话回调，由 `Simulator` 绑定协议 |

### 会话

| 接口 | 行为 |
| --- | --- |
| `get_id()` / `set_id(id)` | 读取或修改会话 id，修改时触发 `on_id_changed` |
| `action("close")` | 断开当前会话并返回 200 |
| `action(其他)` | 返回 500，`unsupported action` |
| `write/read/peek/remove/bytes_avariable` | 字节流读写与缓冲操作 |
| `set_on_read_ready(callback)` | 设置可读回调 |
| `connect` 事件 | 连接断开、出错或超时时调用 `disconnect()` |

- 会话 id 由静态计数器生成，从 `0` 开始递增。
- `TcpSession` 构造时创建 `bufferevent` 并启用读写事件。
- 销毁 `TcpSession` 时禁用事件、关闭文件描述符并释放 `bufferevent`。
- `disconnect()` 从所属监听器的会话集合中移除自己。

## 会话与协议的连接方式

- `TcpAcceptor` 接受连接后创建 `TcpSession`，会话加入集合时回调 `Simulator`。
- `Simulator` 在回调中创建 `SimulatorProtocol`，并把会话读事件、写回和改名事件接到协议对象。
- 监听器和会话不直接依赖 `Simulator`，只通过回调交互。

## 依赖

- libevent：`evconnlistener`、`bufferevent`、事件循环。
- `Config::AcceptorConfig`：监听类型与地址，见 [config.md](config.md)。
- `Timer::single_shot`：监听失败后的延迟重试，见 [../common/daqbase-common.md](../common/daqbase-common.md)。
- `sockaddr_to_string`：把对端地址格式化为 `ip:port`，见 `src/utils.cpp`。
- 第三方：nlohmann/json、spdlog、boost noncopyable。
