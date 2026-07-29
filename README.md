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
        SimTypes.h              核心结构体 (FSimId / FBuildingInstance / FItemStack / FLink)
        USimRootSubsystem.h     固定步长调度器（心脏）
        UBuildingSubsystem.h    建筑实例存储 + 空间索引 + 存档
        UEconomySubsystem.h     生产结算（矿机/工厂）
        ULogisticsSubsystem.h   传送带物流（节点+边）
        USimSaveGame.h          存档容器
        USimBindingComponent.h  Actor ↔ 模拟 桥梁
        FSimConsole.h           控制台命令注册
        Data/
          UItemDataAsset.h
          URecipeDataAsset.h
          UBuildingDataAsset.h
      Actor/
        ABuildingActor.h        纯表现 Actor
        ASimTestRig.h           测试桩
    Private/                    （对应 .cpp）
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
1. 注册一套**内存合成的 DataAsset**（矿机/传送带/熔炉 + 配方），所以**空项目也能跑**；
2. 放置一条 `Miner → Belt → Factory` 生产线；
3. 启动模拟（1× 速度，未暂停）。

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

## 架构原则（代码里为什么这么写）

| 原则 | 体现 |
|---|---|
| 模拟不依赖 Actor | `FBuildingInstance` 是裸结构体，存在 `UBuildingSubsystem` 的 `TArray` 里 |
| 固定步长 | `USimRootSubsystem::Tick` 用累加器 + while 循环消费 `SimDt`，倍速乘的是**累积量**不是 `Dt` |
| 反螺旋 | `MaxStepsPerFrame` 钳制；超限丢弃 backlog 而非追帧 |
| 数据驱动 | 加新建筑 = 建一个 `UBuildingDataAsset`，不重编译 C++ |
| 表现只读 | `ABuildingActor::Tick` 每帧从模拟拉位置，绝不回写 |
| 存档简单 | `GatherSaveData` = 遍历 + 结构体拷贝；没有 UObject 引用要序列化 |

## 已知边界 / 下一步

这个骨架是**第 0 阶段**，故意保持最小。接下来按优先级：

1. **物品级物流（Mass）**：当前物流是"饱和带"抽象（每 tick 最多传 N 个），还没把传送带上的每个物品做成 Mass 实体。这是 1万+ 物品不掉帧的关键，但要先把骨架循环验通。
2. **真内容管线**：把测试桩的合成 def 换成 `/Game/` 下真正的 `UBuildingDataAsset`，配 mesh。
3. **空间索引升级**：当前是均匀网格哈希，密度上来后换四叉树。
4. **拆除/撤销**：加 Command 模式，让玩家操作可回滚。
5. **进度系统**：里程碑目标 + 科技解锁（对应"关卡式有结局"）。

## 控制台命令一览

| 命令 | 作用 |
|---|---|
| `sim.test` | 搭建演示生产线 |
| `sim.speed <f>` | 设置速度 (0–20) |
| `sim.pause` / `sim.unpause` | 暂停 / 恢复 |
| `sim.step <n>` | 暂停下推进 n 个固定 tick |
| `sim.stats` | 打印建筑/缓冲/链接 |
| `sim.save <slot>` | 存档 |
| `sim.load <slot>` | 读档 |
