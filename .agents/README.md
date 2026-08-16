# .agents 目录

本目录是当前工程的 agent 稳定上下文和规则入口，内容随仓库一起提交、长期有效。

## 用途

- 存放约束 agent 行为的规则：代码规范、提交信息、Git 工作流。
- 存放 Agent 需要的稳定上下文：工程地图、架构不变量和术语表。
- 作为 agent 接手任务的必读入口。

## 上下文

- 上下文入口：`context/README.md`
- 工程地图：`context/project-map.md`
- 工程不变量：`context/invariants.md`
- 工程术语表：`context/glossary.md`

上下文只保存稳定摘要和资料路由。完整工程知识放在 `docs/`，产品上下文放在 `docs/products/<product>/`；当前进度和动态待办不放在这里。

## 不存放什么

- 不存放会过期的动态状态（当前进度、待办清单、阶段目标）。
- 这类信息用 `git log` 追溯；需要知道"改到哪了"就看提交历史，不在文档里维护易过期的镜像。

如果当前工程由模板复用而来，本目录中的通用规则通常可以直接保留；产品专属约定应放到产品自己的文档或规则中，不要把业务知识写回通用规则。

## 规则索引

- C++/Qt 代码规范：`rules/cpp-qt-code-style.md`
- Git 提交信息：`rules/git-commit-message.md`
- Git 工作流约定（提交/推送/分支/tag）：`rules/git-workflow.md`
- 文档规则：`rules/documentation.md`
- TODO/FIXME 规则：`rules/todo.md`

知识类文档（构建流程、复用指南、架构说明）在 `docs/`，不在本目录。
