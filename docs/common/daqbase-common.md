# daqbase-common 公共库

本文件回答：主程序复用了哪些基础能力，这些能力对外提供什么接口。

## 职责

- 提供事件循环和定时器封装，隔离 libevent 的原始接口。
- 提供字符串处理工具。
- 编译为静态库 `daqbase-common`，被 `src/` 链接。
- 源目录：`lib/daqbase_common/`。

## 关键接口

### EventLoop

| 接口 | 行为 |
| --- | --- |
| `EventLoop()` | 创建 `event_base` |
| `loop()` | 以 `EVLOOP_NO_EXIT_ON_EMPTY` 运行，直到调用 `loop_break()` |
| `loop_once()` | 处理一轮事件后退出 |
| `loop_dispatch()` | 运行到没有挂起事件 |
| `loop_break()` | 请求退出循环 |
| `base()` | 返回底层 `event_base*` |
| 析构 | 退出循环并释放 `event_base` |

- 主程序在 `Simulator::exec()` 中调用 `loop()`，并用信号事件触发 `loop_break()`。

### Timer

| 接口 | 行为 |
| --- | --- |
| `Timer(base)` | 创建定时事件，默认非单次、未启动 |
| `single_shot(base, msec, callback)` | 静态方法，延迟执行一次回调后自动释放 |
| `start(msec)` / `start()` | 设置间隔并启动或重启 |
| `stop()` | 停止定时器 |
| `add_callback(callback)` | 添加超时回调，回调参数为 `Timer*` |
| `set_single_shot(bool)` | 设置是否只触发一次 |
| `delete_later()` | 标记在本次回调结束后删除对象 |

- `TcpAcceptor` 在监听失败后使用 `single_shot` 延迟 5 秒重试。
- 定时器基于 `EV_PERSIST` 和 `EV_TIMEOUT`。

### StringUtils

| 接口 | 行为 |
| --- | --- |
| `split(s, tokens, delimiters)` | 按分隔符集合拆分，结果写入 `tokens` |
| `starts_with(s, prefix)` | 判断前缀 |
| `ends_with(s, suffix)` | 判断后缀 |

- 全部为头文件内联函数，无链接依赖。
- `split` 被用于拆分监听地址和 HTTP 路径。
- `starts_with` 被用于识别 Python 表达式的 `$` 内置变量。

## 依赖

- libevent：事件循环、定时器和事件接口。
- 构建：`lib/daqbase_common/CMakeLists.txt` 创建静态库，并链接 `Libevent::Libevent`。
- 头文件目录对使用方公开；编译选项 `-Wall -Wextra` 仅用于该库自身。
- 使用方：[simulator.md](../modules/simulator.md)、[acceptor-session.md](../modules/acceptor-session.md)、[api-service.md](../modules/api-service.md)、[simulator-protocol.md](../modules/simulator-protocol.md)、[data-provider.md](../modules/data-provider.md)。
