# Qt 应用基础设置边界说明

日期：2026-06-10

本文说明模板 `base/`、产品层和 settings 的边界。目标是让工程骨架只负责“设置文件在哪里、窗口状态怎么恢复”，让产品层负责“当前产品有哪些偏好、哪些提示可隐藏、编辑器怎么显示”。

## base 可以包含什么

`base/AppBaseSettings` 只保留通用 Qt app 能力：

- 主窗口 geometry/state 保存与恢复。
- 跨 DPI / 跨屏幕恢复窗口尺寸和位置。
- 通过 `AppBaseContext::configFilePath()` 统一定位当前 app 的配置文件。

这些能力可以被不同产品复用，不包含产品业务 key，也不决定产品有哪些设置项。

另外，base 当前还维护两个通用外观/本地化设置：

- `general/language`：由 `AppBaseLocalization` 读取和写入。
- `general/theme`：由 `AppBaseStyle` 读取和写入，支持 `system` / `light` / `dark`。

这两个 key 只表达通用应用外观，不承载产品业务含义。

## base 不应包含什么

不要把具体产品设置项加到 `base/AppBaseSettings`，例如：

- 自动加载或保存某个产品项目。
- 编辑器显示选项。
- 业务 warning suppression。
- 产品 UI 中暴露的日志保留期偏好。
- 任何带有 LED FX、controller、zone、grid、protocol 含义的 key。
- warning suppression 的业务 key 或文案。
- editor preferences 里的产品显示选项。

如果一个 key 的含义需要读产品需求才能理解，它应放在产品层。

## 产品层放置方式

产品层自行定义产品偏好，并负责保存、迁移和测试这些设置。

迁移已有产品设置时应保持旧 group/key 字符串稳定，除非另有明确配置迁移计划。

## 边界记法

- `template/base`
  - 提供通用能力，不认识产品概念。
- `product`
  - 决定具体产品有哪些偏好、warning suppression 和 editor preferences。
- `settings`
  - 只负责存取和恢复，不负责定义业务含义。

这条边界的判断很简单：

- 如果值能在另一个产品里原样复用，就有机会放进 base。
- 如果值只有当前产品能解释，就留在 product。
- 如果值是在控制“哪些提醒可被隐藏”“编辑器界面怎么显示”，它就是产品策略，不是模板默认能力。

## 测试边界

base tests 只验证通用设置能力，例如窗口状态、DPI/geometry 和配置文件路径可用性。

产品偏好测试放在 app tests，覆盖：

- 默认值。
- 持久化。
- 旧 key 字符串不变。
- warning suppression 清空行为。

如果新增 base 设置能力，应先判断它是否能被另一个 Qt Widgets 产品原样复用；不能复用的留在产品层。

