# AGENTS

本文件回答：在本仓库工作时必须遵守哪些行为规则，以及改代码后要同步更新哪些文档。

## 开始前阅读

1. [CLAUDE.md](CLAUDE.md)：项目定位与目录地图。
2. [docs/architecture.md](docs/architecture.md)：分层、模块依赖和数据流。
3. 目标模块对应的 `docs/modules/*.md`。

## 提交规范

- 使用约定式提交前缀：`feat:`、`fix:`、`chore:`、`docs:`、`refactor:`、`test:`。
- 前缀后用中文简述改动，例如 `feat: welder焊接机`。
- 一次提交只做一件事，不混入无关格式化。
- 发布提交使用 `chore: release v<版本>`，并同步根 `CMakeLists.txt` 中的 `project(... VERSION ...)`。
- 默认分支为 `master`；改动在功能分支完成，合并前保持分支可构建。
- 提交或推送只在用户明确要求时执行。

## 禁止操作

- 不修改 `3rdparty/` 下的第三方源码，只通过 CMake 引用。
- 不删除或随意改写 `conf/simulator.json` 中已有的模拟数据示例。
- 不提交 `build*`、`cmake-build*` 等构建产物。
- 不手工修改已生成的 `.deb` 包，打包统一走 `Makefile` 目标。
- 不在未声明依赖的情况下引入新的系统库或第三方库。
- 不把运行命令复制到多个文档，统一链接 [README.md](README.md)。

## 代码约定

- 头文件使用 `#pragma once` 和 Doxygen 文件头，沿用现有格式。
- 成员变量使用 `m_` 前缀。
- 不可拷贝的类继承 `boost::noncopyable` 或显式 `= delete`。
- 初始化与加载类操作返回 `bool`，失败打日志并返回，不向调用方抛异常。
- 新增 Acceptor 或 DataProvider 类型时，同时修改对应 Factory 和配置解析说明。
- 日志消息带类名或模块名前缀，便于定位。

## 文档更新规则

| 代码变化 | 需要更新的文档 |
| --- | --- |
| 新增或删除模块、改变模块依赖 | [docs/architecture.md](docs/architecture.md) 和 [docs/README.md](docs/README.md) |
| 修改模块职责、关键接口或依赖 | 对应 `docs/modules/*.md` |
| 修改公共库能力 | [docs/common/daqbase-common.md](docs/common/daqbase-common.md) |
| 修改配置字段或解析规则 | [docs/modules/config.md](docs/modules/config.md) |
| 修改 HTTP 路由或请求体 | [docs/modules/api-service.md](docs/modules/api-service.md) 与 [docs/modules/cli-client.md](docs/modules/cli-client.md) |
| 修改 TCP 命令 | [docs/modules/simulator-protocol.md](docs/modules/simulator-protocol.md) |
| 修改运行或构建命令 | [README.md](README.md) |
| 修改提交或协作规则 | 本文件 |

## 验证

- 构建入口见 [Makefile](Makefile) 和 `build_x86.sh`、`build_arm.sh`。
- 修改 C++ 后至少完成一次本机构建。
- 修改 HTTP 或 TCP 接口后，用 [cli/simulator_cli.py](cli/simulator_cli.py) 做一次实际调用验证。
