# 重构规格：网格化放置 + 端口化传送带 + 物品碰撞一致性

**状态**：待执行（执行者：opencode，规划/验收：主规划agent）
**背景**：第 0 阶段骨架可跑，但实际游玩暴露两个致命体验问题：

1. **传送带连接无法对齐建筑物** —— 建筑落在鼠标裸坐标上（无网格、无吸附、旋转被渲染层忽略），
   传送带是不可见的中心到中心直线，物品的屏幕位置由渲染器用另一套坐标系推算，永远对不齐。
2. **物品之间无碰撞（视觉上）** —— 模拟层单条带内其实有间距逻辑，但渲染映射与模拟不一致，
   物品方块在屏幕上挤压/重叠/瞬移，看起来就是没有碰撞。

## 根因（已在代码中确认，不要再排查）

- `UPlacementComponent::HandlePlaceBuilding` 直接用鼠标射线落点 `Place(ActiveTool, Pos2D)`，无网格吸附，无旋转。
- `ABuildingRenderer::Tick` 只用 `B.Position` 构造 FTransform，**完全忽略 `B.Rotation`**；缩放用 `Def->Radius/50` 拍脑袋。
- `ULogisticsSubsystem::ComputeBeltLength` 用**中心距**作为带长（`ULogisticsSubsystem.cpp:25-34`）。
- `ABeltRenderer::Tick:97-102` 却用**边缘到边缘**做 `Lerp(Start, End, Distance/Length)` —— 两套坐标系，物品出生点、移动速度、终点全部错位。
- 传送带**没有带体渲染**，只有物品方块（`ABeltRenderer` 只有 per-item ISM），玩家看不见连接关系。
- 物品视觉尺寸（cube × 0.08 = 8u）与模拟 `ItemSize=16` 不一致，间距在屏幕上被压缩/拉伸。
- 建筑 footprint 只有一个标量 `Radius`（`UBuildingDataAsset.h:32`），无法表达矩形占地和方向性端口。

## 目标架构

### 原则（沿用现有架构铁律，不得破坏）

- 模拟层 = 纯结构体 + Subsystem，**不引用 Actor**；表现层只读模拟数据。
- 固定步长 tick 不变；倍速 = 多跑 tick。
- 数据驱动：新字段加在 `UBuildingDataAsset` 上，策划改表不改代码。
- **距离→世界坐标的映射只能有一个所有者：模拟层**。渲染器调用模拟层 API，禁止自己换算。

### A. 网格与占地（阶段 1）

- 世界网格常量 `USimRootSubsystem::GridCellSize = 128.f`（与建筑尺度匹配）。
- `UBuildingDataAsset` 新增：
  - `FIntPoint FootprintCells = (1,1)` —— 占地（格）。Miner/Belt/Splitter = 1×1，Factory/Sink = 2×2。
  - 保留 `Radius` 字段但标记为废弃兼容（空间索引仍可用外接圆半径，避免重写 `QueryRadius`）。
- `FBuildingInstance` 的 `Rotation` 语义改为**只取 0/90/180/270 四个值**（float 存储，放置时量化）。
- `UBuildingSubsystem::Place` 前置吸附：把传入坐标吸附到网格（footprint 中心对齐格点），
  按 footprint 做逐格占用检查（替换/包装现有 `IsLocationFree` 的圆形判定为 AABB 判定）。
- `UPlacementComponent`：放置预览吸附到网格显示 footprint 矩形（绿=可放，红=占用）；
  `R` 键循环旋转 90°（`WasInputKeyJustPressed(EKeys::R)`），放置时把当前旋转传给 `Place`。
- 存档：`FBuildingSaveData.Rotation` 字段已存在，确保真的写入/读回。

### B. 端口与传送带路径（阶段 2，模拟层）

- 每个建筑有**输入端口**和**输出端口**（世界坐标点，位于 footprint 边缘中点）：
  - 默认规则：输出端口 = footprint 东边缘中点，输入端口 = 西边缘中点，随 `Rotation` 旋转。
  - `UBuildingDataAsset` 可选覆盖：`FVector2D InputPortLocal` / `OutputPortLocal`（格内局部坐标，NaN/零值表示用默认规则）。
  - API 放在 `UBuildingSubsystem`：`FVector2D GetInputPortWorld(int32 Id) const` / `GetOutputPortWorld(int32 Id) const`。
