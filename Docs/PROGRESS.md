# BuildSim 进度记录（截至 2026-08-27）

> 本文档是跨会话的恢复锚点：记录了已完成工作、关键架构决策、协作流程和待办。
> 恢复工作时先读本文件 + `Docs/REFACTOR-GridBelts.md` + `README.md`。

## 当前状态

- **代码**：阶段 1–7 全部完成并经逐行 diff 验收。**2026-08-27 晚首次在本项目真正编译通过**（修了 2 个重复 Target.cs、UHT 默认参数、4 处存量编译错误：`MinerCopper` 变量名、`UProgressionSubsystem` 缺 include、`FColor::Gold`、C4456 遮蔽；外加 TArray 自我别名崩溃 1 处）。早期"两次编译通过/实测 PASS"的记录对本源码树不成立（DLL 一直停在 07-28）。
- **Git**：所有改动**未提交**（用户明确要求不动 git）。含 4 个未跟踪新文件：
  `UProgressionSubsystem.h/.cpp`、`UMilestoneDataAsset.h/.cpp`（在 Source/BuildSim 下），以及删除 2 个嵌套重复 Target.cs。**建议尽快提交一次**，
  提交时注意把这些新文件 `git add` 进去。
- **测试覆盖**（2026-08-27 晚 PIE 实测）：
  - ✅ sim.test3 双材料产线 + sim.validate 32/32 全 PASS（网格/旋转/端口/路径端点/弧长）
  - ✅ 拖拽连线（5 waypoint 拐角带）、sim.goals、里程碑完成/胜利通知
  - ⏳ 待验：存读档后拐角路径保持、拆除级联、悬停信息、阶段 5a/5b 其余项

## 已完成阶段摘要

| 阶段 | 内容 | 验收 |
|---|---|---|
| 1 | 网格化放置（128uu 吸附、FootprintCells 逐格 AABB 占用、旋转 90° 量化、R 键预览） | ✅ 实测 |
| 2 | 端口化传送带（输入/输出端口 API、FBeltState.Path 折线、EvalBeltPosition 单一映射） | ✅ 实测 |
| 3 | 渲染层重写（带体 ISM、物品渲染=模拟间距 24uu、DataVersion/LinksVersion 缓存失效） | ✅ 实测 |
| 4 | sim.validate 自检命令 + README 同步 | ✅ 实测 |
| 5a | 拆除工具（sim.build demolish，级联清带）+ 悬停信息（类型/buffer/配方进度） | ⏳ 已编译 |
| 5b | 铜矿→铜锭→齿轮内容链、sim.recipe、sim.test3 双材料产线；修"原料被推到下游"存量 bug | ⏳ 已编译 |
| 6a | UProgressionSubsystem + UMilestoneDataAsset + 三里程碑 + 存读档 + sim.goals/sim.unlockall | ⏳ 已编译 |
| 6b | 放置/配方锁定门禁（交互层执法）、里程碑/胜利屏幕通知、注册顺序坑修复 | ⏳ 已编译 |
| 7 | 传送带拖拽铺路径（按住拖出带拐角折线：Connect+Waypoints、FBeltSaveData.Path 存读档、交互层拖点记录；规格见 Docs/SPEC-DragBeltPaths.md） | ✅ 实测（拖拽连线 5 waypoint、validate 全 PASS；存读档路径保持待验） |
| 8 | 框选批量拆除（Demolish 模式空地拖红框、中心点判定、先收集后 Remove 级联清带；规格见 Docs/SPEC-MarqueeDemolish.md）+ 禁鼠标拖拽转镜头（SetIgnoreLookInput，DefaultPawn 继承引擎 Turn/LookUp 轴映射所致） | ✅ 实测（一次框拆 4 个、级联清带、validate PASS；镜头修复待验） |
| 9 | 内容扩充：5 物品/5 配方/3 新里程碑（铁板→螺丝、铜线→电路板→控制器，胜利移到 Automation）；测试 rig Sink 加 bCountsTowardMilestones=false 隔离进度（进存档）；sim.test4 全链场景（规格见 Docs/SPEC-ContentChain.md） | ⏳ 已编译，待实测 |

## 关键架构决策（为什么这么做）

