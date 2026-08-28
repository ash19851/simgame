# 阶段 14 规格:自动化冒烟测试(sim.smoke)+ 无头验证管线

> 实施者:builder(opencode)。规划/验收:主 agent。
> 规矩:不编译、不做 git、代码注释英文、完成后输出改动清单+调用点自查表。

## 背景

- 阶段 5a/5b/6/9/10/11/12/13 全部"已编译,待实测";实测依赖人工 PIE,节奏慢且不可重复。
- 所有 `sim.*` 命令都是**同步执行**(Cmd_Step 循环 `StepOnce`,save/load 同步),因此可以把"建链→步进→校验→存读档→拆除→撤销"编成一条脚本化命令,在 `-game` 无头模式下跑完并输出 PASS/FAIL 指纹。
- 交互/视觉项(悬停信息、颜色、相机手感、热键)无法无头验证,仍归人工 PIE,不在本阶段范围。

## 改动面(仅 2 个文件 + 本文档)

### 1. `UPlacementComponent.h/.cpp`:新增程序化拆除入口

```cpp
/** Programmatic demolish: identical semantics to a demolish-mode click on this
 *  building (undo snapshot + cascade belt removal). Used by sim.smoke. */
bool DemolishBuilding(int32 BuildingId);
```

- 实现 = 现有 `HandleDemolish()` 去掉 `PickBuildingUnderCursor` 的部分:`CaptureDemolishUndo({Id})` → `Buildings->Remove(Id)`(Remove 内部级联清带,见 `ULogisticsSubsystem::OnBuildingRemoved`)。返回 Remove 的结果。
- `HandleDemolish()` 重构为:hit-test 拿到 Hovered 后调用 `DemolishBuilding(Hovered)`——交互路径与程序化路径共用一份代码,行为保证一致。

### 2. `FSimConsole.h/.cpp`:新增 `sim.smoke [steps] [quit]`

- 注册进 `FSimConsole::Register()`(沿用 AddCmd 模式)。help:`"Run the scripted smoke test: build chain, step, validate, save/load, demolish+undo. Args: [steps=6000] [quit]"`。
- **延迟执行**:调用时不假定 world 就绪(ExecCmds 在引擎 init 期触发,world 可能还没起)。用 `FTSTicker::GetCoreTicker().AddTicker` 每 tick 检查就绪条件:`GWorld && GetSim() && GWorld->GetFirstPlayerController()`。未就绪 return true 继续等;超过 ~1800 tick 仍未就绪 → 打 FAIL 指纹并按 quit 参数退出。就绪后一次性同步跑完整个序列(return false 停 tick)。
- **validate 重构**:把 `Cmd_Validate` 的校验主体提取为文件内静态函数 `static int32 RunValidationCore()`(各检查项日志照旧打,返回 fail 总数);`Cmd_Validate` 改为调用它再打汇总行。smoke 直接调 `RunValidationCore()` 拿 fail 数。

**冒烟序列**(每一步打 `[SMOKE] <name>: PASS/FAIL (<detail>)`,失败即记录、继续跑完):

1. **setup**:复用 `Cmd_Play({})`(合成 defs、渲染器、placement 组件)+ `EnsureTestRigAndRenderer(4)`(test4 全链)。
2. **corner belt**:取 `L->GetLinks()` 第一条 `(From,To)`;`Disconnect(From,To)`;以 `中点(两端口)+FVector2D(0,128)` 为唯一 waypoint 重新 `Connect(From,To,{wp})`。断言成功,记录该带 `Path.Num()`(应==3)与 `Length`。
3. **production**:同步 step(循环 `Sim->StepOnce()`,沿用 Cmd_Step 的 pause 保护模式,steps 默认 6000、clamp 1..10000、第一个数值参数覆盖)。断言:遍历 `B->GetAll()` 找 `Type==FSimGameplayTags::Building_Sink()` 的建筑,其 buffer 物品总数 > 0。
4. **validate**:`RunValidationCore()` 返回 0 fail。
5. **save/load**:`Cmd_Save({TEXT("99")})`;记录 `B->Count()`、`L->GetLinks().Num()`、拐角带弧长;`Cmd_Load({TEXT("99")})`;断言两计数一致、**恰好存在一条 Path.Num()==3 的带**且其弧长与记录值相等(容差 0.01);再 `RunValidationCore()` 零 fail。
6. **demolish cascade**:从 `B->GetAll()` 找第一个 `Type==FSimGameplayTags::Building_Splitter()` 的建筑(test4 有 3 个 splitter);记录拆前 building 数、link 数、触及带数(links 中 From==Id||To==Id);`Placement->DemolishBuilding(Id)` 返回 true;断言 building 数 -1、link 数 == 拆前 - 触及数。placement 组件获取路径与 `Cmd_Undo` 一致(`ABuildSimPlayerController::GetPlacement()`)。
7. **undo**:`Placement->UndoLastDemolish()`;断言 building 数与 link 数恢复到拆前;`RunValidationCore()` 零 fail。
8. **汇总指纹**:全部通过打 `=== SMOKE: PASS (n/n) ===`,否则 `=== SMOKE: FAIL (k/n failed) ===`(UE_LOG Warning)。
9. **退出**:参数含 `quit` 时——全 PASS `FPlatformMisc::RequestExit(false)`;有 FAIL `FPlatformMisc::RequestExitWithStatus(true, 7)`。

## 明确不做

- 不引入任何测试框架/断言库;纯 UE_LOG + 计数。
- 不测悬停信息、颜色 MID、相机、热键(人工 PIE)。
- 不写 CI 配置;无头运行命令由主 agent 手动执行。
- 不改 test rig(`bCountsTowardMilestones=false` 隔离保持原样);里程碑完成/胜利此前已实测,不在 smoke 断言范围。

## 验收(主 agent 执行)

1. Windows 侧重编 BuildSimEditor 通过。
2. 无头运行(编辑器须先关闭):
   `UnrealEditor.exe D:\glm\two\BuildSim.uproject -game -nullrhi -unattended -nosplash -ExecCmds="sim.smoke quit" -log`
3. `Saved/Logs/BuildSim.log` 出现 `=== SMOKE: PASS`,进程退出码 0。
4. PIE 里手动 `sim.smoke`(不带 quit)也应全 PASS(验证与交互会话兼容)。
