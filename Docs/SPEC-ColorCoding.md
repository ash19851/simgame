# 阶段 10 规格：颜色区分（建筑按类型 / 物品按材料）

> 实施者：builder（opencode）。规划/验收：主 agent。
> 规矩：不编译、不做 git、代码注释英文、完成后输出改动清单。

## 背景

- 建筑现在只靠形状区分（`ABuildingRenderer::MeshFor`），铁矿机和铜矿机都是圆柱，分不清；传送带上的物品全部是灰色立方体，测试时无法判断产线里流的是什么。
- 已验证：引擎 `BasicShapeMaterial` 带 `Color` 向量参数，可用 `UMaterialInstanceDynamic::SetVectorParameterValue(TEXT("Color"), ...)` 染色，无需自制材质资产。

## 设计

### 建筑染色（`ABuildingRenderer`）

- 新增 `static FLinearColor ColorFor(FGameplayTag Type)`：
  - Miner 铁 → 钢蓝 `(0.40, 0.60, 0.90)`
  - MinerCopper 铜 → 橙 `(1.00, 0.55, 0.20)`
  - Belt → 深灰 `(0.25, 0.25, 0.28)`
  - Factory → 黄 `(0.90, 0.80, 0.20)`
  - Splitter → 紫 `(0.70, 0.30, 0.90)`
  - Sink → 绿 `(0.20, 0.80, 0.30)`
  - 兜底 → 白
- 在 `GetIsmFor` 里 `SetStaticMesh` 之后：用 mesh 的 0 号材质创建 `UMaterialInstanceDynamic`（Outer=this），`SetVectorParameterValue(TEXT("Color"), ColorFor(Type))`，`ISM->SetMaterial(0, MID)`。注释说明：BasicShapeMaterial exposes a "Color" vector parameter (verified in engine content)；若参数缺失调用无害。

### 物品染色（`ABeltRenderer`）

- 同样模式新增 `ColorForItem(FGameplayTag ItemTag)`：
  - Ore.Iron `(0.55, 0.75, 0.95)` / Ore.Copper `(1.00, 0.50, 0.15)`
  - Ingot.Iron `(0.85, 0.87, 0.90)` / Ingot.Copper `(1.00, 0.65, 0.30)`
  - Part.Gear `(0.75, 0.75, 0.35)` / Part.Plate `(0.95, 0.95, 0.95)` / Part.Screw `(0.35, 0.40, 0.45)`
  - Part.Wire `(1.00, 0.75, 0.20)` / Part.Circuit `(0.10, 0.70, 0.25)` / Part.Controller `(0.20, 0.85, 0.90)`
  - 兜底 → 白
- `GetISMFor` 里同样挂 MID。带体 ISM（`EnsureBeltBodyISM`）也染深灰 `(0.20, 0.20, 0.22)`，让传送带边与建筑区分开。

## 明确不做

- 不做 UI 图例、不做玩家自定义配色、不动 debug 线条颜色（预览/高亮保持现状）。

## 改动文件

1. `ABuildingRenderer.h/.cpp`
2. `ABeltRenderer.h/.cpp`（ColorForItem 声明可放 cpp 文件内静态函数，不必进头文件——按最小改动原则自行判断，但注释要写清楚）

## 验收

sim.test4 全链一眼可分：蓝/橙矿机、黄工厂、紫 Splitter、绿 Sink；带上物品按材料分色流动。
