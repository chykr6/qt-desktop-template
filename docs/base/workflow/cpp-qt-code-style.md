# C++/Qt Code Style

This document captures reusable C++/Qt style rules. Project-specific names may appear as examples, but the rules are meant to be portable across Qt/C++ desktop projects.

## Scope

- Applies to first-party application, library, and test code.
- Does not apply to vendored or generated code.
- Keep the supported Qt versions explicit for each project. If a project supports both Qt5 and Qt6, new code must stay compatible with both unless a task narrows the target.

## Magic Numbers

A numeric literal is a magic number when the reader cannot understand its business or technical meaning from the immediate expression.

Prefer a named `constexpr` when the value represents:

- File format or protocol structure, such as header sizes, byte offsets, marker values, or fixed block lengths.
- Hardware or controller constraints, such as channel counts, storage limits, frame limits, or supported pixel counts.
- Business rules, such as default frame counts, zoom thresholds, time limits, warning thresholds, and selection limits.
- Rendering algorithms, such as color-channel maxima, grid-line thresholds, brightness scaling, and contrast cutoffs.
- Repeated UI dimensions or layout values that define a common visual rhythm.

Numeric literals may stay inline when they are locally obvious:

- `0`, `1`, and `-1` used for indexing, empty checks, sentinel comparisons, or simple increments.
- Small Qt layout values used once in a local widget, such as one-off margins or spacing.
- Test sample values where the literal is the expected value being asserted.
- Enum wire values where the enum declaration itself is the named source of truth.

UI sizes are a judgment call:

- A one-off control size may remain inline while the UI is being visually tuned.
- Repeated dimensions should be named.
- A size that encodes a product decision should be named even if it appears once.
- Avoid extracting every margin into a constant if it makes layout code harder to scan.

Name constants by meaning, not by value:

```cpp
constexpr int kFrameHeaderBytes = 3;
constexpr int kColorChannelMaximum = 255;
constexpr int kMinimumReadableCellWidth = 24;
```

Avoid value-shaped names:

```cpp
constexpr int kThree = 3;
constexpr int kDefault255 = 255;
```

## Naming

Names should identify the project concept first and the storage or UI detail second.

Use project domain terms consistently. For example, an LED editor might use:

- Use the product's domain vocabulary consistently.
- Keep model, workflow, and UI terms distinct.
- Name conversion boundaries explicitly.
- `row` and `column` for visual grid coordinates only.
- `cell` for one editable data location.
- `component` for RGB/RGBW channel projection.

Avoid old or generic names in new code:

- Do not keep old feature names after a module rename.
- Do not keep old UI abstraction names after replacing an implementation.
- Avoid `data`, `value`, `item`, `info`, `state`, `result`, and `options` unless their scope is tiny or the type makes the meaning obvious.

Boolean names should start with intent:

- `is...` for state.
- `has...` for containment.
- `can...` for capability.
- `should...` for policy.
- `needs...` for required follow-up work.

Examples:

```cpp
bool isReady = false;
bool hasSelection = false;
bool canSave = false;
bool shouldConfirm = false;
```

## Layer Vocabulary

Domain/model code should not use UI vocabulary unless it is explicitly mapping to a view:

- Domain: `lineIndex`, `frameIndex`, `zoneIndex`.
- Grid/model: `visualRow`, `visualColumn`, `dataRow`, `dataColumn`.
- Widgets: `button`, `panel`, `dialog`, `selection`, `viewport`.

When converting between layers, name the boundary:

```cpp
const DataIndex dataIndex = mapping.indexAt(visualRow, visualColumn);
const int itemIndex = dataIndex.itemIndex;
```

## Includes

- Headers should include what they use directly.
- Do not rely on another project header to include a required project type.
- Prefer forward declarations in headers when only pointers or references are needed.
- Keep circular includes out of domain headers.
- Tests should include the domain headers for the types they construct directly.

## Qt Compatibility

- Prefer APIs available in Qt 5.15 and Qt 6.x.
- Keep signal overload connections explicit with `QOverload` or a typed lambda.
- Be careful with event constructors in tests; Qt event constructor signatures differ across versions.
- Do not introduce broad application stylesheets without measuring startup cost.

## Tests

- Run automated tests for non-UI domain/model/io/build behavior.
- UI layout and interaction changes may be compiled by the agent, but visual review can remain owner/manual unless explicitly requested.
- Tests that load fixtures should use source-directory paths from CMake/Qt Test, not executable-relative paths.
