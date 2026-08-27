# 阶段 7 规格：传送带拖拽铺路径

> 实施者：builder（opencode）。规划/验收：主 agent。
> 规矩：不编译（UE 工具链在 Windows）、不做任何 git 操作、代码注释用英文、完成后输出改动清单 + 调用点自查表。

## 背景

- 模拟层已就绪：`FBeltState.Path` 是任意折线，`ULogisticsSubsystem::EvalBeltPosition` 逐段走弧长，`ABeltRenderer::RebuildBeltBodies` 已按多段折线渲染带体，`sim.validate` 已检查"路径端点==端口"和"Length==折线弧长"。
- 现状交互是两段点击：`HandleBeltPickSource` / `HandleBeltPickTarget`，`Connect(From, To)` 内部 `BuildBeltPath` 只生成"输出端口→输入端口"两点直线（`ULogisticsSubsystem.cpp:36`）。
- 目标：按住左键从源建筑拖出、途中记录拐角点、在目标建筑上松开，生成带拐角的多段折线传送带。

## 设计决策（已定，不要自行改方向）

### 1. 模拟层：`Connect` 增加 waypoints 参数

- UFUNCTION 签名：`bool Connect(int32 From, int32 To, const TArray<FVector2D>& Waypoints)` + `meta = (AutoCreateRefTerm = "Waypoints")`（蓝图可省略）。
- **修订1（编译实踩）**：UHT 不支持 UFUNCTION 参数上的 C++ 默认值（`error: C++ Default parameter not parsed`），改为另加一个非 UFUNCTION 的 C++ 便捷重载 `bool Connect(int32 From, int32 To)` 转发空调用——现有 C++ 调用点（`ASimTestRig.cpp` 15 处）零改动。
- **修订2（PIE 实测实踩）**：相邻 2x2 建筑的输出/输入端口坐标可能完全相同（零长度传送带），1uu 去重会把路径塌缩成 1 个点，过不了 `sim.validate` 的 `Path.Num() >= 2` 检查。`BuildBeltPath` 末尾加"塌缩则复制该点"，保住"路径恒 ≥2 点"不变量；零长段渲染跳过、物品即时交接，行为正确。**注意**：复制必须先存局部变量再 `Add`——`Path.Add(Path[0])` 自我别名会触发 TArray 断言崩溃（修订2 初版实踩）。
- `BuildBeltPath` 改为 `TArray<FVector2D> BuildBeltPath(int32 From, int32 To, const TArray<FVector2D>& Waypoints) const;`：
  - 结果 = `{ 源输出端口, ...Waypoints..., 目标输入端口 }`，拼装时用容差 1uu 去掉与相邻点重合的退化点（写一个小的 `static void AppendPathPoint(TArray<FVector2D>&, FVector2D)` helper）。
  - 空 Waypoints → 与现在完全一致的两点直线。
- `Connect` 里 `State.Path = BuildBeltPath(From, To, Waypoints)`；`Length` 仍为 `ComputePathLength(Path)`。其余校验（建筑存在、From!=To、无重复边）不变。
- 头文件 `Connect` 注释更新：说明 Path = 端口 + 途中 waypoint + 端口，端点永远由模拟层按建筑几何生成。

### 2. 存档：`FBeltSaveData` 增加 Path

- `SimTypes.h`：`FBeltSaveData` 增加 `UPROPERTY(SaveGame) TArray<FVector2D> Path;`，并更新该结构上和 `FBeltState::Path` 上"Not saved — rebuilt on load"的过时注释（现在保存了）。
- `GatherBeltSaveData`：写 `S.Path = B->Path;`
- `LoadBeltSaveData`：`Src.Path.Num() >= 2` 时直接用 `Src.Path`；否则回退 `BuildBeltPath(From, To, {})`（兼容旧存档/直线带）。删掉那句 "Path is not saved" 注释。
- `RestoreLinks` 不变（它只有 links 没有路径，先建直线，`LoadBeltSaveData` 随后覆盖）。

