# Config 模块

本文件回答：`simulator.json` 有哪些字段、如何被解析、解析失败会怎样。

## 职责

- 读取并校验模拟器配置文件。
- 把 JSON 拆成 HTTP 服务、监听器和数据源三部分配置。
- 为 `Simulator`、`APIService`、`AcceptorFactory`、`DataProviderFactory` 提供强类型配置结构。
- 源文件：`src/config.h`、`src/config.cpp`。

## 关键接口

| 接口 | 返回 |
| --- | --- |
| `bool load(file_name)` | 解析成功返回 `true`，打开失败、解析失败或字段缺失返回 `false` |
| `get_api_service_config()` | `ApiServiceConfig{listen}` |
| `get_acceptors_config()` | `vector<AcceptorConfig{type, listen}>` |
| `get_provider_config()` | `map<name, ProviderConfig{name, type, data}>` |

- 读取失败时记录错误日志，不抛异常给调用方。
- 解析使用 nlohmann/json 的 `at()`，字段缺失会抛异常并被捕获为加载失败。

## 配置结构

```json
{
  "apiService": { "listen": "0.0.0.0:6340" },
  "acceptors": [{ "type": "tcp", "listen": "0.0.0.0:6341" }],
  "provider": {
    "<name>": {
      "type": "memory | python",
      "data": { "<key>": "<value 或表达式>" }
    }
  }
}
```

| 字段 | 类型 | 必需 | 说明 |
| --- | --- | --- | --- |
| `apiService.listen` | string | 是 | HTTP 监听地址，格式 `host:port` |
| `acceptors` | array | 是 | 监听器列表，元素含 `type` 和 `listen` |
| `acceptors[].type` | string | 是 | 监听器类型，当前支持 `tcp` |
| `acceptors[].listen` | string | 是 | TCP 监听地址，格式 `host:port` |
| `provider` | object | 是 | 数据源映射，键为数据源名 |
| `provider.<name>.type` | string | 是 | 数据源类型，支持 `memory`、`python` |
| `provider.<name>.data` | object | 是 | key 到值的映射 |

- `data` 中的值保持原始 JSON 类型，由数据源决定解释方式。
- `memory` 数据源把值当常量使用。
- `python` 数据源把字符串当表达式，其他类型按规则转换，见 [data-provider.md](data-provider.md)。

## 默认配置内容

`conf/simulator.json` 定义了 HTTP 6340、TCP 6341 和 12 个数据源。

| 数据源 | 类型 | key 数量 |
| --- | --- | --- |
| `p1` | python | 21 |
| `p2` | python | 56 |
| `m1` | memory | 4 |
| `die-casting` | python | 69 |
| `manufacture` | python | 74 |
| `cnc` | python | 40 |
| `sz-sales` | python | 83 |
| `box` | python | 122 |
| `energy` | python | 20 |
| `semi` | python | 63 |
| `gulaite` | python | 41 |
| `welder` | python | 27 |

- `m1` 是内存数据源示例，包含整数、浮点、字符串和 `null` 四种值。
- 其余数据源都使用 Python 表达式，覆盖不同设备或业务场景的字段。
- 新增数据源只需在 `provider` 下增加配置，不需要改代码。

## 依赖

- nlohmann/json：读取和解析配置。
- spdlog：记录加载错误。
- 使用方：[simulator.md](simulator.md)、[api-service.md](api-service.md)、[acceptor-session.md](acceptor-session.md)、[data-provider.md](data-provider.md)。