- `FBeltState` 新增 `TArray<FVector2D> Path`（世界坐标折线）：
  - `Connect()` 时计算：`Path = { 源输出端口, 目标输入端口 }`（直线；折线能力留给以后），
    `Length` = 折线总长。删除中心距旧逻辑。
  - 新增 `FVector2D ULogisticsSubsystem::EvalBeltPosition(const FBeltState&, float Distance)`（或在 `FBeltState` 上加方法）——
    距离→世界坐标的唯一实现。渲染器必须调它。
  - `RestoreLinks`（读档）时同样重建 Path。
- 带速/物品尺寸：`FBeltState.Speed` 保持 200，`ItemSize` 提为常量 `ULogisticsSubsystem::BeltItemSize = 24.f`
  （视觉尺寸必须与它一致，见阶段 3）。
- 跨带交接（`Tick` 里 pass-through）逻辑不变：头部物品交给下游带尾，间距检查沿用 `ItemSize`。
  因为下游带 Path 起点 = 上游带 Path 终点（同一建筑的入/出端口相邻），交接在视觉上连续。

### C. 渲染层（阶段 3）

- `ABeltRenderer` 重写：
  - **带体**：每条带的每段 Path 用一个拉伸 cube ISM 实例（长=段长，宽=32，厚=6，Z=4）渲染，
    沿段方向旋转。带体只在链接集合变化时重建（监听链接数变化或每帧比对 `GetLinks().Num()`）。
  - **物品**：每帧用 `EvalBeltPosition` 取世界坐标，cube 缩放 = `ItemSize/100`（即视觉尺寸严格等于模拟间距），
    Z=16。按物品 tag 分 ISM（沿用现有结构）。
  - 删除 renderer 里的 Dir/Start/End/Lerp 旧映射和 `bOneTimeDiag` 诊断代码。
- `ABuildingRenderer`：
  - FTransform 必须带 `B.Rotation`（Z 轴旋转）。
  - 缩放按 footprint：`Scale = FootprintCells * GridCellSize / 100`（X/Y），Z 保持 1（或按类型微调，简单即可）。
  - 缓存失效 bug 顺手修：现在只在 `Count` 变化时重建，读档后同数量会显示旧状态 ——
    加一个简单版本号：`UBuildingSubsystem` 维护 `int32 DataVersion`（Place/Remove/Load 时 ++），renderer 比对版本号。
- `UPlacementComponent` 预览：footprint 矩形线框 + 旋转指示（朝向箭头线），替换现在的 `DrawDebugSphere`。

### D. 验证与收尾（阶段 4）

- 新增控制台命令 `sim.validate`（注册在现有 console 文件里，注意 `FSimConsole.cpp` 与 `SimConsole.cpp`
  有两个文件，先确认哪个是活的，别改错）：
  - 遍历每条带：断言物品按 Distance 严格降序、相邻间距 ≥ ItemSize - 0.01、Distance ∈ [0, Length]；
  - 断言每个建筑坐标在网格上（Position 与 GridCellSize 对齐，容差 0.01）；
  - 断言每条带 Path 首尾分别等于源输出端口、目标输入端口（容差 0.01）。
  - 输出每项 PASS/FAIL 计数。这是以后回归"无碰撞/对齐"的自动化手段。
- 更新 `ASimTestRig` 两个场景的坐标到网格对齐值（128 的倍数）。
- 更新 `README.md`：目录结构补上 Interaction/Renderer/ContentRegistry，"已知边界"里划掉已完成项，
  命令表加 `sim.validate`。
- 更新 `AGENTS.md` 不存在则不用建。

## 明确不做（防止 scope 蔓延）

- 不做 Mass/物品实体化（那是下一阶段）。
- 不做多段折线寻路/传送带交叉桥/地下带。
- 不做四叉树、拆除撤销、科技树。
- 不新增 `/Game/` 内容资产，合成 def 继续用。
- 不改 `USimRootSubsystem` 的调度器、`UEconomySubsystem` 的生产逻辑。
- 不创建 git commit（由用户决定）。

## 接口约束

- 只改 `Source/BuildSim/` 下的文件。`.Target.cs`、`Build.cs` 不应需要动（不引新模块——
  现有依赖已含 UMG/Engine 等；若确需新模块，停下来报告）。
- 所有新增 UFUNCTION/UPROPERTY 遵循现有命名与注释风格（英文注释，与现有一致）。
- 环境无法编译（UE 工具链在 Windows 侧）：**用 `grep`/阅读确保所有调用点同步更新**，
  每个阶段结束输出"改动文件清单 + 调用点一致性自查表"。禁止留下编译错误级别的疏忽
  （如改了签名没改调用方）。
