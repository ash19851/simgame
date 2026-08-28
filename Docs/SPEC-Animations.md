# 阶段 20 规格:动画/特效第一波(C8)

> 实施者:builder(opencode)。规划/验收:主 agent。
> 规矩:不编译、不做 git、代码注释英文、完成后输出改动清单+调用点自查表。

## 背景

建筑全静态,工厂没有"活"感。本阶段做两个零粒子系统的低成本动效:**图标工作脉动**与**带速对齐**。拆除碎屑/冒烟/庆祝特效明确后置(需要真正的特效系统时再统一做)。

## 设计

### 1. 图标工作脉动(`ABuildingRenderer`)

- 矿机图标:持续上下浮动(`Z = BaseZ + sin(t·2π·f)·A`,建议 f=1.2Hz、A=6uu)。
- 工厂图标:仅 `bCrafting==true` 时浮动(同参数);非合成状态静止。
- 分流器/回收站:不动。
- 实现:Tick 里对"需动画的类型"按当前 DataVersion 缓存的位置**每帧重算变换**再 AddInstances(参照 ABeltRenderer 物品每帧重建的既有模式;Z 在基准值上叠加脉动,别改 DataVersion 缓存逻辑)。注意保持:DataVersion 变化时全量重建(含 Z 基准),平时只动 Z。工厂合成态读取走 `B->Find(id)->bCrafting`(图标 transform 生成处本来就在遍历建筑实例)。
- 建筑本体**不动**(只动顶面图标贴片,避免与悬停高亮/网格对齐语义纠缠)。

### 2. 带速对齐(`M_BeltArrows` + `ULogisticsSubsystem`)

- 现在 Panner speed_y=-0.5 是拍脑袋值。先读 `ULogisticsSubsystem`/`SimTypes.h` 找到带速常量(物品每秒前进 uu 数,物品 tick 推进处),把 Panner 的 |speed| 设为 `BeltSpeedUU / 32`(每 32uu 一格),符号不变(负号语义已验证)。对齐后箭头爬行速度=物品实际流速,肉眼可查带子堵不堵。
- 改法:make_pixel_material.py 里 speed_y 改为按该常量计算(常量值以 C++ 为准,在脚本注释里写明来源);若 C++ 里带速不是命名常量而是散落的字面量,先在 C++ 侧提一个 `static constexpr float BeltSpeedUU` 再用。

## 明确不做

- 拆除碎屑/冒烟粒子/里程碑庆祝动画/矿机机械臂动画(统一后置到真特效阶段)。
- Niagara/粒子系统引入;建筑本体动画。

## 验收(主 agent 执行)

1. 编译通过;`smoke_headless.bat` 仍 PASS 10/10(动效不改逻辑)。
2. PIE 人工:矿机图标持续脉动;工厂只在合成时脉动(换配方/缺料时停);带箭头爬行与物品流速目测一致。
