# base 模块总览

`base/` 构建为静态库 `qt_base`，提供可复用的 Qt Widgets 应用基础设施。它只认识应用壳层的通用概念，不认识具体产品协议、文件格式或业务模型。

## 模块边界

```text
base/                      通用 Qt app 基础设施
cmake/                     CMake helper 和测试 helper
tools/                     构建、测试、安装、运行脚本
docs/base/                 base 和工程骨架文档
app/<product>/             产品业务、资源、手册、测试
docs/products/<product>/   产品长期资料
```

`base` 可以依赖 Qt Widgets 和通用第三方库，例如 spdlog；产品层可以依赖 `qt_base`，但 `base` 不能反向包含产品头文件、产品资源或产品策略。

## CMake 接口

`cmake/ProjectOptions.cmake` 提供当前仓库共享默认值，产品通过 CMake cache 变量覆盖这些默认值。`base/CMakeLists.txt` 再通过 CMake 编译定义接收这些产品信息：

```text
APP_DISPLAY_NAME
APP_ORGANIZATION_NAME
APP_ORGANIZATION_DOMAIN
APP_CONFIG_FILE_NAME
APP_TRANSLATION_PREFIX
APP_LOG_LEVEL
APP_LOG_CONSOLE
APP_LOG_OWN_CONSOLE
```

这些是共享工程接口，不是业务配置。产品应通过产品选项覆盖这些值，但不应把产品专用 key 或产品功能开关下沉到 `base`。

`APP_PRODUCT_DIR` 只用于顶层工程选择当前产品目录（相对仓库根或绝对路径）。模板仓库默认使用 `app/template_app`，不会编译进 `qt_base`。

## 代码职责

- `AppBaseContext`
  - 读取应用名、组织名、配置文件名、翻译前缀。
  - 统一生成配置文件路径、日志目录、翻译目录和 `.qm` 文件名。
- `AppBaseFileLogger`
  - 安装 spdlog 文件 sink 和可选 console sink。
  - 接管 Qt message handler。
  - 管理当前日志文件、日志目录、导出和保留期清理。
- `AppBaseLogger`
  - 提供按分类名获取 logger 的 facade。
  - base 只提供通用 `app` 分类；产品分类由产品层维护。
- `AppBaseSettings`
  - 保存/恢复 `QMainWindow` geometry/state。
  - 在 DPI 或屏幕变化时缩放、夹紧窗口 geometry。
- `AppBaseHighDpiPolicy`
  - 在 `QApplication` 创建前设置 Qt5/Qt6 兼容的高 DPI 策略。
- `AppBaseScreenProfile`
  - 根据可用屏幕尺寸和 device pixel ratio 判断 `Tiny` / `Compact` / `Regular`。
  - 提供窗口尺寸夹紧 helper。
- `AppBaseLocalization`
  - 从配置读取语言。
  - 按 `APP_TRANSLATION_PREFIX` 加载磁盘或资源中的 `.qm` 文件。
- `AppBaseStyle`
  - 加载 QSS，替换 light/dark 颜色 token。
  - 保存主题选择，支持 `system` / `light` / `dark`。
  - Windows 上刷新 native title bar 深色状态。
- `AppBaseDialogHelper`
  - 提供通用 info/warn/error/confirm message box helper。
- `AppBaseWidgetMetrics`
  - 根据控件字体和 style 计算 spin box / combo box 宽度。

## 不放进 base

- 产品业务设置项，例如自动加载项目、编辑器显示选项、warning suppression。
- 产品日志分类和业务事件。
- 产品文件格式、串口协议、控制器型号、硬件资料。
- 产品 UI 布局策略、设计图、用户手册。
- 阶段性 handoff、prompt、实现计划。

## 当前注意点

- `AppBaseContext` 内有示例默认值，正常产品构建应通过 CMake `APP_*` 定义覆盖。
- `AppBaseFileLogger::exportLogs()` 使用应用翻译前缀生成导出目录，避免绑定具体产品名。
- `AppBaseLocalization` 和 `AppBaseStyle` 使用配置文件里的 `general/language`、`general/theme`。这些是通用应用外观设置，不应扩展成产品业务设置仓库。

## 测试

base non-UI 测试覆盖：

```text
test_app_base_context
test_app_base_file_logger
test_app_base_logger
test_app_base_high_dpi_policy
test_app_base_settings
test_app_base_screen_profile
test_app_base_widget_metrics
```

推荐命令：

```powershell
python tools\test.py --kit qt5_15_2_msvc2019_x64-debug --label base
```
