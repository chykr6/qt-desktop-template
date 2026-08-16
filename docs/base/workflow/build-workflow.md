# Kit 和 CMakeUserPresets 构建流程

本文说明模板的构建流程。核心原则是：

```text
CMakePresets.json      共享模板配置
CMakeUserPresets.json  本机生成配置
tools/kits.local.json  本机 Qt/编译器 Kit
tools/*.py             跨平台批量入口
```

模板日常开发默认用 Qt 5.15.2 构建 x64（代码同时兼容 Qt 6.8.3）：

```text
qt5_15_2_msvc2019_x64-debug
```

模板级 C++/Qt 代码风格见：

```text
.agents/rules/cpp-qt-code-style.md
```

## 1. CMakePresets.json

共享 `CMakePresets.json` 只保留通用 hidden presets：

```text
qtapp-base
qtapp-debug
qtapp-release
qtapp-relwithdebinfo
qtapp-minsizerel
```

这些名字不能包含产品名、本机 Qt 版本、本机编译器版本。

示例：

```json
{
  "name": "qtapp-debug",
  "hidden": true,
  "cacheVariables": {
    "CMAKE_BUILD_TYPE": "Debug"
  }
}
```

## 2. kits.local.json

本机 Kit 写在：

```text
tools/kits.local.json
```

模板支持矩阵：Qt 5.15.2（x64 / x86）与 Qt 6.8.3（x64），编译器都用 Qt 套件自带的 MSVC 环境。

示例：

```json
{
  "qt5_15_2_msvc2019_x64": {
    "qtver": "qt5_15_2",
    "qtDir": "C:/Qt/5.15.2/msvc2019_64",
    "toolchain": "msvc",
    "arch": "x64",
    "buildTypes": ["Debug", "Release", "RelWithDebInfo", "MinSizeRel"]
  },
  "qt5_15_2_msvc2019_x86": {
    "qtver": "qt5_15_2",
    "qtDir": "C:/Qt/5.15.2/msvc2019",
    "toolchain": "msvc",
    "arch": "x86",
    "buildTypes": ["Debug", "Release", "RelWithDebInfo", "MinSizeRel"]
  },
  "qt6_8_3_msvc2022_x64": {
    "qtver": "qt6_8_3",
    "qtDir": "C:/Qt/6.8.3/msvc2022_64",
    "toolchain": "msvc",
    "arch": "x64",
    "buildTypes": ["Debug", "Release", "RelWithDebInfo", "MinSizeRel"]
  }
}
```

Kit key 命名：

```text
<qtver>_<compiler>_<arch>
```

目标 kit：

```text
qt5_15_2_msvc2019_x64
qt5_15_2_msvc2019_x86
qt6_8_3_msvc2022_x64
```

## 3. 生成 CMakeUserPresets.json

修改 `tools/kits.local.json` 后运行：

```powershell
python tools\presets.py generate
```

脚本会为每个 Kit 和 build type 生成：

```text
configurePreset
buildPreset
testPreset
testPreset-non-ui
```

每个生成的 configure preset 会自动设置 `CMAKE_EXPORT_COMPILE_COMMANDS=ON`，CMake 配置后会在对应 `build/<kit>-<BuildType>/` 下生成 `compile_commands.json`，供 clangd 读取。

Windows Debug / RelWithDebInfo 预设还会设置 `APP_LOG_OWN_CONSOLE=ON`。应用启动后会自己弹出独立日志控制台，启动它的 VS Code 内置终端或普通终端会立即回到提示符，仍可继续输入命令。Release / MinSizeRel 预设为 `OFF`，默认只写文件日志。

VS Code CMake Tools 直接构建时也要启用 Visual Studio Developer Environment，否则可能缺少 Windows SDK 的 `LIB`、`INCLUDE`、`PATH`，链接 Windows SDK 库时出现 `LNK1104: cannot open file 'dwmapi.lib'`。建议在本机 VS Code 设置中配置：

```json
{
  "cmake.useCMakePresets": "always",
  "cmake.useVsDeveloperEnvironment": "always"
}
```

例如：

```text
qt5_15_2_msvc2019_x64-debug
qt5_15_2_msvc2019_x64-debug-non-ui
qt5_15_2_msvc2019_x64-release
qt5_15_2_msvc2019_x64-release-non-ui
```

