# 文档地图

## 通用入口

- 文档与目录边界：`base/documentation-boundaries.md`
- 产品 README 模板：`base/templates/project-readme.md`
- 通用工程资产：`base/README.md`
- 构建流程：`base/workflow/build-workflow.md`
- 复用指南：`base/workflow/reuse-guide.md`

## 文档归属

- `docs/base/`：可在不同产品间复用的工程、架构和工作流文档。
- `docs/products/<product>/`：当前产品的业务、协议、用户手册和长期资料，按需创建。
- `AGENTS.md`、`.agents/`：当前工程的 agent 规则，不承载产品业务知识。

产品业务文档不进入 `docs/base/`。第三方源码目录中的上游 README 由对应上游维护，不纳入本仓库的中文文档范围。
