# SimulatorProtocol 模块

本文件回答：TCP 连接上的数据如何分帧、支持哪些命令、响应如何写回。

## 职责

- 维护单个会话的读缓冲区，按 `\r\n` 切分数据包。
- 解析每帧 JSON，按 `cmd` 分发到 `SimulatorInterface`。
- 把结果序列化为一行 JSON 并追加 `\r\n` 写回。
- 随会话创建，随会话销毁。
- 源文件：`src/simulator_protocol.h`、`src/simulator_protocol.cpp`。

## 关键接口

| 接口 | 行为 |
| --- | --- |
| `read_data(data)` | 追加到读缓冲，循环取帧并处理；空输入直接返回 |
| `write_data(data)` | 通过 `m_on_write_data` 回调写回连接 |
| `set_on_write_data(callback)` | 设置写回回调，由 `Simulator` 绑定到 `Session::write` |
| `set_session_id(id)` | 会话改名后同步协议内保存的 id |

- 分帧只识别 `\r\n`，不识别单独的 `\n`。
- 一次读可能包含多帧，处理函数会循环到没有完整帧为止。
- 不足一帧的剩余数据留在 `m_read_buffer`，等待下次读取。

## 命令

请求体为单行 JSON，响应为 `{"code": ..., "body": ...}` 或 `{"code": ..., "error": ...}`。

| `cmd` | 必需字段 | 行为 |
| --- | --- | --- |
| `get_id` | 无 | 返回当前会话 id |
| `put_id` | `id` | 修改当前会话 id |
| `get_datas` | `provider` | 返回该数据源的全部数据；Python 数据源同时返回表达式 |
| `get_data` | `provider`、`key` | 返回单个 key 的值 |
| `put_data` | `provider`、`key`、`data` | 写入或覆盖该 key |
| `put_datas` | `provider`、`datas` | 批量写入；`datas` 为 `{key: value}` 对象 |

- 数据源不存在时，`get_datas`、`get_data`、`put_data` 返回 404。
- `put_data` 和 `put_datas` 对 Python 数据源写入的是表达式，不是计算结果。
- `put_datas` 固定以 `python` 类型创建数据源，但数据源已存在时只写入 key，不改变类型。
- 未知命令返回 404，错误信息为 `unknown cmd: <cmd>`。
- JSON 解析或字段缺失异常返回 500，错误信息包含异常文本。

## 协议示例

请求：

```text
{"cmd":"get_data","provider":"p1","key":"设备状态"}\r\n
```

响应：

```text
{"body":{"data":2},"code":200}\r\n
```

- 字段顺序由 nlohmann/json 序列化决定，客户端不应依赖顺序。
- 新会话 id 由 `Session` 构造时自动生成，可通过 `put_id` 改为业务标识。

## 依赖

- `SimulatorInterface`：全部数据的读写入口，见 [simulator.md](simulator.md)。
- `utils.h`：`result_wrapper`、`error_wrapper` 响应格式。
- 第三方：nlohmann/json、spdlog。
- 读写回调由 [simulator.md](simulator.md) 在会话加入时绑定。
