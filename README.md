# Qt Desktop Template

[![CI](https://github.com/chykr6/qt-desktop-template/actions/workflows/ci.yml/badge.svg?branch=main)](https://github.com/chykr6/qt-desktop-template/actions/workflows/ci.yml)

独立的 Qt Widgets 桌面应用模板，适合从零创建带基础日志、配置、本地化和跨平台打包能力的 Qt 工具。支持 Qt 5.15.2（x64 / x86）与 Qt 6.8.3（x64），默认用 Qt 5.15.2 构建 x64。CI 覆盖 Python 工具测试、clang-format 检查，以及三个目标 kit 的构建 + non-UI 测试。

## 目录

- `base/`：通用 Qt 基础库（日志、设置、本地化、高 DPI、样式等）及其 non-UI 测试。
- `app/template_app/`：模板产品，含应用壳层、产品骨架（About/Preferences/日志工作流）和资源/翻译示例。
- `tools/`：kit、CMake Presets、构建、测试、安装、发布、翻译和脚手架脚本（`tools/scaffold.py`）。
- `third_party/`：模板所需的第三方基础依赖。
- `.agents/`：agent 上下文与行为规则（代码规范、提交信息、Git 工作流约定）。
- `docs/`：复用指南、构建流程、架构说明等知识类文档。

## 配置

1. 复制 `tools/kits.example.json` 为 `tools/kits.local.json`，填写本机 Qt 路径和编译器信息。
2. 运行：

```powershell
python tools\presets.py generate
```

产品目录通过 `APP_PRODUCT_DIR` 配置（支持相对仓库根或绝对路径），默认是 `app/template_app`；产品身份信息放在产品目录的 `ProductOptions.cmake` 中覆盖。生成新产品后，用 `--define APP_PRODUCT_DIR=app/my_app` 选择它。版本号在根 `CMakeLists.txt` 的 `project(...)` 中维护。

## 生成新产品

```powershell
python tools\scaffold.py new my_app --display-name "My App" --org-name "My Org" --org-domain "my-org.com"
```

从 `app/template_app` 生成 `app/my_app/`，自动替换产品名、宏、配置/翻译前缀和组织信息。完整起步流程见 `docs/base/workflow/reuse-guide.md`。

## 构建和测试

```powershell
python tools\build.py --kit qt5_15_2_msvc2019_x64-debug
python tools\test.py --kit qt5_15_2_msvc2019_x64-debug
python -m unittest discover -s tools/tests -p test_*.py
```

`tools\test.py` 默认排除 `ui` 标签，只运行 non-UI 测试。UI 测试需要人工运行。

## 发布

```powershell
python tools\release.py --version <version> --kit qt5_15_2_msvc2019_x64-release
```

Windows 生成便携 zip 和 NSIS 安装包（`--file-assoc-ext .myapp` 可注册文件关联）；macOS 生成 zip 和 dmg。包名从 CMake project 名称和版本号生成，不写死产品名称。
