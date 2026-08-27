# 阶段 8 规格：框选批量拆除

> 实施者：builder（opencode）。规划/验收：主 agent。
> 规矩：不编译（主 agent 已在 WSL 侧打通 Windows 编译，由主 agent 负责）、不做任何 git 操作、代码注释用英文、完成后输出改动清单 + 调用点自查表。

## 背景

- 现状拆除（阶段 5a）：`EPlacementMode::Demolish` 模式下左键单击悬停建筑 → `HandleDemolish()` 逐个拆，`UBuildingSubsystem::Remove` 内部经 `ULogisticsSubsystem::OnBuildingRemoved` 级联清带。
- 阶段 7 拖拽铺带让"铺错一大片"成为常态，逐个拆太慢。
- 目标：Demolish 模式下在**空地**按住左键拖出矩形选框，松开拆掉框内所有建筑（带级联）。点建筑仍是单个拆，行为不变。

## 设计决策（已定，不要自行改方向）

### 交互模型（`UPlacementComponent`，Demolish 模式）

- **按下**（`WasInputKeyJustPressed(LMB)`）：
  - `PickBuildingUnderCursor()` 命中 → 走现有 `HandleDemolish()` 单拆（不变）；
  - 未命中（空地）→ 开始框选：`bIsMarqueeing = true`，记录 `MarqueeStart = 当前 cursor 地面点`（用未吸附的世界坐标即可，框选不需要网格）。
- **拖拽中每 tick**（`bIsMarqueeing`）：
  - 归一化矩形（min/max 两个角点）；
  - 用 `DrawDebugLine` 画矩形边框（Z=32，红色，厚度 2，风格沿用现有 debug 绘制）；
  - 对框内建筑画红色 footprint 盒高亮（判定见下），复用现有单拆高亮的画法（`GetFootprintHalfExtent`）；
  - 右键/Esc：取消框选（清 `bIsMarqueeing`），**不退出 Demolish 模式**。
- **松开**（`WasInputKeyJustReleased(LMB)`，`bIsMarqueeing` 时）：
  - 收集框内建筑 id（先收集到 `TArray<int32>`，再逐个 `Buildings->Remove(id)`——禁止边遍历 `GetAll()` 边 Remove）；
  - 级联清带由 `Remove → OnBuildingRemoved` 自动完成，不要手写；
  - 日志：`UE_LOG(LogTemp, Log, TEXT("Demolished %d buildings (marquee)."), Count)`；
  - 清框选状态，保持 Demolish 模式。

### 框内判定

- 用建筑**中心点** `FBuildingInstance::Position`（FVector2D）落在归一化矩形内即算（含边界）。不用 footprint 相交——中心点规则简单可控，框选手感可预期。

### 状态与清理

- 新增私有成员：`bool bIsMarqueeing = false;`、`FVector MarqueeStart = FVector::ZeroVector;`（或 FVector2D，与现有 cursor 地面点类型对齐即可）。
- `SelectNone`/`SelectBuilding`/`SelectBeltTool`/`SelectDemolishTool` 四个入口都要清 `bIsMarqueeing`（与它们清 `bIsDragging`/`DragWaypoints` 并列）。
- 类注释里 Demolish 的描述更新为"click a building to remove it, or drag on empty ground to marquee-remove many"。

### 明确不做

- 不做拆除撤销（Command 模式）——单独阶段；
- 不做 footprint 相交判定、不做控制台批量拆除命令；
- 不动 `UBuildingSubsystem::Remove` / `ULogisticsSubsystem`（级联已就绪）。

## 改动文件清单（预期）

1. `Source/BuildSim/Public/Interaction/UPlacementComponent.h` — 新成员 + 注释
2. `Source/BuildSim/Private/Interaction/UPlacementComponent.cpp` — Demolish 分支的按下/拖拽/松开逻辑 + 4 个 Select* 清理

## 验收标准（主 agent 编译 + 用户 PIE）

1. 单拆行为不变：点建筑 = 只拆它。
2. 空地拖框松开：框内建筑全拆、连带的带全清（`sim.validate` 对剩余图仍全 PASS）。
3. 框选途中右键/Esc：取消且留在 Demolish 模式。
4. 切工具后框选状态不残留。

## 完成后输出

- 改动文件 + 每个文件改了什么（清单）
- 自查表：框选状态在所有模式切换/取消路径上是否都复位
