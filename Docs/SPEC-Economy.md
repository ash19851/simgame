# 阶段 16 规格:资源经济(货币)+ 矿脉系统

> 实施者:builder(opencode)。规划/验收:主 agent。
> 规矩:不编译、不做 git、代码注释英文、完成后输出改动清单+调用点自查表。
> 命名:生产子系统已占用 `UEconomySubsystem`(矿工产出/工厂合成),本阶段货币系统叫 **`UCurrencySubsystem`**,别混名。

## 背景与目标

从沙盒到游戏的第一刀:形成"圈矿 → 产矿 → 变现 → 扩张"闭环。

- **A1 货币**:物品进 Sink 变现;建筑/连线花货币;拆除 v1 不返还。
- **A2 矿脉**:地图上有铁/铜矿脉(网格细胞集),矿机只能放在对应矿脉上(交互层执法)。
- 两个系统都落在模拟层,可进 sim.smoke 自动验证;矿脉进截图视觉验收。

## 既有约束(勿违)

- **执法在交互层,模拟层宽容**:`UBuildingSubsystem::Place` / `ULogisticsSubsystem::Connect` 不加门禁(测试 rig 与 dev 命令才能绕过);`UPlacementComponent` 执法。
- Sink buffer **不能被消费**(里程碑进度=Sink buffer 现值,见架构决策 5)。货币只能"伴随累计",不吃 buffer。
- 颜色/图标一律走 MIC 资产路径(`Content/Python/make_pixel_material.py` 是唯一来源),不做运行时 MID 参数。

## A1:`UCurrencySubsystem`(新文件,Sim/)

- GameInstanceSubsystem,`Initialize` 时缓存 `UBuildingSubsystem*`。
- 状态:`int32 Balance`(初始 200 = `StartingMoney`)。
- **变现(伴随累计,零侵入)**:提供 `TickFromSim(float Dt)`,由 `USimRootSubsystem` 的 tick 路径调用(照 `Economy->Tick`/`Logistics->Tick` 的现有接线方式;先读 USimRootSubsystem 确认)。实现:每次调用时遍历 `B->GetAll()`,对 `Type==Building_Sink` 的建筑把 Buffer 按 tag 求和,与上次快照比较,**仅对正增量**结算 `Balance += Σ Δcount × ItemValue(tag)`,然后更新快照。读档/拆除导致的负变化天然被 Δ>0 过滤;读档后快照重置为当前值。
- **物价表(代码表,v1 不进数据资产)**:`ItemValue`:Ore 1、Ingot 3、Plate 4、Screw 2、Wire 2、Gear 6、Circuit 10、Controller 20(按 tag 查,未知 tag=1)。`BuildingCost`:Miner 40、MinerCopper 40、Factory 80、Splitter 30、Sink 0;**传送带按格计费** `BeltCellCost=2`(格数 = Connect 折线总长度 / GridCellSize 向上取整,用 `ULogisticsSubsystem::Connect` 时传入的 waypoints 计算折线长)。
- API:`int32 GetBalance() const`、`bool CanAfford(int32 Cost) const`、`bool TrySpend(int32 Cost)`(成功扣减返回 true)、`void AddMoney(int32)`。
- **HUD(v1 零 UMG)**:余额变化时 `GEngine->AddOnScreenDebugMessage` 固定 key(如 `Key=0xC0FFEE`)常驻刷新,格式 `资金: 1,234`。
- **存读档**:`USimSaveGame` 加 `int32 CurrencyBalance = 0`;FSimConsole 的 Cmd_Save 写入、LoadSlotCore 恢复。**旧档兼容:读档时若 `CurrencyBalance<=0` 则置为 `StartingMoney`(200),并在日志注明**。
- **控制台**:`sim.money`(打印余额)、`sim.setmoney <n>`(作弊,直接设值)。

## A2:`UOreFieldSubsystem`(新文件,Sim/)

