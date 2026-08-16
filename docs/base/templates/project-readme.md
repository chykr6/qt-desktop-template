# <产品名称>

<!-- 这是复用模板后的产品仓库 README 模板。请删除本注释，并用产品事实替换所有尖括号占位符。 -->

<产品名称> 是一个 <一句话说明产品用途> 的 Qt Widgets 桌面应用。

## 项目简介

- 产品用途：<解决什么问题>
- 目标用户：<谁使用>
- 当前版本：<版本号或“见发布记录”>

## 快速开始

### 环境要求

- CMake 3.24 或更高版本。
- Ninja。
- Python 3。
- Qt 5.15.2 或 Qt 6.8.3，具体支持范围以本项目构建配置为准。
- 与 Qt 套件匹配的编译器环境。

### 配置本机 Kit

复制示例并填写本机 Qt 路径：

```powershell
Copy-Item tools\kits.example.json tools\kits.local.json
python tools\presets.py generate
```

### 构建和测试

```powershell
python tools\build.py --kit <kit>-debug --define APP_PRODUCT_DIR=app/<产品目录>
python tools\test.py --kit <kit>-debug --define APP_PRODUCT_DIR=app/<产品目录>
```

默认只运行 non-UI 测试。UI 测试由产品团队手动验收。

## 目录说明

- `app/<产品目录>/`：产品代码、资源、翻译和产品测试。
- `base/`：可复用 Qt 应用基础设施。
- `cmake/`：共享 CMake 选项和测试辅助模块。
- `tools/`：构建、测试、翻译、安装和发布工具。
- `docs/base/`：共享工程知识，不放产品业务说明。
- `docs/products/<产品目录>/`：产品业务、协议、文件格式和用户资料。

## 开发文档

- 构建流程：`docs/base/workflow/build-workflow.md`
- 工程架构：`docs/base/architecture/overview.md`
- 产品资料：`docs/products/<产品目录>/`
- Agent 规则：`AGENTS.md`、`.agents/README.md`

## 发布

```powershell
python tools\release.py --version <版本号> --kit <kit>-release --define APP_PRODUCT_DIR=app/<产品目录>
```

发布前请确认版本号、non-UI 测试、安装包内容和产品手动验收结果。

## 文档边界

产品 README 只介绍当前产品。通用 Qt/CMake 说明放在 `docs/base/`，产品业务资料放在 `docs/products/<产品目录>/`；不要把模板仓库说明复制回产品 README。
