# BuildSim — UE 5.8 建设/模拟框架骨架

一个**模拟与表现严格解耦**的最小可运行骨架。验证我们讨论过的架构原则：

- **权威层** = 纯 C++ Subsystem + 结构体（不是 Actor），固定步长 tick
- **表现层** = Actor 只订阅模拟数据，绝不持有游戏规则
- **数据驱动** = `UPrimaryDataAsset` 定义物品/配方/建筑，策划改表不重编译
- **可存档/可重放** = 模拟层是纯数据，存档是一次结构体拷贝

## 目录结构

```
Source/
  BuildSim.Build.cs
  BuildSim.Target.cs / BuildSimEditor.Target.cs
  BuildSim/
    Public/
      BuildSim.h
      Sim/
        SimTypes.h              核心结构体 (FBuildingInstance / FBeltState / FItemStack / FLink)
        USimRootSubsystem.h     固定步长调度器（心脏）+ 网格常量 GridCellSize
        UBuildingSubsystem.h    建筑实例存储 + 网格放置/占用 + 端口 API + 存档
        UEconomySubsystem.h     生产结算（矿机/工厂）
        ULogisticsSubsystem.h   传送带物流（端口化 Path + 距离→世界坐标唯一实现）
        USimContentRegistry.h   合成 DataAsset 注册表（空项目也能跑）
        USimSaveGame.h          存档容器
        USimBindingComponent.h  Actor ↔ 模拟 桥梁
        SimGameplayTags.h       原生 GameplayTag 注册
        FSimConsole.h           控制台命令注册
        Data/
          UItemDataAsset.h
          URecipeDataAsset.h
          UBuildingDataAsset.h  含 FootprintCells / 端口覆盖
      Actor/
        ABuildingActor.h        纯表现 Actor
        ABuildingRenderer.h     建筑 ISM 渲染（DataVersion 失效）
        ABeltRenderer.h         传送带带体 + 物品 ISM 渲染
        ASimTestRig.h           测试桩
      Interaction/
        UPlacementComponent.h         放置交互（网格吸附预览 / R 旋转）
        ABuildSimPlayerController.h  玩家控制器
    Private/                    （对应 .cpp）
Docs/
  REFACTOR-GridBelts.md         网格化放置 + 端口化传送带重构规格
```

## 怎么跑（验证流程）

### 1. 生成项目文件
右键 `BuildSim.uproject` → *Generate Visual Studio project files*，然后用 VS 打开 `BuildSim.sln` 编译（Development Editor）。
> 需要已安装 UE 5.8 及其 C++ 工具链。

### 2. 打开编辑器，PIE（在空关卡里即可）
不需要放置任何 Actor。进入运行后，在控制台（`~` 键）输入：

```
sim.test
```

这会：
1. 注册一套**内存合成的 DataAsset**（铁矿机/铜矿机/传送带/熔炉/分流器/汇 + 配方：炼铁/炼铜/造齿轮），所以**空项目也能跑**；
2. 放置一条 `Miner → Belt → Factory` 生产线；
3. 启动模拟（1× 速度，未暂停）。

想要**多材料产线**（铁+铜 → 齿轮工厂）跑 `sim.test3`：铁矿机→熔炉A（炼铁）、铜矿机→熔炉B（炼铜）、两个熔炉→齿轮工厂（配方 `MakeGear`：铁锭+铜锭→齿轮）→汇。工厂配方可用 `sim.recipe <id>` 查看、`sim.recipe <id> <index>` 切换。

### 3. 观察模拟在转

```
sim.stats        打印每个建筑的 buffer / 进度 / 链接
sim.speed 5      5× 加速（倍速 = 多跑几个固定 tick，不是改 dt）
sim.speed 1      回到 1×
sim.pause        暂停
sim.step 50      暂停下手动推进 50 个固定 tick（便于精确调试）
sim.save 0       存档到 slot 0
sim.load 0       读档
```

预期看到（`sim.stats` 输出）：
- Miner 的 `[Item.Ore.Iron]` 数量在增长，直到被 belt 抽走；
- Belt buffer 在中转；
- Factory 消耗 Ore、产出 Ingot，`craft=1 prog=0.xx` 随时间推进。

### 4. 交互放置（可选）

```
sim.play                启用玩家交互（放置 + 工具栏 + 渲染器）
sim.build miner         选择矿机工具（belt/factory/splitter/sink 同理）
```

放置操作：鼠标移动时预览框**吸附到 128uu 网格**（绿=可放，红=占用）；**左键**放置；**R 键**旋转 90°（0/90/180/270）；**右键/Esc** 取消。`sim.build connect` 进入传送带连接模式（点源建筑、再点目标建筑）；`sim.build demolish` 进入拆除模式（左键拆建筑，相连传送带自动级联删除）。

