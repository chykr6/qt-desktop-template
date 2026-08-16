# base 文档

`docs/base/` 对应仓库根目录下的 `base/`、`cmake/`、`tools/` 等可复用 Qt/CMake 工程资产。它描述共享层的职责和使用方法，不描述某个产品的业务。约束 agent 行为的规则在仓库根 `.agents/rules/`，不放在这里。

## 架构

- base 模块总览：`architecture/overview.md`
- 日志基础设施：`architecture/app-logging.md`
- 设置边界：`architecture/app-settings.md`
- 文档与目录边界：`documentation-boundaries.md`

## 工作流

- 构建流程：`workflow/build-workflow.md`
- 复用指南：`workflow/reuse-guide.md`
- 产品 README 模板：`templates/project-readme.md`

## 边界

产品业务、设备协议和具体产品行为不放这里，应放在 `docs/products/<product>/` 或产品自己的资料目录。

过期计划、历史 prompt 和一次性实现记录不继续放在 `docs/base/`；需要追溯时查 Git 历史。