- GameInstanceSubsystem。数据:两个 `TSet<FIntPoint>`(格子坐标,单位=格,即 `Position/128` 的整数格),铁/铜各一。
- **懒生成**:`GetOreAt(FIntPoint Cell)` 首次被调用时 `EnsureGenerated()`(幂等),之后返回类型枚举 `EOreType{None, Iron, Copper}`;另 `bool HasOreAt(FIntPoint, EOreType)`。
- **布局(代码写死,确定性,无随机)**:读 `ASimTestRig.cpp` 的 test3/test4 矿机坐标后,在生成表里**包含这些点附近的小矿团**(半径 2–3 格),保证 rig 场景周边就有矿;另加 4–6 簇玩家向矿脉(铁 2–3 簇、铜 2–3 簇,半径 3–5 格,分布在出生点(0,0)周边 ±1500uu 内)。枯竭机制**不做**(v1 无限矿,注释留 TODO)。
- **渲染(新文件 Actor/AOreRenderer.h/.cpp)**:`Cmd_Play` 与 `EnsureTestRigAndRenderer` 里与建筑/带体渲染器同样方式 spawn。每矿型一个 ISM(Plane 网格,Z=1,整格 128uu×0.94 内缩),材质:矿点也用**程序纹理**——`Tools/gen_pixel_textures.py` 已有 `icon_ore`,在 make_pixel_material.py 的 ICON_TINTS_SRGB 表**追加两行** `MI_Icon_OrePatch_Iron`(icon_ore,铁色 0.55,0.75,0.95)与 `MI_Icon_OrePatch_Copper`(icon_ore,铜色 1.0,0.5,0.15),渲染器按矿型加载;图标 quad 取整格 0.8 居中 + 底色 quad(同型淡色 M_FlatTint 系 MIC,若无则用 MI_Icon 一材两用亦可,从简)。缺资产回退网格默认材质+一次性 Warning(沿用现有模式)。
- **执法(UPlacementComponent)**:`HandlePlaceBuilding` 在现有解锁检查之后加矿脉检查:选中 `Building.Miner` 时要求落点格 `HasOreAt(cell, Iron)`,`Building.MinerCopper` 要求 Copper;不满足则屏幕 toast(`需要铁矿脉`/`需要铜矿脉`,沿用里程碑 toast 的 AddOnScreenDebugMessage 风格)并取消本次放置。
- **货币执法(同处)**:
  - `HandlePlaceBuilding`:成本 = `BuildingCost[类型]`,`TrySpend` 失败 → toast `资金不足(需要 X)`,取消放置。
  - `HandleBeltPickTarget`(连线松手):成本 = 折线长度/128 上取整 × 2;不足 → toast,不 Connect。注意先读现有 Connect 调用点,费用计算用同一份折线(含端口),别重复实现路径长度——若 `ULogisticsSubsystem` 有现成弧长计算就复用,没有就按 waypoints+两端端口求和。
  - 拆除:v1 **不返还**(注释里写明这是有意的不对称;undo 恢复建筑也不扣钱)。

## sim.smoke 增补(FSimConsole::RunSmokeSequence)

在 production 步之后加两步记录(沿用 `R.Record` 模式):
1. **ore field**:`GetOreAt` 查一个生成表里的铁矿格→Iron、铜矿格→Copper、空格→None,三者全对才 PASS(detail 打印三格结果)。
2. **currency**:production 步结束时 `GetBalance() > StartingMoney` 即 PASS(rig 绕过花费,余额只增不减;detail 打印余额)。再把 `[SMOKE]` 总计数随之更新。

## 截图验收

`smoke_shot.bat` 的 SmokeShot.png 里应看到:矿脉贴图(铁蓝/铜橙矿点图标)分布在地面;若 rig 矿机恰好坐在矿团上更好(生成表照此设计)。

## 明确不做

- 矿脉枯竭/储量、拆除返还、蓝图、多存档槽 UI、UMG HUD、音效。
- 物价/成本进数据资产(v2 再数据化)。
- 地下带、机械臂、电力。

## 验收(主 agent 执行)

1. 编译通过;`make_pixel_assets.bat` 重生(新增 2 个矿点 MIC)。
2. `smoke_headless.bat` PASS(含新增 ore field / currency 两步,总数 9/9)。
3. `smoke_shot.bat` 截图可见矿脉分布 + 箭头/图标不回归。
4. PIE 人工:不在矿脉上放矿机被拒(toast),矿脉上可放;连线扣钱;Sink 进账后余额增长;`sim.money` 可见。
