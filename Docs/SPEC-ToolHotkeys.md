# 阶段 13 规格：工具热键（1–8）

> 实施者：builder（opencode）。规划/验收：主 agent。
> 规矩：不编译、不做 git、代码注释英文、完成后输出改动清单。

## 背景

- 选工具只能 `sim.build <type>` 敲控制台，测试节奏被打断。
- `UPlacementComponent` 已有全套 `Select*` 入口（SelectBuilding(tag)/SelectBeltTool/SelectDemolishTool/SelectNone），热键只是调用它们。
- 放置锁仍在 `HandlePlaceBuilding` 执法——热键选中锁定工具没关系，放下时才提示 Locked（与 sim.build 行为一致）。

## 设计（`UPlacementComponent` 唯一改动文件）

- TickComponent 顶部（**switch(Mode) 之前**，任意模式生效）：
  - `EKeys::One` → SelectBuilding(Building_Miner)
  - `EKeys::Two` → SelectBuilding(Building_MinerCopper)
  - `EKeys::Three` → SelectBuilding(Building_Belt)
  - `EKeys::Four` → SelectBuilding(Building_Factory)
  - `EKeys::Five` → SelectBuilding(Building_Splitter)
  - `EKeys::Six` → SelectBuilding(Building_Sink)
  - `EKeys::Seven` → SelectBeltTool()
  - `EKeys::Eight` → SelectDemolishTool()
  - 全部 `PC->WasInputKeyJustPressed(...)` 判定。
- 选中后打一条 Log 日志（`Tool selected: <tag>` 风格），方便从日志确认键位生效。
- 不加 0/Esc（Esc 取消已有各模式分支处理）。

## 明确不做

- 不做可配置键位、不做 UI 高亮联动（OnToolChanged 广播已存在，自动生效）。

## 验收

PIE 按 1–8 日志出现对应 tool 切换；各模式行为与 sim.build 选择完全一致。
