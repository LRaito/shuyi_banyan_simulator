# 文档索引

本文件回答：项目文档有哪些、每篇解决什么问题、应该从哪里开始读。

## 阅读路径

- 第一次接触项目：先读 [CLAUDE.md](../CLAUDE.md)，再读 [architecture.md](architecture.md)。
- 修改某个模块：直接读对应的 `modules/*.md`。
- 了解公共基础能力：读 `common/*.md`。
- 了解协作与提交规则：读 [AGENTS.md](../AGENTS.md)。
- 运行、构建和调试命令：以 [README.md](../README.md) 为准。

## 架构

| 文档 | 说明 |
| --- | --- |
| [architecture.md](architecture.md) | 技术栈、分层、模块依赖、关键数据流、外部依赖与边界 |

## 模块

| 文档 | 说明 |
| --- | --- |
| [modules/simulator.md](modules/simulator.md) | 核心编排：配置加载、监听器与数据源生命周期、对外操作实现 |
| [modules/api-service.md](modules/api-service.md) | HTTP 服务线程与 REST 路由 |
| [modules/simulator-protocol.md](modules/simulator-protocol.md) | TCP 行协议、命令分发与响应封装 |
| [modules/acceptor-session.md](modules/acceptor-session.md) | TCP 监听、连接会话与字节流读写 |
| [modules/data-provider.md](modules/data-provider.md) | 内存与 Python 数据源、表达式求值 |
| [modules/config.md](modules/config.md) | `simulator.json` 结构与解析规则 |
| [modules/cli-client.md](modules/cli-client.md) | Python 命令行客户端与 API 对应关系 |

## 公共能力

| 文档 | 说明 |
| --- | --- |
| [common/daqbase-common.md](common/daqbase-common.md) | EventLoop、Timer、字符串工具 |

## 根文件

| 文件 | 说明 |
| --- | --- |
| [CLAUDE.md](../CLAUDE.md) | 项目定位、目录地图、关键约定 |
| [AGENTS.md](../AGENTS.md) | 协作规则、提交规范、文档更新规则 |
| [README.md](../README.md) | 构建、运行与 CLI 调试命令 |
