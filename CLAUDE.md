# banyan_simulator

本文件回答：这个项目是什么、代码放在哪里、从哪里开始读。运行命令以 [README.md](README.md) 为准，实现细节见 [docs/README.md](docs/README.md)。

## 项目是什么

- 工业设备数据模拟器，为 banyan 工程提供联调与演示用的模拟数据。
- 同时提供两套对外接口：HTTP REST API 与 TCP 行协议。
- 数据由配置文件定义，支持内存常量和 Python 表达式两种数据源。
- 单进程程序，安装后由 systemd 服务 `banyan_simulator.service` 管理。

## 目录地图

| 路径 | 作用 |
| --- | --- |
| `src/` | 主程序：入口、Simulator 编排、HTTP 服务、TCP 会话、协议、数据源、配置解析 |
| `src/acceptor/` | 监听器抽象与 TCP 实现 |
| `src/session/` | 连接会话抽象与 TCP 实现 |
| `src/data_provider/` | 数据源抽象、内存实现、Python 实现 |
| `lib/daqbase_common/` | 公共基础库：EventLoop、Timer、字符串工具 |
| `3rdparty/` | 第三方依赖源码，不在本项目内修改 |
| `conf/simulator.json` | 默认配置，定义 HTTP/TCP 监听和全部模拟数据 |
| `cli/simulator_cli.py` | Python 命令行客户端，通过 HTTP 调用模拟器 |
| `cmake/` | CMake 查找模块与交叉编译工具链 |
| `docker/`、`systemd/` | 镜像构建文件与 systemd 服务单元 |
| `docs/` | 架构与模块文档 |

## 运行入口

- 可执行文件：`banyan_simulator`，入口为 `src/main.cpp`。
- 配置路径：默认 `/usr/local/banyan/simulator/conf/simulator.json`，可用第一个命令行参数覆盖。
- 构建、启动和 CLI 调试命令见 [README.md](README.md)。
- 构建与打包目标见 [Makefile](Makefile) 和 `build_x86.sh`、`build_arm.sh`。

## 关键约定

- 配置驱动：`acceptors[].type` 与 `provider.<name>.type` 决定实现类，由对应 Factory 创建。
- 业务调用统一经过 `SimulatorInterface`，HTTP 与 TCP 两个入口都依赖该接口，不直接依赖 `Simulator`。
- 对外响应统一为 JSON：成功为 `{"code": 200, "body": ...}`，失败为 `{"code": <错误码>, "error": "..."}`。
- HTTP 响应状态码直接取 JSON 中的 `code` 字段。
- 数据源接口统一为 `load/create/read/update/remove/to_json`，见 `src/data_provider/data_provider.h`。
- Python 数据源通过 pybind11 嵌入解释器，表达式借用 `expr.get/expr.calc/expr.set`。
- 日志使用 spdlog，级别由环境变量 `log_level` 控制。
- 语言标准为 C++14，由根 `CMakeLists.txt` 指定。

## 文档导航

- 文档索引：[docs/README.md](docs/README.md)
- 架构、分层与数据流：[docs/architecture.md](docs/architecture.md)
- 协作与提交规则：[AGENTS.md](AGENTS.md)
