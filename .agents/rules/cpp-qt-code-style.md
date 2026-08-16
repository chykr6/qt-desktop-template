# C++/Qt 代码规范

本文件是可复用的 C++/Qt 代码风格规则。示例中可能出现产品相关命名，但规则本身面向所有 Qt/C++ 桌面工程。

## 适用范围

- 适用于自研的应用、库和测试代码。
- 不适用于 vendored（第三方）或生成的代码。
- 每个工程要显式声明支持的 Qt 版本；如果同时支持 Qt5 和 Qt6，新代码必须两者兼容，除非任务明确收窄目标。

## 魔法数字

当读者无法从上下文直接理解一个数值字面量的业务或技术含义时，它就是魔法数字。

以下场景优先用有名字的 `constexpr`：

- 文件格式或协议结构，例如头大小、字节偏移、标记值、固定块长度。
- 硬件或控制器约束，例如通道数、存储上限、帧上限、支持的像素数。
- 业务规则，例如默认帧数、缩放阈值、时间上限、告警阈值、选择上限。
- 渲染算法，例如颜色通道最大值、网格线阈值、亮度缩放、对比度截断。
- 重复出现的、定义统一视觉节奏的 UI 尺寸或布局值。

以下数值字面量可以保持内联，因为局部语义足够明显：

- 用于索引、判空、哨兵比较或简单自增的 `0`、`1`、`-1`。
- 只在单个控件局部使用一次的小型 Qt 布局值，例如一次性的 margin 或 spacing。
- 测试样例中作为断言期望值的字面量。
- 枚举线上值，此时枚举声明本身就是命名的事实来源。

UI 尺寸属于需要权衡的情况：

- 一次性控件尺寸在视觉调试期间可以内联。
- 重复出现的尺寸应命名。
- 编码了产品决策的尺寸即使只出现一次也应命名。
- 不要把每个 margin 都抽成常量，那会让布局代码更难读。

按含义命名，而不是按值命名：

```cpp
constexpr int kFrameHeaderBytes = 3;
constexpr int kColorChannelMaximum = 255;
constexpr int kMinimumReadableCellWidth = 24;
```

避免"值形状"的命名：

```cpp
constexpr int kThree = 3;
constexpr int kDefault255 = 255;
```

## 命名

名字应优先标识工程概念，其次才是存储或 UI 细节。

工程领域术语要一致。例如 LED 编辑器可能约定：

- 始终使用产品的领域词汇。
- 把 model、workflow、UI 术语区分清楚。
- 显式命名转换边界。
- `row` 和 `column` 只用于可视网格坐标。
- `cell` 表示一个可编辑数据位置。
- `component` 表示 RGB/RGBW 通道投影。

新代码避免老旧或泛化命名：

- 模块改名后不要保留旧功能名。
- 替换实现后不要保留旧 UI 抽象名。
- 除非作用域极小或类型已让含义清晰，否则避免 `data`、`value`、`item`、`info`、`state`、`result`、`options`。

布尔命名应以意图开头：

- `is...` 表示状态。
- `has...` 表示包含关系。
- `can...` 表示能力。
- `should...` 表示策略。
- `needs...` 表示需要后续处理。

示例：

```cpp
bool isReady = false;
bool hasSelection = false;
bool canSave = false;
bool shouldConfirm = false;
```

## 分层词汇

领域/model 代码不应使用 UI 词汇，除非它确实在映射到视图：

- 领域层：`lineIndex`、`frameIndex`、`zoneIndex`。
- 网格/model 层：`visualRow`、`visualColumn`、`dataRow`、`dataColumn`。
- 控件层：`button`、`panel`、`dialog`、`selection`、`viewport`。

在层之间转换时，命名边界：

```cpp
const DataIndex dataIndex = mapping.indexAt(visualRow, visualColumn);
const int itemIndex = dataIndex.itemIndex;
```

## 头文件包含

- 头文件应直接包含它用到的东西。
- 不要依赖另一个工程头文件来间接引入所需类型。
- 头文件只在需要指针或引用时优先使用前向声明。
- 领域头文件避免循环包含。
- 测试应包含它直接构造的类型所对应的领域头文件。

## Qt 兼容性

- 模板支持矩阵：Qt 5.15.2（x64 / x86）与 Qt 6.8.3（x64），默认用 Qt 5.15.2 构建 x64。
- 优先使用两个版本都提供的 API。
- 信号重载连接用 `QOverload` 或带类型的 lambda 显式指定。
- 测试里小心事件构造函数；Qt 各版本的事件构造函数签名可能不同。
- 未评估启动成本前，不要引入大范围应用样式表。

## 测试

- 对 non-UI 的领域/model/io/build 行为跑自动化测试。
- UI 布局和交互改动可以由 agent 编译，但视觉验收默认留给 owner/人工，除非明确要求。
- 加载 fixture 的测试应使用来自 CMake/Qt Test 的源码目录路径，而不是可执行文件相对路径。
