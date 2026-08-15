# 复用指南

本文说明如何把这套 Qt 应用工程模板复用到新项目。

## 0. 开发环境要求

复用这套模板前，先准备这些基础环境：

- CMake
  - 需要支持 `CMakePresets.json` / `CMakeUserPresets.json`
- Ninja
  - 默认生成器走 Ninja
- Python 3
  - 用于执行 `tools/*.py`
- Qt Kit
  - 至少准备一套可用的 Qt 安装
  - 由 `tools/kits.local.json` 描述 Qt 路径、工具链和架构
- 编译器工具链
  - MSVC kit 需要本机可用的 Visual Studio / MSVC
  - MinGW kit 需要可用的 MinGW 编译器，并在 kit 中声明 `compilerBinDir`

建议环境模型：

```text
Qt            通过 tools/kits.local.json 配置
Compiler      跟随 kit 绑定
CMake/Ninja   作为通用构建基础工具
Python 3      作为工程脚本运行时
```

说明：

- 模板本身不写死 Qt 版本。
- 模板也不把某个本机绝对路径当成共享配置。
- 新项目应通过 `tools/kits.local.json` 和生成出的 `CMakeUserPresets.json` 管理本机环境差异。

## 1. 复制模板层

新项目至少需要这些目录和文件：

```text
CMakeLists.txt
CMakePresets.json
CMakeUserPresets.example.json
cmake/
base/
third_party/
tools/
docs/base/
docs/base/workflow/cpp-qt-code-style.md
.clang-format
.clang-tidy
.cmake-format.json
.gitignore
```

不要复制当前产品业务目录，除非只是作为迁移参考。

## 2. 创建产品目录

产品代码放在：

```text
app/<product_name>/
```

产品目录应至少包含：

```text
app/<product_name>/CMakeLists.txt
app/<product_name>/main.cpp
```

可选：

```text
app/<product_name>/resources/
app/<product_name>/tests/
```

当前仓库的共享默认值在 `cmake/ProjectOptions.cmake`。如果产品需要覆盖应用名、组织名、配置文件名、翻译前缀、日志开关等默认值，通过 CMake cache 变量或 `tools/*.py --define KEY=VALUE` 传入。

## 3. 设置产品选项

模板通过 CMake cache 变量描述产品信息：

```cmake
APP_DISPLAY_NAME
APP_ORGANIZATION_NAME
APP_ORGANIZATION_DOMAIN
APP_CONFIG_FILE_NAME
APP_TRANSLATION_PREFIX
APP_PRODUCT_SOURCE_DIR
APP_LOG_LEVEL
APP_LOG_CONSOLE
```

这些变量是模板接口，可以保留 `APP_` 前缀。具体默认值应该替换成新产品自己的值。

示例：

```cmake
set(APP_DISPLAY_NAME "Example App" CACHE STRING "Human-readable application name")
set(APP_ORGANIZATION_NAME "Example Org" CACHE STRING "Organization name used by the application")
set(APP_CONFIG_FILE_NAME "Example-App.ini" CACHE STRING "INI file name written next to the executable")
set(APP_TRANSLATION_PREFIX "example_app" CACHE STRING "Translation file prefix")
set(APP_PRODUCT_SOURCE_DIR "app/example_app" CACHE PATH "Active product application directory")
set(APP_LOG_LEVEL "INFO" CACHE STRING "Application log level")
set(APP_LOG_CONSOLE OFF CACHE BOOL "Enable application console log sink")
```

## 4. 配置本机 Kit

复制示例：

```powershell
Copy-Item tools\kits.example.json tools\kits.local.json
```

按本机 Qt 安装修改：

```json
{
  "qt5_15_2_msvc2019_x86": {
    "qtver": "qt5_15_2",
    "qtDir": "C:/Qt/5.15.2/msvc2019",
    "toolchain": "msvc",
    "arch": "x86",
    "buildTypes": ["Debug", "Release", "RelWithDebInfo", "MinSizeRel"]
  }
}
```

字段说明：

- `qtver`: 用于生成细化 preset 名。
- `qtDir`: Qt kit 根目录。
- `toolchain`: `msvc` 或 `mingw`。
- `arch`: `x86` 或 `x64`。
- `compilerBinDir`: MinGW kit 需要。
- `buildTypes`: 允许生成的 build type。

## 5. 生成本机 CMakeUserPresets

```powershell
python tools\presets.py generate
```

生成文件：

```text
CMakeUserPresets.json
```

该文件是本机生成物，应该被 `.gitignore` 忽略。

## 6. 构建和测试

构建：

```powershell
python tools\build.py --kit qt5_15_2_msvc2019_x86-debug --skip-tests
```

测试：

```powershell
python tools\test.py --kit qt5_15_2_msvc2019_x86-debug
```

安装和部署：

```powershell
python tools\install.py --kit qt5_15_2_msvc2019_x86-release --install-dir release\staging\example_app --skip-tests
```

运行：

```powershell
python tools\run.py --kit qt5_15_2_msvc2019_x86-debug
```

## 7. 保持模板边界

可以放进模板：

- 通用 Qt 应用基础设施。
- 通用 CMake helper。
- 通用 Python 工程脚本。
- 通用测试 helper。
- 通用文档和复用指南。

不要放进模板：

- 产品业务模块。
- 产品协议、文件格式、控制器配置。
- 产品设计图。
- 产品 handoff 记录。
- 本机 `CMakeUserPresets.json`。
- 本机 `tools/kits.local.json`。
