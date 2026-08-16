# 变更记录

本文件只记录模板仓库自身的版本变化。复用模板创建产品仓库时，不要把这里当作产品变更记录；产品应新建自己的 `CHANGELOG.md`，只记录产品发布内容。

## 0.2.0

- 移除旧的动态状态目录机制（state/todo 易过期，进度用 `git log` 追溯）。
- 新增 `.agents/` 目录承载 agent 上下文与规则：`rules/cpp-qt-code-style.md`、`rules/git-commit-message.md`、`rules/git-workflow.md`（提交/推送/分支/tag 约定）。
- 仓库自有文档统一改为中文描述（含 `cpp-qt-code-style.md`、本变更记录）。
- 修复 CI：工具测试改为沙箱/CI 友好的临时目录用法，Python 工具测试本地全绿。
- 回迁 CMake 机制：`APP_PRODUCT_DIR` 改为相对仓库根配置（兼容绝对路径），移除 `APP_PRODUCT_SOURCE_DIR` 废弃别名；根 `CMakeLists.txt` 支持产品目录可选 `ProductOptions.cmake` 覆盖。
- 新增产品骨架：About 对话框、Preferences 对话框（日志保留天数）、产品日志工作流，模板应用集成 Tools/Help 菜单。
- 新增资源与翻译示例：qrc/QSS/应用图标/Windows 资源脚本、`template_app_zh-CN.ts`；i18n 工具链补齐（lupdate/lrelease/check）。
- 新增 `tools/scaffold.py`：从模板生成新产品目录并自动替换产品名、宏、配置/翻译前缀、显示名、组织信息。
- CI 增强：新增 clang-format 检查 job（排除 `third_party`）和 Qt 5.15 x64 / x86、Qt 6.8 x64 三目标 kit 的构建 + non-UI 测试 job；工具 smoke 增加 scaffold dry-run。
- NSIS 安装器支持可选文件关联（`--file-assoc-ext`），默认不注册。
- 补齐 `.clangd`；重写 `reuse-guide.md` 为新项目起步指南；更新 AGENTS.md、README。
- 提交信息默认改为中文：标题摘要和正文都用中文；`commit-msg` hook 重写为按字符计数，支持中文提交。
- 统一 Qt 支持矩阵：Qt 5.15.2（x64 / x86）与 Qt 6.8.3（x64），默认 Qt 5.15.2 x64；编译器用 Qt 套件自带的 MSVC 环境，所有文档/示例/CI 对齐该约定。
- 修复产品选项覆盖与 Windows 资源版本：日志派生值改为在加载产品 `ProductOptions.cmake` 后统一计算；`app_icon.rc` 的版本号、产品名、版权由 CMake 注入；修正多架构构建与 `--define` 传递链路。
- 完善 agent 上下文与文档边界：新增 `.agents/context/`（工程地图、不变量、术语表）、`docs/base/documentation-boundaries.md`、`docs/base/templates/project-readme.md`，以及 TODO/FIXME 与文档规则。

## 0.1.0

- 初始 Qt Widgets 桌面应用模板。
