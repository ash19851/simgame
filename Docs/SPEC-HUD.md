# 阶段 19 规格:游戏内 HUD/工具栏(C9)

> 实施者:builder(opencode)。规划/验收:主 agent。
> 规矩:不编译、不做 git、代码注释英文、完成后输出改动清单+调用点自查表。

## 背景

- 热键 1–8 能选工具,但玩家看不到"当前选中什么、有哪些工具"——需要一个常驻可视工具栏。
- **不用 UMG**(项目至今零 UMG;SceneCapture 截图也不含 UI,验证链不兼容)。沿用固定 key 的常驻 `AddOnScreenDebugMessage` 模式(与阶段 16 的资金行同族)。

## 设计(全部在 `UPlacementComponent`)

### 1. 常驻工具栏行(fixed key = `0x70001`)

- 内容(一行,中文):
  `工具:1铁矿机 2铜矿机 3传送带 4冶炼厂 5分流器 6回收站 7连线 8拆除 | 当前:【传送带】`
- 刷新时机:
  - `BeginPlay`(初始为 None);
  - 每次工具选择变化后(`SelectBuilding/SelectBeltTool/SelectDemolishTool/SelectNone` 尾部统一调一个 `RefreshToolbar()`,别在四个里各写一遍);
  - 热键切换路径同样经 `Select*` 所以自动覆盖。
- 当前项显示:建筑工具用 `UBuildingSubsystem::FindDefinition(tag)->DisplayName`(中文已有);连线→`连线`,拆除→`拆除`,None→`无`。当前项用【】括出,非当前项不加括号。颜色白,时长用长驻(与资金行相同写法;先读阶段 16 资金行实现照抄模式)。
- 位置避让:资金行在屏上已有位置,工具栏 key 不同、行序自然错开,不强行定位(v1)。

### 2. 模式进入提示(toast)

- 选连线工具时 toast(2s,白):`连线:按住左键从源建筑拖到目标(可拐角)`;
- 选拆除工具时 toast(2s,白):`拆除:点建筑拆单个;空地拖框批量拆;Z 撤销`;
- 选建筑工具时不 toast(噪声大);SelectNone 不 toast。

## 明确不做

- UMG/Widget 一切;配方选择面板;图标版工具栏;拖动排序/自定义键位;资金行位置统一排版(v2 再说)。

## 验收(主 agent 执行)

1. 编译通过;`smoke_headless.bat` 仍 PASS 10/10(纯显示层,无逻辑路径)。
2. PIE 人工:`sim.play` 后屏上见工具栏行;按 1–8 当前项【】随之移动;选连线/拆除出现模式提示 toast;中文。
