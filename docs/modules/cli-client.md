# CLI 客户端模块

本文件回答：命令行客户端怎么用、支持哪些命令、请求如何对应到 HTTP API。

## 职责

- 通过 HTTP 调用运行中的模拟器，用于调试、查询和操作。
- 把响应格式化为终端表格，中文按两列宽度对齐。
- 提供一次性命令模式，接收 base URL、函数名和参数。
- 源文件：`cli/simulator_cli.py`。

## 关键接口

### 启动方式

```text
./simulator_cli.py <base_url> <function> [args...]
```

- 第一个参数是模拟器地址，例如 `http://localhost:6340`。
- 第二个参数是函数名，由 `ConsoleCli.call` 反射调用同名方法。
- 函数返回 `code == 200` 时进程退出码为 `0`，否则为 `1`。
- 不带参数或参数不足时打印用法并以 `1` 退出。

### 命令

`usage()` 中列出的命令：

| 命令 | 参数 | 说明 |
| --- | --- | --- |
| `get_acceptors` | 无 | 查询监听器列表 |
| `get_sessions` | 可选 `id` | 查询全部会话或单个会话 |
| `get_providers` | 可选 `provider` | 查询全部数据源或单个数据源 |
| `get_providers_key` | `provider`、`key` | 查询单个变量值 |
| `delete_sessions` | `id` | 删除指定会话 |

类中还提供以下方法，可被同名命令直接调用：

| 方法 | 说明 |
| --- | --- |
| `put_providers` | 批量修改数据源中的 key |
| `put_providers_key` | 修改单个 key |
| `post_providers` | 创建数据源或批量写入 key |
| `post_providers_key` | 向数据源写入单个 key |
| `delete_providers` | 删除整个数据源 |
| `delete_providers_key` | 删除单个 key |
| `post_action_session` | 向会话发送动作请求 |

- 方法名与 C++ 端 `SimulatorInterface` 的接口名基本对应，动作方法名称为 `post_action_session`。
- 路径参数使用 `urllib.parse.quote_plus` 编码，支持中文 key。

### 响应处理

- 正常响应直接调用 `response.json()`。
- JSON 解析失败时，返回 `{"code": <HTTP 状态码>, "error": <EXCEPTION_WHAT 头>}`。
- `format_output` 按函数名选择表格列，例如数据源列表显示 Provider、Type、变量数。
- 查询单个数据源时，若有 `expr` 字段则同时显示变量名、值、表达式三列。

## 请求配置

- `SimulatorCli.Requests` 封装 `get`、`put`、`post`、`delete`。
- 默认配置包含 `timeout` 和空 `proxies`。
- 构造 `SimulatorCli` 时可传入自定义配置覆盖默认值。

## 依赖

- Python 3。
- `requests`：HTTP 客户端。
- `urllib.parse.quote_plus`：路径编码。
- `cmd.Cmd`：`ConsoleCli` 的基类。
- 服务端路由见 [api-service.md](api-service.md)。
- 运行示例见 [README.md](../../README.md)。
