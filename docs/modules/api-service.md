# APIService 模块

本文件回答：HTTP 服务如何启动、暴露了哪些路由、请求如何映射到 `SimulatorInterface`。

## 职责

- 在独立线程中运行 cpp-httplib 服务端。
- 注册 REST 路由，把请求参数转换为 `SimulatorInterface` 调用。
- 把统一 JSON 包装转换为 HTTP 响应。
- 记录每条请求的方法、路径和响应状态。
- 源文件：`src/api_service.h`、`src/api_service.cpp`。

## 关键接口

| 接口 | 行为 |
| --- | --- |
| `bool init(config, simulator)` | 创建服务端、注册路由、解析监听地址、启动线程并等待服务就绪 |
| `void deinit()` | 停止服务并等待线程结束 |

- `init` 按 `:` 拆分 `apiService.listen`，必须得到 host 和 port 两段。
- 启动后最多等待 30 次、每次 100 毫秒，确认 `is_running()` 为真，否则返回 `false`。
- 响应状态码取 JSON 的 `code` 字段，响应体为完整 JSON，类型为 `application/json`。

## 路由

路径中的 `(.+)` 由 `req.matches[1]` 捕获，再按 `/` 拆分。`/providers` 后的第一段是数据源名，第二段是 key。

| 方法 | 路径 | 请求体 | 调用 |
| --- | --- | --- | --- |
| GET | `/acceptors` | 无 | `get_acceptors` |
| GET | `/sessions` | 无 | `get_sessions` |
| GET | `/sessions/{id}` | 无 | `get_sessions(id)` |
| GET | `/providers` | 无 | `get_providers` |
| GET | `/providers/{provider}` | 无 | `get_providers(provider)` |
| GET | `/providers/{provider}/{key}` | 无 | `get_providers_key(provider, key)` |
| PUT | `/providers/{provider}` | `{"data": {key: value, ...}}` | `put_providers` |
| PUT | `/providers/{provider}/{key}` | `{"data": value}` | `put_providers_key` |
| POST | `/providers/{provider}` | `{"type": "...", "data": {key: value, ...}}` | `post_providers` |
| POST | `/providers/{provider}/{key}` | `{"data": value}` | `post_providers_key` |
| POST | `/action/sessions/{id}` | `{"action": "close"}` | `post_action_sessions` |
| DELETE | `/providers/{provider}` | 无 | `delete_providers` |
| DELETE | `/providers/{provider}/{key}` | 无 | `delete_providers_key` |
| DELETE | `/sessions/{id}` | 无 | `delete_sessions` |

- POST 单个数据源时，`type` 字段可省略；省略时按空类型创建，只有数据源已存在才可能成功。
- 路由处理中的 JSON 解析异常由 cpp-httplib 捕获，返回 500，并把异常文本写入 `EXCEPTION_WHAT` 响应头。
- 数据源和会话的业务错误码由 `Simulator` 返回，不经 HTTP 层改写。

## 依赖

- `httplib`：HTTP 服务端实现，来自 `3rdparty/cpp-httplib-0.10.3`。
- `Config::ApiServiceConfig`：监听地址，见 [config.md](config.md)。
- `SimulatorInterface`：业务调用入口，见 [simulator.md](simulator.md)。
- `StringUtils::split`：拆分监听地址和路径，见 [../common/daqbase-common.md](../common/daqbase-common.md)。
- `utils.h`：`result_wrapper`、`error_wrapper` 的响应格式。
- 第三方：nlohmann/json、spdlog、boost noncopyable。
