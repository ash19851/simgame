# 阶段 9 规格：内容扩充（零件产业链）+ 测试 rig 进度隔离

> 实施者：builder（opencode）。规划/验收：主 agent。
> 规矩：不编译、不做任何 git 操作、代码注释用英文、DisplayName 沿用现有英文风格、完成后输出改动清单 + 调用点自查表。

## 背景

- 现有内容链：铁矿/铜矿 → 铁锭/铜锭 → 齿轮（3 配方 3 里程碑，GearWorks 是最终胜利）。
- 已确认的基础设施：配方支持多原料多数量（`CanStart`/`ConsumeInputs` 按 Count 处理）；里程碑按 Sink buffer 实收计数；`bIsFinalVictory` 决定胜利；默认解锁 = Miner/Belt/Factory/Sink + SmeltIron，其余全锁；交互层执法（`sim.recipe`/放置查锁），模拟层宽容（测试 rig 的 `SetRecipe` 不受锁影响）。
- 问题：测试 rig 的 Sink 真实送货会推进里程碑（sim.test3 一跑直接 VICTORY），污染进度。

## Part A：新内容（5 物品 / 5 配方 / 3 新里程碑）

### 新物品 tag（`SimGameplayTags.h/.cpp`）

`Item.Part.Plate`（铁板）、`Item.Part.Screw`（螺丝）、`Item.Part.Wire`（铜线）、`Item.Part.Circuit`（电路板）、`Item.Part.Controller`（控制器）。
访问器命名沿用现有模式：`Item_Part_Plate()` 等；`Register()` 里同步注册。

### 新配方（`USimContentRegistry::EnsureSyntheticDefaults`，全部挂在 Factory 上）

**追加在现有 3 个之后，不许动现有顺序**（Smelt=0、SmeltCopper=1、MakeGear=2 是 sim.test3 的硬编码索引）：

| 索引 | tag | 名称 | 输入 | 输出 | 时长 |
|---|---|---|---|---|---|
| 3 | Recipe.RollPlate | Roll Plate | 1×铁锭 | 1×铁板 | 1.0s |
| 4 | Recipe.TwistScrew | Twist Screw | 1×铁板 | 2×螺丝 | 1.0s |
| 5 | Recipe.DrawWire | Draw Wire | 1×铜锭 | 2×铜线 | 1.0s |
| 6 | Recipe.PrintCircuit | Print Circuit | 2×铜线 + 1×铁板 | 1×电路板 | 2.0s |
| 7 | Recipe.AssembleController | Assemble Controller | 1×电路板 + 1×齿轮 + 4×螺丝 | 1×控制器 | 3.0s |

### 里程碑链（GearWorks 不再是终点）

- **GearWorks 改**：删 `bIsFinalVictory = true`；Description 去掉 "final victory"；新增解锁 `Recipe_RollPlate` + `Recipe_TwistScrew`。
- **新增 Milestone.PartsShop**「Parts Shop」：送 20×螺丝 → 解锁 `Recipe_DrawWire` + `Recipe_PrintCircuit`。
- **新增 Milestone.Electronics**「Electronics」：送 10×电路板 → 解锁 `Recipe_AssembleController`。
- **新增 Milestone.Automation**「Automation」：送 5×控制器 → `bIsFinalVictory = true`（新终点）。
- 注册顺序：IronAge、CopperAge、GearWorks、PartsShop、Electronics、Automation（registry 和 progression 两处都按此序）。

## Part B：测试 rig 进度隔离 + sim.test4

### bCountsTowardMilestones 标记

- `FBuildingInstance` 加 `bool bCountsTowardMilestones = true;`（注释：test rigs set false on their sinks so test runs never advance milestones）。
- `UProgressionSubsystem::CountSinkDeliveries` 跳过 `bCountsTowardMilestones == false` 的 Sink。
- `UBuildingSubsystem::Place` 保持签名不变；测试 rig 放置后把返回 id 对应的实例标记为 false（找 rig 里 Sink 的放置点，放完置标记——通过 `FindMut`）。
- **存档**：该标记进 `FBuildingSaveData`（`UPROPERTY(SaveGame)`，默认 true），读档恢复——否则读档后测试 Sink 又开始计数。
- sim.test2 / sim.test3 的 Sink 也补上标记（追溯修复污染）。

### sim.test4（全链验证场景）

照 `ASimTestRig` 现有 test 的模式写一个 `RunFullChainTest()` + 控制台命令 `sim.test4`：
铁矿→铁锭→铁板→螺丝 ┐
铜矿→铜锭→铜线────────┼→ 电路板(2线+1板) → 控制器(1板+1齿轮+4螺丝) → Sink
齿轮厂(双锭→齿轮)──────┘（齿轮从 test3 同款双锭齿轮厂接出）
- 建筑全在网格上、端口连线（直线即可）；每座 Factory 用 `SetRecipe` 按上表索引设配方；Sink 置 `bCountsTowardMilestones=false`。
- 日志输出仿 test3：一句话链路图 + 提示 sim.stats/sim.validate。

## 明确不做

- 不加新建筑类型、不动经济/物流模拟逻辑、不做 UI；
- 不动现有 3 个里程碑的 Requirements 和 IronAge/CopperAge 的解锁列表。

## 改动文件清单（预期）

1. `SimGameplayTags.h/.cpp` — 8 个新 tag 访问器 + 注册
2. `USimContentRegistry.cpp` — 5 配方 + 3 里程碑 + GearWorks 修改
3. `SimTypes.h` — `FBuildingInstance::bCountsTowardMilestones` + `FBuildingSaveData` 对应字段
4. `UProgressionSubsystem.cpp` — CountSinkDeliveries 跳过逻辑
5. `UBuildingSubsystem.cpp/.h` — 存读档带上该字段（若存读档在别处实现则指出实际文件）
6. `ASimTestRig.cpp/.h`、`FSimConsole.cpp/.h` — sim.test4 + test2/test3 的 Sink 标记

## 验收标准

1. sim.test3 行为不变（配方索引未动），且不再推进任何里程碑（Sink 已隔离）。
2. sim.test4 跑起来后 Sink 持续收控制器；sim.validate 全 PASS；`sim.goals` 显示 6 个里程碑且**无一个被 test4 推进**。
3. 手动（或 unlockall 后）按里程碑链逐层解锁：GearWorks→PartsShop→Electronics→Automation，最终 VICTORY 在 Automation 触发。
4. 存档→读档：Sink 的隔离标记保持。

## 完成后输出

- 改动文件清单 + 每文件改了什么
- 自查表：配方索引表（0–7）、里程碑注册顺序、所有写 `bCountsTowardMilestones` 的点
