# 复用指南：从模板起步新项目

本文说明如何把这套 Qt 应用工程模板复用到新项目。

## 0. 开发环境要求

- CMake 3.24+（支持 `CMakePresets.json` / `CMakeUserPresets.json`）
- Ninja（默认生成器）
- Python 3（执行 `tools/*.py`）
- 一套 Qt 安装（路径写在 `tools/kits.local.json`，不写死进工程）
- 编译器用 Qt 套件自带的 MSVC 环境，本机安装对应的 Visual Studio

模板支持矩阵：

```text
Qt 5.15.2   x64 / x86
Qt 6.8.3    x64
```

环境模型：

```text
Qt            通过 tools/kits.local.json 配置
Compiler      跟随 Qt 套件（MSVC）绑定
CMake/Ninja   作为通用构建基础工具
Python 3      作为工程脚本运行时
```

模板不写死 Qt 版本，也不把本机绝对路径当共享配置。

## 1. 复制模板层

新项目至少需要：

```text
CMakeLists.txt
CMakePresets.json
CMakeUserPresets.example.json
cmake/
base/
third_party/
tools/
docs/base/
.agents/            # agent 规则与上下文
.clang-format
.clang-tidy
.clangd
.cmake-format.json
.gitignore
.githooks/           # 并执行 git config core.hooksPath .githooks
.github/workflows/   # CI
```

不要复制模板的 `app/template_app` 业务示例，除非作为迁移参考——新产品用 `tools/scaffold.py` 生成。

## 2. 用 scaffold 生成产品目录

```powershell
python tools\scaffold.py new my_app --display-name "My App" --org-name "My Org" --org-domain "my-org.com"
```

生成 `app/my_app/`，内容来自 `app/template_app`，并自动替换：

- 目录名、头文件保护宏、引用路径：`template_app` → `my_app`
- 配置文件名、翻译前缀：`qt_desktop_template` → `my_app`
- 显示名、组织名、组织域名

生成后检查 `app/my_app/ProductOptions.cmake`，确认产品身份信息；版本号在根 `CMakeLists.txt` 的 `project(...)` 中维护。构建时通过 `--define APP_PRODUCT_DIR=app/my_app` 选择新产品，不要修改共享的 `cmake/ProjectOptions.cmake`。

常用参数：`--display-name`、`--org-name`、`--org-domain`、`--config-prefix`（配置/翻译前缀，默认等于产品名）、`--source`（源产品目录，默认 `app/template_app`）、`--force`、`--dry-run`。

## 3. 产品选项

模板通过 CMake 变量描述产品信息，共享默认值在 `cmake/ProjectOptions.cmake`：

```text
APP_DISPLAY_NAME
APP_ORGANIZATION_NAME
APP_ORGANIZATION_DOMAIN
APP_CONFIG_FILE_NAME
APP_TRANSLATION_PREFIX
APP_PRODUCT_DIR
APP_LOG_LEVEL
APP_LOG_CONSOLE
APP_LOG_OWN_CONSOLE
```

产品目录里的 `ProductOptions.cmake` 会在根 `CMakeLists.txt` 中（`ProjectOptions.cmake` 之后）被自动 include，用普通 `set()` 覆盖模板默认值。这样每个产品可以有自己的身份，不动共享文件。

```cmake
# app/my_app/ProductOptions.cmake
set(APP_DISPLAY_NAME "My App")
set(APP_ORGANIZATION_NAME "My Org")
set(APP_ORGANIZATION_DOMAIN "my-org.com")
set(APP_CONFIG_FILE_NAME "my_app.ini")
set(APP_TRANSLATION_PREFIX "my_app")
```

`APP_PRODUCT_DIR` 在 include 产品文件之前解析，不要在产品文件里覆盖它；切换当前产品通过构建/安装/发布命令的 `--define APP_PRODUCT_DIR=app/my_app` 传入。相对路径相对于仓库根，绝对路径也可以使用。

## 4. 配置本机 Kit

模板支持 Qt 5.15.2（x64 / x86）与 Qt 6.8.3（x64），默认用 Qt 5.15.2 构建 x64。复制示例并按本机 Qt 修改：

```powershell
Copy-Item tools\kits.example.json tools\kits.local.json
```

```json
{
  "qt5_15_2_msvc2019_x64": {
    "qtver": "qt5_15_2",
    "qtDir": "C:/Qt/5.15.2/msvc2019_64",
    "toolchain": "msvc",
    "arch": "x64",
    "buildTypes": ["Debug", "Release", "RelWithDebInfo", "MinSizeRel"]
  }
}
```

字段：`qtver`（preset 命名）、`qtDir`（Qt 根目录）、`toolchain`（固定 `msvc`）、`arch`（`x86`/`x64`）、`buildTypes`（允许的 build type）。

## 5. 生成本机 CMakeUserPresets

```powershell
python tools\presets.py generate
```

生成 `CMakeUserPresets.json`（本机生成物，已被 `.gitignore` 忽略）。

## 6. 构建、测试、安装、运行

```powershell
python tools\build.py --kit qt5_15_2_msvc2019_x64-debug --define APP_PRODUCT_DIR=app\my_app  # 构建 + non-UI 测试
python tools\test.py --kit qt5_15_2_msvc2019_x64-debug --define APP_PRODUCT_DIR=app\my_app  # 只跑测试
python tools\run.py --kit qt5_15_2_msvc2019_x64-debug           # 运行
python tools\install.py --kit qt5_15_2_msvc2019_x64-release --install-dir release\staging\my_app --define APP_PRODUCT_DIR=app\my_app
```

`tools\test.py` 默认排除 `ui` 标签；`--include-ui` 可包含。

## 7. 翻译

产品目录带 `translations/<prefix>_zh-CN.ts` 示例。流程：

```powershell
python tools\update_translations.py --kit qt5_15_2_msvc2019_x64   # lupdate 同步 .ts
python tools\build_translations.py --kit qt5_15_2_msvc2019_x64    # lrelease 生成 .qm
python tools\check_translations.py --fail-on-unfinished           # 检查完成度
```

## 8. 发布

```powershell
python tools\release.py --version 1.0.0 --kit qt5_15_2_msvc2019_x64-release --define APP_PRODUCT_DIR=app\my_app
```

- 版本必须与根 `CMakeLists.txt` 的 `project(...)` 一致。
- 只接受 Release kit；默认要求工作区干净（`--allow-dirty` 仅本地预览）。
- Windows 生成 `release/<AppName>-<version>-<arch>.zip` 和 `-Setup.exe`（NSIS 用户级绿色安装）。
- 需要注册文件关联时：`--file-assoc-ext .myapp`（NSIS 安装器可选注册，默认不注册）。
- macOS 生成 `.zip` 和 `.dmg`。
- 脚本打印后续手动 `git tag` / `git push` 命令，不自动打 tag。

## 9. 保持模板边界

可以放进模板：

- 通用 Qt 应用基础设施（`base/`）。
- 通用 CMake helper、Python 工程脚本、测试 helper。
- 通用文档和复用指南。

不要放进模板：

- 产品业务模块、协议、文件格式、硬件配置。
- 产品设计图、产品 handoff 记录。
- 本机 `CMakeUserPresets.json`、`tools/kits.local.json`。