## 架构原则（代码里为什么这么写）

| 原则 | 体现 |
|---|---|| 模拟不依赖 Actor | `FBuildingInstance` 是裸结构体，存在 `UBuildingSubsystem` 的 `TArray` 里 |
| 固定步长 | `USimRootSubsystem::Tick` 用累加器 + while 循环消费 `SimDt`，倍速乘的是**累积量**不是 `Dt` |
| 反螺旋 | `MaxStepsPerFrame` 钳制；超限丢弃 backlog 而非追帧 |
| 数据驱动 | 加新建筑 = 建一个 `UBuildingDataAsset`，不重编译 C++ |
| 表现只读 | `ABuildingActor::Tick` 每帧从模拟拉位置，绝不回写 |
| 存档简单 | `GatherSaveData` = 遍历 + 结构体拷贝；没有 UObject 引用要序列化 |
| 网格化放置 + 端口化传送带 | 放置统一吸附 `GridCellSize` 网格（逐格 AABB 占用）；**距离→世界坐标映射归模拟层所有**（`ULogisticsSubsystem::EvalBeltPosition` 是唯一实现，渲染器只调用不自算） |
| 进度锁定在交互层执法 | `Place`/`SetRecipe` 模拟接口保持宽容（dev 命令/测试桩可绕过）；门禁在 `UPlacementComponent`/`sim.recipe` 交互层检查 `IsBuildingUnlocked`/`IsRecipeUnlocked` |

## 进度系统（里程碑 + 科技解锁）

交付物品到 **Sink** 累计计数（每模拟秒检查一次），满足里程碑需求即完成并解锁内容。初始解锁：铁矿机/传送带/熔炉/汇 + 炼铁。解锁链：

| 里程碑 | 交付需求 | 解锁内容 |
|---|---|---|
| Iron Age「第一批铁锭」 | 铁锭 ×20 | 铜矿机 + 炼铜配方 |
| Copper Age「铜时代」 | 铜锭 ×15 | 分流器 + 造齿轮配方 |
| GearWorks「齿轮工业」 | 齿轮 ×10 | **最终里程碑 = 通关**（`OnVictory` 广播） |

查看进度：`sim.goals`；作弊全解锁：`sim.unlockall`。完成/胜利通过蓝图可绑定委托 `OnMilestoneCompleted` / `OnVictory` 通知表现层（当前由 `ABuildingRenderer` 弹屏幕消息）。里程碑进度随存档保存，读档按已完成集合重算解锁。

## 已知边界 / 下一步

这个骨架是**第 0 阶段**，故意保持最小。接下来按优先级：

1. **物品级物流（Mass）**：当前物流是逐带 `TArray` 结构体模拟（物品连续定位、逐带推进），还没把传送带上的每个物品做成 Mass 实体。这是 1万+ 物品不掉帧的关键，但要先把骨架循环验通。
2. **真内容管线**：把测试桩的合成 def 换成 `/Game/` 下真正的 `UBuildingDataAsset`，配 mesh。
3. **空间索引升级**：~~放置占用检查是圆形判定~~ → 已改为网格吸附 + 逐格 AABB 占用（阶段 1 完成）；空间哈希仍保留用于拾取，密度上来后可换四叉树。
4. **拆除/撤销**：拆除已有（`sim.build demolish`，无撤销）；撤销需加 Command 模式让玩家操作可回滚。
5. ~~**进度系统**~~ → 已完成（见上文"进度系统"章节）：里程碑目标 + 科技解锁 + 通关信号。

## 控制台命令一览

| 命令 | 作用 |
|---|---|
| `sim.test` | 搭建演示生产线 |
| `sim.test2` | 搭建持续流演示线（矿机→传送带×4→汇） |
| `sim.test3` | 搭建多材料线（铁+铜→熔炉×2→齿轮工厂→汇） |
| `sim.play` | 启用玩家交互（放置 + 工具栏 + 渲染器） |
| `sim.build <type>` | 选择工具：miner / minercopper / belt / factory / splitter / sink / connect / demolish / none |
| `sim.recipe <id> [n]` | 查看建筑配方列表 / 切换到索引 n（未解锁配方标 locked 且不可切换） |
| `sim.goals` | 列出里程碑与交付进度 |
| `sim.unlockall` | 作弊：解锁全部建筑与配方 |
| `sim.speed <f>` | 设置速度 (0–20) |
| `sim.pause` / `sim.unpause` | 暂停 / 恢复 |
| `sim.step <n>` | 暂停下推进 n 个固定 tick |
| `sim.stats` | 打印建筑/缓冲/链接 |
| `sim.save <slot>` | 存档 |
| `sim.load <slot>` | 读档 |
| `sim.validate` | 校验不变量（网格对齐/物品间距/路径端口），输出 PASS/FAIL 计数 |