生成的 configure preset 继承共享 hidden presets：

```json
{
  "name": "qt5_15_2_msvc2019_x64-debug",
  "inherits": ["qtapp-base", "qtapp-debug"],
  "binaryDir": "${sourceDir}/build/qt5_15_2_msvc2019_x64-Debug",
  "cacheVariables": {
    "CMAKE_PREFIX_PATH": "C:/Qt/5.15.2/msvc2019_64",
    "CMAKE_EXPORT_COMPILE_COMMANDS": "ON",
    "APP_LOG_OWN_CONSOLE": "ON"
  }
}
```

## 4. build.py

构建：

```powershell
python tools\build.py --kit qt5_15_2_msvc2019_x64-debug --skip-tests
```

等价于：

```powershell
cmake --preset qt5_15_2_msvc2019_x64-debug
cmake --build --preset qt5_15_2_msvc2019_x64-debug
```

常用参数：

- `--kit`: 完整 build kit 名。
- `--preset`: 直接指定 CMake preset。
- `--build-dir`: 本次命令使用指定 build 目录，例如 `build-template-app`；不会修改 preset 文件。
- `--define KEY=VALUE`: 追加 CMake `-D` 变量。
- `--clean`: 构建前删除 build 目录。
- `--skip-tests`: 构建后不跑测试。
- `--deploy`: Windows 下运行 Qt deploy。
- `--dry-run`: 只打印命令。

生成了非默认产品时，把 `--define APP_PRODUCT_DIR=app\my_app` 同时传给 `build.py`、`test.py`、`install.py` 或 `release.py`；`test.py` 只有在显式传入 `--define` 时才会先重新配置 build tree。

## 5. test.py

默认只跑 non-UI 测试：

```powershell
python tools\test.py --kit qt5_15_2_msvc2019_x64-debug
```

只跑 app：

```powershell
python tools\test.py --kit qt5_15_2_msvc2019_x64-debug --label app
```

列出测试：

```powershell
python tools\test.py --kit qt5_15_2_msvc2019_x64-debug --list
```

包含 UI 测试：

```powershell
python tools\test.py --kit qt5_15_2_msvc2019_x64-debug --include-ui
```

如果测试一个已经存在的非默认 build tree，可以指定：

```powershell
python tools\test.py --kit qt5_15_2_msvc2019_x64-debug --build-dir E:\builds\example\qt5_15_2_msvc2019_x64-Debug
```

## 6. install.py

安装并部署 Qt 运行时：

```powershell
python tools\install.py --kit qt5_15_2_msvc2019_x64-release --install-dir release\staging\example_app --skip-tests
```

常用参数：

- `--install-dir`: 输出目录。
- `--skip-build`: 跳过构建。
- `--skip-tests`: 跳过测试。
- `--clean`: 构建前清理 build 目录。
- `--lean`: 让 Qt deploy 尽量少复制非必要文件。
- `--build-dir`: 指定已有 build tree 作为 install 来源，不修改 CMake preset。

平台行为：

- Windows：安装后运行 `windeployqt`，输出普通 exe 目录。
- macOS：应用目标按 `.app` bundle 安装，随后运行 `macdeployqt`。
- Linux / 其他平台：暂只执行 CMake install，不做 Qt runtime 打包。

## 7. release.py

本地半自动发布打包：

```powershell
python tools\release.py --version 0.3.0 --kit qt5_15_2_msvc2019_x64-release
```

脚本行为：

- 校验根目录 `CMakeLists.txt` 中的 `project(... VERSION ...)` 与 `--version` 一致。
- 只接受 Release kit / preset。
- 默认先跑 non-UI 测试；UI 验证仍由人工完成。
- 复用现有 `tools/test.py`、`tools/install.py` 边界，不直接做 tag / push。
- 使用 `release/staging/` 作为临时可运行目录，默认打包完成后清理。
- Windows 默认同时生成内部测试 zip 和 NSIS 用户级绿色安装包。
- macOS 默认生成内部测试 zip 和 `.dmg`；文件名包含 `macos-<arch>`。
- 打印后续手动 `git tag` / `git push` 命令。

常用参数：

