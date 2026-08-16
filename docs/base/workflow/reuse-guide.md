# 复用指南：从模板起步新项目

本文说明如何把这套 Qt 工程模板交接成一个真实产品仓库。重点不是复制文件，而是完成模板身份到产品身份的切换。

## 0. 先理解三层边界

- 共享工程层：`base/`、`cmake/`、`tools/`、`.githooks/`、`.github/`、`.agents/`。
- 产品层：`app/<product>/`、`docs/products/<product>/`、产品根 `README.md` 和产品 `CHANGELOG.md`。
- 本机层：`tools/kits.local.json`、`CMakeUserPresets.json`、`build/`、`release/`。

共享工程层可以被多个产品使用；产品层不能反向污染共享层；本机层不能提交到仓库。完整判断规则见 `docs/base/documentation-boundaries.md`。

## 1. 创建产品仓库后先接管文档

使用 GitHub Template 创建新仓库，或复制模板文件后，第一步不要直接开始写业务代码。先在新产品仓库中完成：

```powershell
Copy-Item docs\base\templates\project-readme.md README.md
```

然后编辑根 `README.md`，删除占位注释，填写产品名称、用途、构建命令和发布方式。模板仓库的根 `README.md` 只适用于模板本身，不能直接作为产品 README。

模板仓库的 `CHANGELOG.md` 也不要沿用。产品仓库应新建自己的变更记录；模板版本变化和产品版本变化属于两条不同的历史。

## 2. 保留和清理哪些文件

### 保留的共享资产

```text
CMakeLists.txt
CMakePresets.json
CMakeUserPresets.example.json
cmake/
base/
third_party/
tools/
.agents/
.githooks/
.github/
.clang-format
.clang-tidy
.clangd
.cmake-format.json
.gitignore
```

保留后需要检查 `CMakeLists.txt`、CI 和文档中的产品路径、版本号和项目名称。

### 必须替换或清理的模板内容

- 用产品 README 替换根 `README.md`。
- 删除模板 `CHANGELOG.md`，新建产品变更记录。
- 用 `tools/scaffold.py` 生成 `app/<product>/` 后，删除 `app/template_app/`，除非确实需要保留示例。
- 修改根 `CMakeLists.txt` 的 `project(...)` 名称和版本号。
- 修改 `.github/workflows/ci.yml`，让构建命令带上 `--define APP_PRODUCT_DIR=app/<product>`。
- 删除 README、CI 和产品资料中的示例产品名、示例组织信息和模板介绍。

不要为了“看起来像产品”而修改 `docs/base/` 的通用边界；产品资料应放到 `docs/products/<product>/`。

## 3. 生成产品目录

在产品仓库根目录执行：

```powershell
python tools\scaffold.py new my_app --display-name "My App" --org-name "My Org" --org-domain "my-org.com"
```

生成 `app/my_app/`，脚本会替换：

- 目录名、头文件保护宏和源码引用：`template_app` → `my_app`。
- 配置文件名和翻译前缀：`qt_desktop_template` → `my_app`。
- 显示名、组织名和组织域名。

生成后检查 `app/my_app/ProductOptions.cmake`。常用参数包括：

- `--display-name`：产品显示名。
- `--org-name`：组织名。
- `--org-domain`：组织域名。
- `--config-prefix`：配置文件和翻译前缀，默认等于产品名。
- `--source`：自定义源产品目录。
- `--force`：替换已有目标目录。
- `--dry-run`：只查看计划，不写文件。

## 4. 产品选项和版本

共享默认值在 `cmake/ProjectOptions.cmake`：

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

产品目录里的 `ProductOptions.cmake` 会在根 `CMakeLists.txt` 中自动加载，用普通 `set()` 覆盖产品身份。不要修改共享默认文件来塞入产品业务选项。

`APP_PRODUCT_DIR` 相对路径以仓库根目录为基准，也可以传绝对路径。产品版本号维护在根 `CMakeLists.txt` 的 `project(...)` 调用中。

复用后 `APP_PRODUCT_DIR` 的默认值仍是 `app/template_app`。删除 `app/template_app/` 后，二选一：

