# 阶段 11 规格：拆除撤销（快照式 undo）

> 实施者：builder（opencode）。规划/验收：主 agent。
> 规矩：不编译、不做 git、代码注释英文、完成后输出改动清单 + 自查表。

## 背景

- 阶段 8 框选批量拆除上线后，误拆一大片的代价变高，需要撤销。
- 已探明的现成机制（复用它们，不要新造）：
  - 建筑 id 单调递增（`NextId`），`BuildingIndexMap` 做 id→数组索引——**Remove 后 id 不复用**，所以撤销恢复会得到**新 id**，需要旧→新 id 重映射。
  - `Place(Type, Pos, Rot)` 返回新 id；`FBuildingInstance` 字段全公有——恢复时 `FindMut(newId)` 直接覆写 `RecipeId/Buffer/Progress/bCrafting/bCountsTowardMilestones` 即可，**不需要新的建筑 API**。
  - `Connect(From, To, Waypoints)` 的路径拼装带 1uu 去重：把存档的完整 Path（含两端端口）作为 Waypoints 传入，首尾端口会被去重，重建出**完全相同**的路径——**不需要新的路径 API**。
  - 唯一要加的模拟层 API：`ULogisticsSubsystem` 公开 `bool RestoreBeltItems(int32 From, int32 To, const TArray<FBeltItem>& Items)`——Connect 之后调用，整体替换 Items（存档的 Items 本就是 head-first 有序；非法/不存在返回 false）。

## 设计

### 撤销记录（UPlacementComponent 私有）

```cpp
struct FDemolishUndoRecord
{
    TArray<FBuildingSaveData> Buildings;      // 快照（含 bCountsTowardMilestones）
    TArray<int32>             OldIds;         // 与 Buildings 平行，用于 belt 端点重映射
    TArray<FBeltSnapshot>     Belts;
};
struct FBeltSnapshot
{
    int32 OldFrom, OldTo;
    TArray<FVector2D> Path;   // 完整路径（含端口），Connect 时作为 Waypoints 传入
    TArray<FBeltItem>  Items; // head-first
};
```

- 栈容量 8 条（超出丢最旧）。`Place` 新建筑**不清栈**（恢复遇占位冲突就部分恢复 + 警告日志，见下）。
- `sim.save`/`sim.load`/`sim.clear`/测试 rig `ClearAll` 后世界已变，旧记录可能大面积恢复失败——这是可接受的（部分恢复 + 日志），**不要**为此时清栈。
- **修订1（验收实踩）**：被拆建筑与**幸存建筑**之间的带，恢复时幸存端不在旧→新映射表里——端点解析须先查映射、未命中且旧 id 仍存在则按原样使用（幸存者保持原 id），否则这类带会被撤销丢失。

### 捕获时机（两处都要）

1. `HandleDemolish`（单拆）：Remove **之前**捕获该建筑 + 所有 touching 带（`ULogisticsSubsystem::GetLinks()` 里 From/To 命中者；`FindBelt` 拿 Path/Items）。
2. `HandleMarqueeEnd`（框拆）：Remove 循环**之前**一次性捕获：所有命中建筑 + touching 任一命中的带（含框内建筑之间的带）。整条记录 = 一次撤销单位。
   - 当前框拆日志在 Count==0 时静默（阶段 8 降噪）；捕获也要满足 Count>0 才压栈。

### 撤销触发

- **Demolish 模式下按 Z**（`WasInputKeyJustPressed(EKeys::Z)`）：弹栈恢复。
- **控制台 `sim.undo`**（任意时刻可用）：FSimConsole 经 `GetWorld()->GetFirstPlayerController()` → `ABuildSimPlayerController::GetPlacement()` 调 `UndoLastDemolish()`（参照 sim.play 拿 PC 的现有写法）。Placement 不存在（没 sim.play）时打警告日志。

### 恢复流程（`UndoLastDemolish()`）

1. 弹栈；逐建筑 `Place(Type, Position, Rotation)`：
   - 占位冲突 → 该建筑跳过（记 warning），不进映射表；
   - 成功 → 记 `旧id→新id` 映射，`FindMut(新id)` 覆写状态字段。
2. 逐带：两端旧 id 都在映射表 → `Connect(newFrom, newTo, Path)` → `RestoreBeltItems(newFrom, newTo, Items)`；任一端缺失 → 跳过 + warning。
3. 末尾日志：`Undo: restored X/Y buildings, P/Q belts.`。
4. DataVersion/LinksVersion 随 Place/Connect 自动递增，渲染自动刷新——不要手动碰版本号。

### 明确不做

- 不做放置撤销、不做 redo、不做跨存档持久化、不动 progression（Sink buffer 恢复即自然回补交付计数，completed 集不回滚——符合"完成集不回退"的现有语义）。

## 改动文件（预期）

1. `ULogisticsSubsystem.h/.cpp` — +RestoreBeltItems
2. `UPlacementComponent.h/.cpp` — 记录结构、捕获、UndoLastDemolish、Z 键
3. `FSimConsole.h/.cpp` — sim.undo
4. `SimTypes.h` — FBeltSnapshot 若放这里则注明（也可放 UPlacementComponent.h 私有区，推荐后者：交互层概念）

## 验收

1. `sim.test4` → 框拆中间 4 个 → Z → 全部回来，带和带上物品原样恢复，`sim.validate` 全 PASS。
2. 单拆 → Z 恢复。连拆 3 次 → Z×3 逐次恢复。
3. 拆后在原地放新建筑 → Z：冲突建筑跳过、其余恢复、日志有 warning。
4. `sim.undo` 在无 sim.play 时打警告不崩。

## 完成后输出

- 改动文件清单；自查表：所有压栈点 / 弹栈点 / id 重映射覆盖的字段
