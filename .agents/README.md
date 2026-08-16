# .agents 目录

本目录是 agent 的稳定上下文和规则入口，内容随仓库一起提交、长期有效。

## 用途

- 存放约束 agent 行为的规则：代码规范、提交信息、Git 工作流。
- 作为 agent 接手任务的必读入口。

## 不存放什么

- 不存放会过期的动态状态（当前进度、待办清单、阶段目标）。
- 这类信息用 `git log` 追溯；需要知道"改到哪了"就看提交历史，不在文档里维护易过期的镜像。

## 规则索引

- C++/Qt 代码规范：`rules/cpp-qt-code-style.md`
- Git 提交信息：`rules/git-commit-message.md`
- Git 工作流约定（提交/推送/分支/tag）：`rules/git-workflow.md`

知识类文档（构建流程、复用指南、架构说明）在 `docs/`，不在本目录。