- 推荐：把 `cmake/ProjectOptions.cmake` 里的 `APP_PRODUCT_DIR` 默认值改成 `app/<product>`，后续构建、测试、发布命令都不用再传 `--define`。注意 `APP_PRODUCT_DIR` 是 CMake cache 变量，已存在的构建目录会继续缓存旧值；改默认值后必须重新配置——用 `python tools\build.py --kit <kit>-debug --clean`，或直接删除旧 `build/` 目录，否则仍会指向已删除的 `app/template_app`。
- 临时：每次 `build/test/install/release` 都显式带 `--define APP_PRODUCT_DIR=app/<product>`（本文第 6、9 节的示例采用这种方式，避免改动共享文件）。

如果选择修改默认值并完成一次 clean 重新配置，后续命令可以不传 `--define`；如果保留默认值，则每次选择该产品的 `build.py`、`test.py`、`install.py`、`release.py` 都必须传入 `--define APP_PRODUCT_DIR=app/<product>`。

## 5. 配置本机 Kit

模板支持 Qt 5.15.2（x64 / x86）和 Qt 6.8.3（x64），默认使用 Qt 5.15.2 x64。复制示例并按本机路径修改：

```powershell
Copy-Item tools\kits.example.json tools\kits.local.json
```

示例：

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

Kit 配置只保留在本机，不提交。修改后生成本机 preset：

```powershell
python tools\presets.py generate
```

生成物 `CMakeUserPresets.json` 已被 `.gitignore` 忽略。

## 6. 构建和测试

选择新产品目录：

```powershell
python tools\build.py --kit qt5_15_2_msvc2019_x64-debug --define APP_PRODUCT_DIR=app/my_app
python tools\test.py --kit qt5_15_2_msvc2019_x64-debug --define APP_PRODUCT_DIR=app/my_app
```

默认只运行 non-UI 测试。UI 测试由产品团队手动验收；需要明确执行时再加 `--include-ui`。

常用操作：

```powershell
python tools\run.py --kit qt5_15_2_msvc2019_x64-debug
python tools\install.py --kit qt5_15_2_msvc2019_x64-release --install-dir release/staging/my_app --define APP_PRODUCT_DIR=app/my_app
```

如果使用非默认构建目录，通过 `--build-dir` 指定已有构建树，不要修改共享 preset。

## 7. 翻译

产品目录带有 `translations/<prefix>_zh-CN.ts` 示例。流程：

```powershell
python tools\update_translations.py --kit qt5_15_2_msvc2019_x64
python tools\build_translations.py --kit qt5_15_2_msvc2019_x64
python tools\check_translations.py --fail-on-unfinished
```

## 8. 产品资料

按需创建产品资料目录：

```text
docs/products/my_app/
```

这里放产品需求、业务流程、协议、文件格式、用户手册、发布说明和决策记录。不要把产品资料写入 `docs/base/`，也不要把阶段性 prompt 或待办清单长期放进仓库文档。

## 9. 发布

```powershell
python tools\release.py --version 1.0.0 --kit qt5_15_2_msvc2019_x64-release --define APP_PRODUCT_DIR=app/my_app
```

发布脚本默认要求工作区干净，并先运行 non-UI 测试。Windows 生成便携 zip 和 NSIS 安装包，macOS 生成 zip 和 dmg。脚本不会自动创建 tag 或推送。

## 10. 交接完成检查

在产品仓库根目录检查：

```powershell
rg -n "Qt Desktop Template|app/template_app|Example Organization" README.md docs/products app
```

正常情况下，这条命令不应在产品 README、产品资料和 `app/<product>/` 中找到模板身份文本。`tools/scaffold.py` 和本复用指南中保留模板源路径是正常的。

再确认以下事项：

- 根 `README.md` 已经介绍产品，不再介绍如何创建产品。
- 产品有自己的 `CHANGELOG.md`。
- `app/template_app/` 已删除或明确标注为迁移参考。
- `.github/workflows/ci.yml` 已指向真实产品目录。
- 不再维护模板时，`docs/base/workflow/reuse-guide.md` 和 `docs/base/templates/` 已删除。
- `docs/base/` 只保留通用工程知识。
- `docs/products/<product>/` 承担产品业务资料。
- `tools/kits.local.json`、`CMakeUserPresets.json`、`build/` 和 `release/` 没有被提交。