### 3. 交互层：`UPlacementComponent` 的 ConnectBelt 模式改为按住拖拽

- 新增成员 `TArray<FVector2D> DragWaypoints;`。类注释里"click A, drag, release on B"的描述更新为真实的拖拽记录模型。
- **按下**（`WasInputKeyJustPressed(LeftMouseButton)`，原 `HandleBeltPickSource`）：cursor 在源建筑上才开始拖拽（`bIsDragging=true`、`DragSourceId`、清空 `DragWaypoints`）。
- **拖拽中每 tick**：取 cursor 地面点 → `UBuildingSubsystem::SnapToGrid` → 同时满足以下两个条件才 append 到 `DragWaypoints`：
  1. 与最后一个 waypoint 不同（snapped 点发生了变化）；
  2. `PickBuildingUnderCursor() == INDEX_NONE`（悬停在任何建筑上时不记点——这样源建筑脚下和目标建筑脚下的点都不会混进路径，路径端点永远由端口说了算）；
  - 上限 64 个点，到顶后不再添加。
- **预览**（沿用 DrawDebug 风格）：源建筑黄框保留；折线从 `Buildings->GetOutputPortWorld(DragSourceId)` 出发，逐段画过 `DragWaypoints`，最后一段连到当前 snapped cursor；黄色、Z=32、厚度 3。
- **松开**（`WasInputKeyJustReleased(LeftMouseButton)`，替代原 `HandleBeltPickTarget` 的触发时机）：
  - `PickBuildingUnderCursor()` 命中且 != DragSourceId → `Connect(DragSourceId, Target, DragWaypoints)`，成功/失败日志沿用现有风格；
  - 未命中或命中源建筑本身 → 静默取消本次拖拽；
  - 两种结局都 `bIsDragging=false; DragSourceId=INDEX_NONE; DragWaypoints.Reset();`，**保持在 ConnectBelt 模式**。
- **右键/Esc**：拖拽中取消本次拖拽（清三个状态）、非拖拽退出模式——现有逻辑已如此，保留。
- 退化路径：在源上按下、中途不经过任何新格子、直接在目标上松开 → Waypoints 为空 → 直线带，等价于旧行为。

### 4. 明确不做

- 不做自动寻路/曼哈顿路由、不做穿建筑检测、不沿路径自动放 belt 建筑、不改渲染器和 validate（它们已支持）。

## 改动文件清单（预期）

1. `Source/BuildSim/Public/Sim/ULogisticsSubsystem.h` — Connect 签名 + BuildBeltPath 签名 + 注释
2. `Source/BuildSim/Private/Sim/ULogisticsSubsystem.cpp` — Connect/BuildBeltPath 实现 + AppendPathPoint helper + Gather/Load 存取 Path
3. `Source/BuildSim/Public/Sim/SimTypes.h` — FBeltSaveData.Path + 注释更新
4. `Source/BuildSim/Public/Interaction/UPlacementComponent.h` — DragWaypoints 成员 + 注释
5. `Source/BuildSim/Private/Interaction/UPlacementComponent.cpp` — 拖拽状态机

## 验收标准（主 agent 逐行 diff 后，用户在 Windows 编译实测）

1. 所有现有调用点编译零改动：`ASimTestRig.cpp` 12 处 `Connect(a, b)` 靠默认参数走直线。
2. 拖一条 ≥1 个拐角的带 → `sim.validate` 的 path endpoints / path arc length 仍全 PASS（端点=端口、Length=弧长）。
3. 存档→读档后，带拐角的路径保持（Path 从存档恢复，不是直线重建）。
4. `sim.test3` 行为不变（直线带）。

## 完成后输出

- 改动文件 + 每个文件改了什么（清单）
- 调用点自查表：所有 `Connect(` / `BuildBeltPath(` 出现位置及是否需要改
- 存档兼容性说明
