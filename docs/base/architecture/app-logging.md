# Qt 应用基础日志使用说明

日期：2026-06-10

本文说明模板 `base/` 日志基础设施怎么用。当前实现只提供基础 logger 安装、文件落地、导出、保留期清理和通用 logger facade；具体产品的业务日志分类和业务事件应由产品 app 层接入。

## 当前能力

- `AppBaseFileLogger`
  - 负责安装文件 logger 和可选 console logger。
  - 负责接管 Qt message handler，把 Qt debug/info/warn/critical 写入同一套日志。
  - 负责日志目录、当前日志文件路径、日志导出和保留期清理。
  - 对外入口 `AppBaseFileLogger::install()` 保持不变，由产品 `main.cpp` 启动时调用。
- `AppBaseLogger`
  - 负责提供稳定分类 logger。
  - 产品代码通过分类名拿 logger，不直接散落 logger 名称字符串。
  - `base` 只保留应用级分类能力，例如 `app`。
  - 产品业务分类不应放回 `base`，应由产品层定义和维护。

## 边界说明

- `base`
  - 管理 logger 安装、文件路径、console sink、导出、保留清理、通用分类入口。
  - 不知道当前产品的业务分类名。
- `product`
  - 定义自己的业务分类，例如 `project`, `io`, `edit`, `ui`。
  - 决定什么时候打这些分类日志。
- `settings`
  - 只影响日志基础设施的通用行为，例如保留期和是否清理旧文件。
  - 不负责定义产品分类。

## 用户怎么拿日志

应用启动后会写入当前日期日志文件：

```text
AppBaseFileLogger::currentLogFilePath()
```

日志目录：

```text
AppBaseFileLogger::logDirPath()
```

产品 UI 可以提供类似入口：

- `Open Log Directory`
- `Export Logs...`

导出应调用：

```cpp
AppBaseFileLogger::exportLogs(targetDirPath, &errorMessage);
```

当前实现会把近期 `log_*.txt` 复制到用户选择目录下的 `<translation-prefix>_logs_yyyyMMdd_HHmmss` 文件夹。

## 构建时日志开关

日志等级和 console sink 默认行为由 CMake cache 变量控制：

```text
APP_LOG_LEVEL
APP_LOG_CONSOLE
APP_LOG_OWN_CONSOLE
```

默认约定：

- Debug / RelWithDebInfo：`APP_LOG_LEVEL=DEBUG`，`APP_LOG_CONSOLE=ON`。
- Release / MinSizeRel：`APP_LOG_LEVEL=INFO`，`APP_LOG_CONSOLE=OFF`。
- Windows Debug / RelWithDebInfo 默认 `APP_LOG_OWN_CONSOLE=ON`，Release / MinSizeRel 默认 `OFF`。

Windows 上需要注意：如果 executable 使用 `WIN32` GUI 子系统，即使安装 stdout console sink，PowerShell / cmd 里也不一定能看到输出。因此产品 exe target 应让 `APP_LOG_CONSOLE=ON` 的构建使用 console 子系统，让终端输出真实可见；`APP_LOG_CONSOLE=OFF` 的 Release 构建继续使用 GUI 子系统。

可以在构建时覆盖：

```powershell
python tools\build.py --kit qt5_15_2_msvc2019_x64-debug --define APP_LOG_LEVEL=INFO --define APP_LOG_CONSOLE=OFF --skip-tests
```

产品入口不解析日志命令行参数；`main.cpp` 只调用 `AppBaseFileLogger::install(...)`。

## 开发时怎么写日志

先包含 facade：

```cpp
#include "base/app_base_logger.h"
```

拿分类 logger：

```cpp
auto log = AppBaseLogger::category(AppBaseLogger::appCategory());
if (log) {
    log->info("startup version={} logFile={}",
              version.toStdString(),
              AppBaseFileLogger::currentLogFilePath().toStdString());
}
```

不要在业务代码里直接配置 spdlog sink、pattern 或文件路径。这些属于 `AppBaseFileLogger` 的职责。

## 分类选择

- `app`
  - 应用启动、版本、Qt 版本、全局环境。
- 产品业务分类
  - 项目 open/save、业务文件 import/export、设备通讯、编辑操作、UI 编排等。
  - 分类名应稳定，方便现场排障时搜索。

业务分类由产品层定义，不由 base 模块声明。

## 等级约定

- `debug`
  - 正常流程细节，例如容量、布局 profile、progress step 摘要。
- `info`
  - 用户动作成功或关键流程开始，例如打开项目、保存项目、导入导出、发送开始/成功/取消。
- `warn`
  - 可恢复异常，例如自动加载失败、设备不可用、导入文件不匹配、timeout。
- `error`
  - 操作失败，例如保存失败、导入失败、设备打开失败、协议 ACK mismatch。
- `critical`
  - Qt fatal 或不可恢复错误。

## 写日志的边界

应该记录：

- workflow 边界：begin / success / failed。
- 输入摘要：路径、业务对象 id/name、计数、设备名。
- 失败诊断：error message、failed step、expected/actual response。
- 用户现场复现需要的上下文。

不应该记录：

- 高频 repaint、hover、每个 cell 操作。
- 用户弹窗已经足够表达的重复提示，除非它关联失败诊断。
- 密码、密钥、完整隐私数据。
- 会改变业务协议或业务行为的副作用。

## 当前能力边界

base 层能稳定做到：

- 安装文件 logger。
- 查询是否安装：`AppBaseFileLogger::isInstalled()`。
- 查询是否启用 console sink：`AppBaseFileLogger::isConsoleEnabled()`。
- 查询当前日志等级：`AppBaseFileLogger::currentLogLevelName()`。
- 用 `AppBaseLogger::category(...)` 获取分类 logger。

不能指望 base 自动产生完整业务事件。业务事件接入应在产品 app 层按 workflow 边界补充。

## 不要回退的边界

以下内容不应再放回 `base`：

- 产品日志分类常量。
- 产品 warning suppression 相关日志文案。
- 编辑器偏好变化日志。
- 与具体产品业务流程强绑定的分类选择。

## 测试

base 层日志 API 由以下测试覆盖：

```powershell
python tools\test.py --kit qt5_15_2_msvc2019_x64-debug --label base
```

当前覆盖点：

- `AppBaseLogger` 分类名稳定。
- 分类 logger 可获取。
- `AppBaseFileLogger::currentLogLevelName()` 有可用返回值。
- 既有 log cleanup / export 行为保持可测。

