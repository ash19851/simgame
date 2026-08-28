# 阶段 22 规格:正式地图 v1(B 层)

> 实施者:builder(opencode)。规划/验收:主 agent。
> 规矩:不编译、不做 git、代码注释英文、完成后输出改动清单+调用点自查表。

## 背景

- 项目至今没有 `.umap`:PIE 跑 Untitled、`-game` 跑引擎 OpenWorld 模板;光照靠截图 rig 临时注入,矿脉是代码写死的 blob。
- 本阶段给游戏一个正式的家:`Content/Maps/SimMain.umap`,含地形、光照、出生点、矿脉落图,并让默认地图指向它。**全部 headless 可复现**(python 建图,不手开编辑器)。

## 设计

### 1. 矿脉落图(`AMapBootstrap` + `UOreFieldSubsystem` 改造)

- 新 C++ 类 `Interaction/AMapBootstrap.h/.cpp`(AActor):
  - `USTRUCT() FOreClusterDesc { EOreType Type; FIntPoint CenterCell; int32 Radius; }`(蓝图可读);
  - `UPROPERTY(EditAnywhere, Category="Ore") TArray<FOreClusterDesc> OreClusters;`
- `UOreFieldSubsystem::EnsureGenerated` 改造:先 `TActorIterator<AMapBootstrap>` 找地图里的 bootstrap;**找到则用它的 OreClusters 生成,找不到回退现有代码默认布局**(rig/无图场景不受影响)。生成日志注明来源(map/code)。
- python 建图脚本里,把 bootstrap 的 OreClusters 设为**与当前代码默认完全一致的表**(行为零回归;以后改布局只改地图资产)。

### 2. 建图脚本(`Content/Python/make_sim_map.py` + `Intermediate/make_sim_map.bat`)

- 用 `unreal.LevelEditorSubsystem` / `EditorLevelLibrary` 创建 `/Game/Maps/SimMain`(API 名以 5.8 为准,先查;幂等:存在则删重建):
  1. **地面**:`AStaticMeshActor`,Plane 网格,scale (100,100,1)(10000uu 见方),材质用引擎 WorldGridMaterial(沿用现有棋盘观感);
  2. **光照**:`ADirectionalLight`(pitch -50°、yaw -35°,默认强度)+ `ASkyLight`(默认);
  3. **PlayerStart**:地面中心附近(如 (0,0,112));
  4. **AMapBootstrap**:OreClusters=当前默认表(铁 (0,0)r1/(8,-6)r4/…,照 UOreFieldSubsystem.cpp 现表抄);
  5. 保存关卡(save_current_level / save_all_dirty_levels,以实际 API 为准)。
- bat 仿 `make_pixel_assets.bat`(UnrealEditor-Cmd + pythonscript,编辑器须关闭)。

### 3. 默认地图指向(`Config/DefaultEngine.ini`)

- `GameMapsSettings` 加 `GameDefaultMap=/Game/Maps/SimMain.SimMain` 与 `EditorStartupMap=/Game/Maps/SimMain.SimMain`。

### 4. 截图 rig 光照去重(`FSimConsole::CaptureSmokeShot`)

- 临时 sun/sky 的 spawn 加条件:**世界已有 DirectionalLight 则不重复 spawn**(否则新地图上双太阳双影);SkyLight 同理。SmokeShot 的光照因此来自地图本身(更接近 PIE 观感)。

## 明确不做

- 地形起伏/地块装饰/边界墙、矿簇编辑器可视化、多关卡/关卡切换、存档管理 UI(另行)。
- OreField 数据驱动化到数据资产(bootstrap 成员数组已是 v1 的"落图"形态)。

## 验收(主 agent 执行)

1. `make_sim_map.bat` 生成 `Content/Maps/SimMain.umap`;重跑幂等。
2. 编译通过;`smoke_headless.bat` PASS 10/10,日志显示跑在 SimMain(而非 OpenWorld 模板),ore field 生成日志标 map 来源。
3. `smoke_shot.bat` 截图:地面/光照正常(无双影)、矿斑位置与现布局一致、建筑/带/图标无回归。
4. PIE 人工:打开项目默认进 SimMain;光照自然;矿机只能坐矿;与之前行为一致。
