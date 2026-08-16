# Qt 桌面应用模板

[![CI](https://github.com/chykr6/qt-desktop-template/actions/workflows/ci.yml/badge.svg?branch=main)](https://github.com/chykr6/qt-desktop-template/actions/workflows/ci.yml)

这是 `chykr6/qt-desktop-template` 模板仓库的入口。本文只描述模板仓库，不是由模板创建的具体产品说明。复用模板后，请用 `docs/base/templates/project-readme.md` 替换产品仓库根目录的 `README.md`，再按产品实际情况填写。

## 文档入口

- 文档边界：`docs/base/documentation-boundaries.md`
- 产品 README 模板：`docs/base/templates/project-readme.md`
- 模板复用流程：`docs/base/workflow/reuse-guide.md`
- 构建测试流程：`docs/base/workflow/build-workflow.md`
- 工程架构说明：`docs/base/architecture/overview.md`
- agent 入口与规则：`AGENTS.md`、`.agents/README.md`

## 模板内容

- `base/`：通用 Qt 应用基础设施及 non-UI 测试。
- `cmake/`：共享 CMake 选项和测试辅助模块。
- `tools/`：Kit、CMake Presets、构建、测试、安装、发布、翻译和脚手架工具。
- `app/template_app/`：用于生成产品目录的示例产品骨架。
- `third_party/`：随模板提供的第三方依赖；其中的上游说明不属于本仓库文档。
- `.github/`、`.githooks/`、`.agents/`：工程自动化、Git hook 和 agent 规则。

## 复用后的处理

1. 不要直接沿用模板根 `README.md` 和 `CHANGELOG.md`。
2. 用产品 README 模板接管根入口，并把产品资料放到 `docs/products/<product>/`。
3. 用 `tools/scaffold.py` 从 `app/template_app/` 生成产品目录。
4. 按复用指南决定哪些共享资产保留、哪些示例和模板资料删除。
