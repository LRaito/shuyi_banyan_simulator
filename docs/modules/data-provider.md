# DataProvider 模块

本文件回答：模拟数据如何存储和读取，两种数据源有什么区别，Python 表达式如何求值。

## 职责

- 定义统一数据源接口：加载、创建、读取、修改、删除、序列化。
- `MemoryDataProvider` 保存常量 JSON 数据。
- `PythonDataProvider` 为每个 key 保存一条 Python 表达式，读取时求值。
- 由 `DataProviderFactory` 按配置中的 `type` 创建。
- 源文件：`src/data_provider/`。

## 关键接口

### 统一接口

| 接口 | 说明 |
| --- | --- |
| `load(config)` | 用配置初始化数据源 |
| `create(datas)` | 写入一组 key/value |
| `read(datas)` | 按入参 key 填充 value，返回是否全部成功 |
| `update(datas)` | 修改已存在的 key，缺失 key 时返回失败 |
| `remove(keys)` | 删除 key，缺失 key 时返回失败 |
| `to_json()` | 输出数据源快照 |

- 数据项由 `DataPair{key, value}` 表示，见 `src/data_pair.h`。
- 读取时缺失的 key 返回 `null`，并使整次读取返回 `false`。

### MemoryDataProvider

- `load` 直接复制配置中的数据。
- `create` 无条件写入或覆盖 key。
- `update` 只修改已存在的 key，不新增。
- `to_json` 输出 `{"type": "memory", "data": {...}}`。
- 适合固定值、枚举值和不需要计算的场景，例如配置中的 `m1`。

### PythonDataProvider

- 每个 key 保存三部分：表达式 `expr`、最近值 `value`、本次读取是否已计算 `updated`。
- `load` 把配置值转换为表达式，`m_counter` 归零，`m_timestamp` 记录加载时刻。
- `create` 写入表达式并把值重置为 `null`。
- `update` 只替换表达式，值在下次读取时重新计算。
- `remove` 删除 key 及其表达式。
- `to_json` 先重新计算全部 key，再输出 `{"type": "python", "data": {...}, "expr": {...}}`。

## Python 求值机制

### 配置值到表达式的转换

| JSON 值 | 表达式 |
| --- | --- |
| 字符串 | 原样作为表达式 |
| `null` | `None` |
| 布尔 | `True` 或 `False` |
| 数字、数组、对象 | JSON 序列化文本 |

### 解释器与模块

- 首次读取时创建进程级 Python 解释器，之后复用。
- 内嵌模块名为 `simulator`，暴露 `ExprManager`。
- `read` 每次创建 `ExprManager`，计算完成后由 `free()` 清理。

### 表达式可用的对象

| 写法 | 作用 |
| --- | --- |
| `expr.calc(key)` | 返回 key 的值；未计算过则执行其表达式 |
| `expr.calc('$counter')` | 该数据源的计数器，每次调用加一 |
| `expr.calc('$second')` | 从数据源加载时刻到现在的秒数 |
| `expr.calc('$time')` | 当前 Unix 时间戳，单位秒 |
| `expr.get(key)` | 读取 key 的当前值，不存在返回 `None` |
| `expr.set(value)` | 把值赋给当前正在计算的 key |

### 执行规则

- 表达式不含 `expr.set` 时，实际执行 `expr.set(<表达式>)`。
- 表达式含 `expr.set` 时，按多行语句原样执行。
- 同一次读取中，同一 key 只计算一次，后续读取 `updated` 缓存。
- 表达式抛异常时记录警告，该值为 `null`，本次读取返回失败。
- 表达式可以调用其他 key，形成依赖链，例如 `expr.calc('加工数')`。

### 示例

配置片段来自 `conf/simulator.json` 的 `p1`：

- `tick` 的表达式是 `expr.calc('$second')%45`。
- `state` 根据 `tick` 计算 0 到 3 的状态码，并用 `expr.set` 返回。
- `state_str` 用状态码从数组中取中文描述。

## 依赖

- pybind11 embed：嵌入 Python 解释器，来自 `3rdparty/pybind11-2.9.1`。
- pybind11_json：JSON 与 Python 对象互转，来自 `3rdparty/pybind11_json`。
- Python 3 运行库：由 `src/CMakeLists.txt` 的 `find_package(PythonLibs 3 ...)` 提供。
- nlohmann/json：数据项与快照格式。
- `StringUtils::starts_with`：判断 `$` 内置变量，见 [../common/daqbase-common.md](../common/daqbase-common.md)。
- spdlog：异常与性能日志。
- 配置结构见 [config.md](config.md)，调用入口见 [simulator.md](simulator.md)。
