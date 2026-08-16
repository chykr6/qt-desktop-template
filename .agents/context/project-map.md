# 工程上下文地图

## 仓库定位

当前仓库是 Qt Widgets 桌面应用工程模板。它提供共享基础设施、CMake 工程骨架、自动化工具和一个用于脚手架的示例产品。

复用后，产品仓库的根 `README.md`、`CHANGELOG.md`、`app/<product>/` 和 `docs/products/<product>/` 由产品负责；模板仓库的身份不应继续出现在产品入口文档中。

## 目录职责

```text
base/                    通用 Qt 应用基础设施，构建为 qt_base
app/<product>/            产品代码、资源、翻译和产品测试
cmake/                   共享 CMake 选项和测试辅助模块
tools/                   Kit、preset、构建、测试、翻译、安装、发布工具
docs/base/               可跨产品复用的工程知识
docs/products/<product>/ 产品业务、协议、格式、手册和决策记录
.agents/                 Agent 上下文、规则和执行流程
third_party/             第三方源码及其上游维护的说明
```

`app/template_app/` 只在模板仓库中作为示例产品源目录存在。产品仓库用 `tools/scaffold.py` 生成真实产品后，应删除它或明确保留为迁移参考。

## 构建入口

```text
CMakePresets.json         共享 hidden preset
tools/kits.local.json     本机 Qt 和编译器 Kit，不提交
CMakeUserPresets.json     本机生成 preset，不提交
tools/build.py            配置、构建、non-UI 测试和可选部署
tools/test.py             测试入口，默认排除 ui 标签
tools/install.py          安装和 Qt 运行时部署
tools/release.py          本地发布打包，不自动 tag 或 push
```

产品通过 `APP_PRODUCT_DIR` 选择，产品身份通过产品目录中的 `ProductOptions.cmake` 覆盖共享默认值。

## 资料来源

- 强制行为规则：`AGENTS.md`、`.agents/rules/`。
- Agent 任务流程：`.agents/workflows/`（如果当前仓库存在）。
- 共享工程事实：`docs/base/`。
- 产品业务事实：`docs/products/<product>/`。
- 当前实现行为：源代码、CMake 文件和自动化测试。