- `--version`: 当前发布版本号，只做校验，不会自动改 `CMakeLists.txt`。
- `--allow-dirty`: 允许在脏工作区本地试打包；正式发版建议不用。
- `--skip-tests`: 跳过 non-UI 测试。
- `--lean`: 让 Qt deploy 尽量少复制非必要文件，适合已安装 VS Runtime 的环境。
- `--zip-only`: 只生成内部测试 zip。
- `--setup-only`: 只生成 NSIS 安装包。
- `--dmg-only`: 只生成 macOS dmg。
- `--keep-staging`: 保留 `release/staging/<package>/` 便于排查部署内容。
- `--makensis`: 指定 `makensis.exe`；不指定时从 `PATH` 查找。

输出规则：

```text
release/<AppName>-<version>-<arch>.zip
release/<AppName>-<version>-<arch>-Setup.exe
release/<AppName>-<version>-macos-<arch>.zip
release/<AppName>-<version>-macos-<arch>.dmg
```

例如：

```text
release/<AppName>-<version>-<arch>.zip
release/<AppName>-<version>-<arch>-Setup.exe
release/<AppName>-<version>-macos-<arch>.zip
release/<AppName>-<version>-macos-<arch>.dmg
```

`<AppName>` 从 CMake `project(...)` 名称推导，不要把具体产品名写死进模板脚本。

NSIS 安装包为用户级绿色安装：

- 不需要管理员权限。
- 默认安装到 `%LOCALAPPDATA%\Programs\<DisplayName>`。
- 写入 HKCU 卸载项，可从 Windows 应用列表卸载。
- 创建开始菜单启动和卸载快捷方式。
- 安装时可选择是否创建桌面快捷方式。
- 安装 / 卸载前会检查同名 exe 是否正在运行；如果正在运行，会提示用户关闭后重试或取消。
- 安装结束页可选择立即启动程序。
- 卸载默认只删除安装目录和快捷方式，不删除用户工程文件。

面向普通 Windows 用户分发时，建议不要使用 `--lean`，这样 `windeployqt` 可以带上它认为需要的 MSVC runtime 相关文件。
当前 NSIS 模板会通过 `HKLM\SOFTWARE\Microsoft\VisualStudio\14.0\VC\Runtimes\<arch>` 检测 Visual C++ Runtime。
如果 runtime 已安装，setup 不运行 `vc_redist.<arch>.exe`；如果未检测到且包内有 redist，setup 会询问用户是否安装。
生成 setup 的机器需要安装 NSIS，例如：

```powershell
scoop install nsis
makensis /VERSION
```

生成 macOS 包必须在 Mac 上执行，Windows 不能可靠交叉生成 `.app` / `.dmg`。Mac 上至少需要：

- Xcode Command Line Tools：`xcode-select --install`
- CMake、Ninja、Python 3
- macOS 版 Qt，且 `qtDir/bin/macdeployqt` 存在
- 后续面向外部分发时再补 Apple Developer ID 签名和 notarization；当前试包不做签名 / 公证

只生成内部测试 zip：

```powershell
python tools\release.py --version 0.3.0 --kit qt5_15_2_msvc2019_x64-release --zip-only
```

只生成 NSIS setup：

```powershell
python tools\release.py --version 0.3.0 --kit qt5_15_2_msvc2019_x64-release --setup-only
```

如果只是本机预演而不真正生成文件：

```powershell
python tools\release.py --version 0.3.0 --kit qt5_15_2_msvc2019_x64-release --dry-run --allow-dirty
```

## 8. run.py

从 build 目录运行 exe：

```powershell
python tools\run.py --kit qt5_15_2_msvc2019_x64-debug
```

如果没有 deploy，运行前要确保 Qt 的 `bin` 目录在 `PATH` 里。

如果程序在非默认 build tree 中：

```powershell
python tools\run.py --kit qt5_15_2_msvc2019_x64-debug --build-dir E:\builds\example\qt5_15_2_msvc2019_x64-Debug
```

## 9. 维护规则

- 改了 `kits.local.json` 后重新运行 `python tools\presets.py generate`。
- 不手工维护 `CMakeUserPresets.json`。
- 默认 build 目录来自 CMake preset；需要临时目录时，用 `build.py --build-dir <path>` 指定本次命令的 build tree。
- 不把产品名写进 `CMakePresets.json` hidden preset 名。
- 不把本机 Qt 路径写进 `CMakePresets.json`。
- 不让 Python 脚本承担 CMake target、install rule 或业务逻辑。
