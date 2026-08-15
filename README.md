# Qt Desktop Template

[![CI](https://github.com/chykr6/qt-desktop-template/actions/workflows/ci.yml/badge.svg?branch=main)](https://github.com/chykr6/qt-desktop-template/actions/workflows/ci.yml)

独立的 Qt Widgets 桌面应用模板，适合从零创建带基础日志、配置、本地化和跨平台打包能力的 Qt 工具。

## 目录

- `base/`：通用 Qt 基础库及其 non-UI 测试。
- `app/template_app/`：可直接构建的最小 Qt Widgets 应用壳层，供新产品替换或扩展。
- `tools/`：kit、CMake Presets、构建、测试、安装和发布脚本。
- `third_party/`：模板所需的已存在第三方基础依赖。
- `docs/`：agent 规则、复用技巧、构建流程、代码风格和提交规范。

## 配置

1. 复制 `tools/kits.example.json` 为 `tools/kits.local.json`。
2. 填写本机 Qt 路径和编译器信息。
3. 运行：

```powershell
python tools\presets.py generate
```

产品目录通过 `APP_PRODUCT_SOURCE_DIR` 配置，默认是 `app/template_app`。产品名称、组织名、域名、配置文件名、翻译前缀和日志选项均可通过 CMake 变量覆盖；版本号在根 `CMakeLists.txt` 的 `project(...)` 中维护。

## 构建和测试

```powershell
python tools\build.py --kit <kit>-debug
python tools\test.py --kit <kit>-debug
python -m unittest discover -s tools/tests -p test_*.py
```

`tools\test.py` 默认排除 `ui` 标签，只运行 non-UI 测试。UI 测试需要人工运行。

## 发布

Windows 使用 `tools\install.py` 配合 Qt 部署工具；macOS 使用 `.app` 和 `macdeployqt` 基础链路。发布脚本会从 CMake project 名称和版本号生成包名，不写死产品名称。
