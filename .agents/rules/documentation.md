# 文档规则

## 入口和归属

- 根 `README.md` 只做当前仓库入口地图。模板仓库可以介绍模板；复用后产品仓库必须替换为产品 README。
- `docs/base/` 只放可跨产品复用的工程、架构和工作流知识。
- `docs/products/<product>/` 放产品业务、协议、文件格式、用户手册和决策记录。
- `.agents/` 放 Agent 规则、上下文和执行流程，不放产品业务百科。
- 第三方源码目录中的上游 README 不强行改写为本仓库文档。

## 内容要求

- 仓库自有自然语言文档统一使用中文；API、命令、变量、类型、菜单和上游项目名保留原文。
- 不在 `docs/` 或 `.agents/` 维护当前进度、动态待办、临时排查记录或阶段性 prompt。
- 文档应说明事实、边界和操作方法，不复制代码实现作为第二份真相。
- 新增产品文档前先判断它能否被其他产品原样复用；不能复用的放产品目录。

## 复用后的交接

复用模板创建产品仓库后：

1. 用 `docs/base/templates/project-readme.md` 替换根 `README.md`。
2. 新建产品自己的 `CHANGELOG.md`。
3. 删除不再需要的 `docs/base/workflow/reuse-guide.md` 和 `docs/base/templates/`。
4. 重写 `docs/README.md` 与 `AGENTS.md` 中不再适用的模板入口。
