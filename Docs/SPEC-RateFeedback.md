# 阶段 18 规格:生产速率与瓶颈反馈(A4)

> 实施者:builder(opencode)。规划/验收:主 agent。
> 规矩:不编译、不做 git、代码注释英文、完成后输出改动清单+调用点自查表。

## 背景

玩家现在看不到"哪里卡了":工厂有没有在转、缺不缺料、吞吐多少,全得靠 sim.stats 快照猜。本阶段给每建筑加**速率估计 + 状态判定**,接到悬停信息与 sim.stats,并加一条 smoke 断言。

## 设计

### 1. 速率估计(`UEconomySubsystem`,模拟层)

- 新增每建筑 EMA 速率表:生产 tick 里物品实际流动时按 tick 增量喂入(`instant = Δcount / Dt`,EMA 平滑,`alpha ≈ 1 - exp(-Dt / 5s)` 或等效定步长,先读 economy tick 的 Dt 来源再定写法,注释说明)。
- 产出速率:矿工产出、工厂产出、送入 Sink 的物品;消耗速率:工厂配方消耗。带子不算(v1)。
- 暴露只读 API:`bool GetBuildingRates(int32 Id, float& OutPerMin, float& InPerMin) const`(单位:个/分钟;无记录返回 false)。
- 存档:**不进**(易失统计,读档后重估,注释说明)。

### 2. 状态判定(用于悬停第 3 行与 stats)

- `工作中`:bCrafting 且本 tick 输入未被饿着(近窗有产出或正在消耗);
- `缺料`:有配方但近窗无产出且输入库存不足当次配方;
- `满料`:输出 buffer 达上限导致无法 discharge(若 discharge 逻辑有现成失败信号就用,没有就以 buffer 满判);
- `待机`:无配方(工厂)或不满足以上(矿机持续产出不算待机)。
- 实现时先读 `UEconomySubsystem::TickFactory/TickMiner/DischargeToBelts` 现状,状态判定**就地**在 economy 里算好(`EBuildingWorkState` 枚举 + `GetBuildingWorkState(Id)`),别在 UI 层重算。

### 3. 展示

- **悬停第 3 行**(UPlacementComponent::DrawHoverInfo,替换现有"配方 (62%)"行):
  工厂:`炼铜 62% · 出 4.2/分 入 2.1/分 · 工作中`;
  矿机:`铁矿机 #3 · 出 3.0/分`(走第 2 行格式扩展,不新增行);
  Sink/其它:原格式 + `入 X.X/分`(可取得时)。中文,数字保留 1 位小数。
- **sim.stats**:每建筑行尾追加 `out=4.2/min in=2.1/min state=工作中` 三字段。

### 4. smoke 增补(9→10 步)

production 步后新增 `rates` 步:`GetBuildingRates` 查任一矿机 `OutPerMin > 0` 且任一工厂 `OutPerMin > 0 && InPerMin > 0` 才 PASS(detail 打印数值)。

## 明确不做

- 常驻状态描边/变色、带子吞吐统计、速率进存档、历史曲线图。
- 不改 SetRecipe/配方锁/货币/矿脉任何现有行为。

## 验收(主 agent 执行)

1. 编译通过;`smoke_headless.bat` PASS 10/10。
2. PIE 人工:悬停工厂/矿机/Sink 出现速率与中文状态;缺料工厂显示"缺料";sim.stats 行尾有速率列。