1. **距离→世界坐标映射归模拟层所有**：`ULogisticsSubsystem::EvalBeltPosition` 是唯一实现，渲染器禁止自算。这是"传送带对不齐"的根治手段，以后加任何渲染都走它。
2. **视觉尺寸 = 模拟尺寸**：物品 cube 缩放 = `BeltItemSize(24)/100`，屏幕缝隙即模拟间距，碰撞可视化。
3. **锁定执法在交互层，模拟层宽容**：`Place`/`SetRecipe` 不查锁（dev 命令/测试桩可绕过），`UPlacementComponent`/`sim.recipe` 查锁。测试场景（sim.test3 程序化放铜矿机）因此不受进度锁影响。
4. **缓存失效用版本号**：`UBuildingSubsystem::DataVersion`（Place/Remove/Load/Clear 时++）、`ULogisticsSubsystem::LinksVersion`。不要用"数量比较"——读档同数量会漏刷新。
5. **里程碑进度 = Sink buffer 现值**：Sink 只进不出，进度查询零额外状态；完成集存存档，解锁集读档重算（RegisterMilestone 会对已完成里程碑即时 ApplyUnlocks，顺序无关）。
6. **胜利信号独立委托**：`OnVictory` 与 `OnMilestoneCompleted` 分开（曾用双广播，已废）。

## 协作流程（本会话确立的模式）

- **规划/验收**：主 agent（Kimi，herdr 窗格 wA:p1）读代码定根因、写规格、逐行审查 diff、做小修补。
- **执行**：opencode（herdr agent 名 `builder`，窗格 wA:p2，常驻待命）。
- **规矩**：builder 不编译（UE 工具链在 Windows）、不做 git 操作、代码注释英文/文档中文、每阶段输出改动清单+调用点自查表；主 agent 验收后才进入下一阶段。
- **恢复 builder**：herdr 会话若重启，需重新 `herdr pane split` + `herdr agent start builder --kind opencode --pane <id>`。

## 已知坑（别再踩）

- **D:/glm/simgame02 是独立 RTS 项目**（SimGame02/SimGame02Core/SimMapEditor 模块，herdr w8 工作区在开发它），**不是 BuildSim 的副本**，勿动。验证 BuildSim 时确认打开 `D:/glm/two/BuildSim.uproject`；判断 PIE 跑的是哪个项目/哪份代码，看 `Saved/Logs/BuildSim.log` 的时间戳和指纹（建筑坐标是否 128 倍数、sim.validate 是否存在）。
- **DLL 与源码脱节坑**（2026-08-27 实踩）：阶段 1–6 期间 `two/Binaries/Win64/UnrealEditor-BuildSim.dll` 停在 07-28 从未重编，PIE 跑的是骨架期旧代码，表现为 off-grid 放置 + sim.validate/test3 不存在。改了 C++ 必须重编 BuildSimEditor 再 PIE；WSL 侧可用 `cmd.exe /c Build.bat BuildSimEditor Win64 Development -Project="D:\glm\two\BuildSim.uproject" -WaitMutex -NoHotReload`（编辑器须先关闭）。
- `Interaction/USimBindingComponent.*` 是一对**已删除的废弃文件**（引用不存在的 FBuildingId）；活版本在 `Sim/USimBindingComponent.h`。勿恢复。
- `Binaries/`、`Intermediate/` 被提交在 git 里（无 .gitignore 的历史遗留），每次开编辑器工作区都会脏，属正常噪音。
- 重构前（阶段 1 之前）的旧存档不兼容：建筑不在网格上，`sim.validate` 会报 off-grid，丢弃即可。
- 里程碑注册时机：`USimContentRegistry::EnsureSyntheticDefaults` 每 PIE 会话都会跑（靠 subsystem 判空），但读档若发生在注册之前，解锁靠 RegisterMilestone 的即时 ApplyUnlocks 兜底——已实现，勿删。

## 下一步候选（按建议优先级）

1. **真内容管线**：合成 def → `/Game/` 下真实 `UBuildingDataAsset`/`UMilestoneDataAsset` + 配 mesh。需在编辑器内用 Python 或手动建资产。
2. **物品级物流（Mass）**：万级物品性能升级。隐形架构工作，建议内容玩透后再动。
3. **拆除撤销**（Command 模式）。
4. 自定义 GameMode/Pawn + 俯视相机臂（边缘滚屏/缩放），替换 DefaultPawn 飞行相机。

## 恢复工作检查单

1. 读本文件 → 确认 git 状态（是否已提交、有无新改动）
2. 若改了 C++：Windows 侧 VS 编译 Development Editor
3. PIE → `sim.test3` → `sim.validate` 全 PASS → `sim.goals` 看里程碑
4. 交互验证：`sim.play` → 放置/旋转/连线/拆除/悬停 五项各试一下；再拖一条 ≥1 拐角的带 → 存档读档 → 路径保持；`sim.build demolish` 空地拖框批量拆
