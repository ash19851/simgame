# BuildSim 进度记录（截至 2026-08-28 深夜）

> 本文档是跨会话的恢复锚点：记录了已完成工作、关键架构决策、协作流程和待办。
> 恢复工作时先读本文件 + `Docs/REFACTOR-GridBelts.md` + `README.md`。

## 当前状态

- **代码**：阶段 1–15 全部完成并实测。视觉方向确立为**像素风**：正交相机（整数缩放档）+ M_Pixelate 后处理 + 类型染色（MIC 资产）。
- **验证管线双轨**：`smoke_headless.bat`(nullrhi 逻辑 PASS 7/7）+ `smoke_shot.bat`（真渲染截图，我读 PNG 验收视觉）;材质/截图资产全部可 headless 重生（`make_pixel_assets.bat`)。
- **Git**：阶段 1–9 已提交（`b3312e1`)。阶段 10–15 源码 + 规格 + `Content/Art/` 材质资产全部**未提交**。
- **测试覆盖**：
  - ✅ test4 全链产出（sink 147 物品/6000 tick)、validate 全 PASS
  - ✅ 存读档拐角带弧长逐位保持；拆除级联 + undo 恢复
  - ✅ 截图实测：像素化/正交/建筑按类型彩色/带体深色/物品彩色（`Saved/Screenshots/SmokeShot.png`)
  - ✅ PIE 人工实测（用户确认）：`sim.play` → `sim.test4` 全彩
  - ⏳ 待人工 PIE：悬停信息、相机手感（12)、热键（13)

## 已完成阶段摘要

| 阶段 | 内容 | 验收 |
|---|---|---|
| 1 | 网格化放置（128uu 吸附、FootprintCells 逐格 AABB 占用、旋转 90° 量化、R 键预览） | ✅ 实测 |
| 2 | 端口化传送带（输入/输出端口 API、FBeltState.Path 折线、EvalBeltPosition 单一映射） | ✅ 实测 |
| 3 | 渲染层重写（带体 ISM、物品渲染=模拟间距 24uu、DataVersion/LinksVersion 缓存失效） | ✅ 实测 |
| 4 | sim.validate 自检命令 + README 同步 | ✅ 实测 |
| 5a | 拆除工具（sim.build demolish，级联清带）+ 悬停信息 | ✅ 级联经 smoke 实测；悬停信息待人工 PIE |
| 5b | 铜矿→铜锭→齿轮内容链、sim.recipe、sim.test3 双材料产线 | ✅ smoke 实测 |
| 6a | UProgressionSubsystem + 三里程碑 + 存读档 + sim.goals/sim.unlockall | ✅ PIE 实测 |
| 6b | 放置/配方锁定门禁、里程碑/胜利通知、注册顺序坑修复 | ✅ PIE 实测 |
| 7 | 传送带拖拽铺路径（Connect+Waypoints、FBeltSaveData.Path 存读档；规格 SPEC-DragBeltPaths.md） | ✅ 实测（PIE 拖拽 + smoke 存读档） |
| 8 | 框选批量拆除 + 禁鼠标拖拽转镜头（规格 SPEC-MarqueeDemolish.md） | ✅ 实测 |
| 9 | 内容扩充：5 物品/5 配方/3 新里程碑；sim.test4 全链（规格 SPEC-ContentChain.md） | ✅ smoke 实测 |
| 10 | 颜色区分（规格 SPEC-ColorCoding.md)。**注意：实现已改道**——不再用 BasicShapeMaterial+MID，而是 MIC 资产烘焙（见阶段 15 与 SPEC-PixelArt.md 修订记录） | ✅ 截图+PIE 实测全彩 |
| 11 | 拆除撤销：快照式 undo（规格 SPEC-DemolishUndo.md） | ✅ smoke 实测；Z 键交互待人工 PIE |
| 12 | 自定义 GameMode + 俯视相机 Pawn（规格 SPEC-TopDownCamera.md)；阶段 15 已把相机改为**正交+整数缩放档** | ✅ 截图实测（正交生效）；手感待人工 PIE |
| 13 | 工具热键 1–8（规格 SPEC-ToolHotkeys.md） | ⏳ 已编译，待人工 PIE |
| 14 | 自动化冒烟 sim.smoke + 无头管线（规格 SPEC-SmokeTest.md)；UPlacementComponent 加 public DemolishBuilding;validate/load 提取可复用核心 | ✅ 无头 PASS 7/7 |
| 15 | 像素风视觉层：正交相机+整数缩放、M_Pixelate 后处理、MIC 染色资产管线、SceneCapture 截图自动验收（规格 SPEC-PixelArt.md，含大段修订记录） | ✅ 截图+PIE 实测 |
| 15c | 像素纹理（主 agent 直做，builder 无额度）:PIL 程序生成 14 张白形透明底纹理（`Tools/gen_pixel_textures.py` → `Content/Art/PixelSrc/`);headless 导入 `/Game/Art/Tex/`(Nearest+无 mipmap);`M_Icon`(unlit masked,Tex×Tint)+15 个 MI_Icon_*（建筑顶图标贴片 Plane ISM);`M_BeltArrows`(PerInstanceCustomData 段长/宽驱动 32uu 均铺 + Panner 沿带向滚动，V 轴！)；物品改 Plane 图标精灵（30uu)。观感调参：像素块 2px、带宽 48uu、箭头 32uu 大箭头 | ✅ 截图实测 |
| 16 | 资源经济+矿脉（规格 SPEC-Economy.md):`UCurrencySubsystem`(Sink 伴随变现、不吃 buffer；建筑/连线扣费，带 2/格；余额屏显+进存档+sim.money/setmoney)+ `UOreFieldSubsystem`(铁/铜矿脉格集、懒生成、rig 位覆盖+出生点矿簇）+ `AOreRenderer`（矿斑贴图）；交互层执法：矿机需对应矿脉、放置/连线需付费、拆除 v1 不返还；smoke 增至 9 步 | ✅ smoke 9/9 + 截图实测 |
| 17 | 配方选择交互（规格 SPEC-RecipeCycle.md):None 模式左键点有配方建筑 → 下一个已解锁配方（跳锁定、wrap),toast 中文；Esc 回 None 沿用；换配方进度清零属预期；纯交互层，sim 零改动 | ✅ 编译+回归 9/9；PIE 点验待人工 |
| 18 | 生产速率与瓶颈反馈（规格 SPEC-RateFeedback.md):economy 层 EMA(τ=5s）速率表 + 工作中/缺料/满料/待机状态枚举（就地算）；悬停第 3 行=配方+进度+出/入速率+中文状态；sim.stats 行尾速率列；smoke rates 步（矿机/工厂速率断言） | ✅ smoke 10/10；PIE 点验待人工 |
| 19 | HUD/工具栏（规格 SPEC-HUD.md)：常驻工具栏行（fixed-key 调试文本，当前项【】高亮，Select* 统一 RefreshToolbar；无 UMG)；连线/拆除模式进入 toast（中文） | ✅ 编译+回归 10/10;PIE 点验待人工 |
| 20 | 动画第一波（规格 SPEC-Animations.md)：矿机图标持续脉动（1.2Hz±6uu)、工厂仅 bCrafting 时脉动（每帧直读，1 帧延迟内停启）；带箭头速度对齐模拟带速（BeltSpeedUU=200uu/s → Panner -6.25 格/s，箭头与物品严格同速）；拆除碎屑/冒烟后置 | ✅ 编译+回归 10/10;PIE 点验待人工 |
| 21 | 音效/BGM（规格 SPEC-Audio.md):`Tools/gen_audio.py` 纯标准库合成 7 wav（放置/拆除/连线/配方/里程碑/胜利 + 24s 相位连续无缝 BGM);headless 导入 `/Game/Art/Audio/`(S_bgm looping=true)；事件点 PlaySound2D;pawn 挂 BGM AudioComponent(0.25) | ✅ 编译+回归 10/10;PIE 听感待人工 |
| 22 | 正式地图 v1（规格 SPEC-FormalMap.md):`Content/Maps/SimMain.umap`（程序建图：万 uu 棋盘地面、太阳 15 强度+天光重捕获、PlayerStart、AMapBootstrap 矿簇落图）;GameDefaultMap/EditorStartupMap 指向它；OreField 优先读 bootstrap（无则回退代码表）；截图 rig 光照去重（世界有太阳不重复打光） | ✅ smoke 10/10 跑在 SimMain + 截图实测 |

## 关键架构决策（为什么这么做）

1. **距离→世界坐标映射归模拟层所有**：`ULogisticsSubsystem::EvalBeltPosition` 是唯一实现，渲染器禁止自算。
2. **视觉尺寸 = 模拟尺寸**：物品 cube 缩放 = `BeltItemSize(24)/100`，屏幕缝隙即模拟间距。
3. **锁定执法在交互层，模拟层宽容**：`Place`/`SetRecipe` 不查锁，`UPlacementComponent`/`sim.recipe` 查锁。
4. **缓存失效用版本号**：`DataVersion`/`LinksVersion`，不要用"数量比较"。
5. **里程碑进度 = Sink buffer 现值**；完成集存存档，解锁集读档重算。
6. **胜利信号独立委托**：`OnVictory` 与 `OnMilestoneCompleted` 分开。
7. **验证优先走无头 smoke，人工 PIE 只验交互/视觉**；视觉验收走 SceneCapture 截图（我读 PNG)。新阶段默认先问"能不能进 smoke / 能不能进截图"。
8. **染色走 MIC 资产，不走运行时 MID 参数**（实测运行时覆盖在本项目不生效）；颜色唯一来源 = `Content/Python/make_pixel_material.py` 的 `TINT_INSTANCES_SRGB` 表（sRGB 值，脚本内转 linear)。

## 协作流程（本会话确立的模式）

- **规划/验收**：主 agent（Kimi，herdr 窗格 wA:p1）读代码定根因、写规格、逐行审查 diff、做小修补。
- **执行**：opencode（herdr agent 名 `builder`，窗格 wA:p2，常驻待命）。
- **规矩**：builder 不编译（UE 工具链在 Windows）、不做 git 操作、代码注释英文/文档中文、每阶段输出改动清单+调用点自查表；主 agent 验收后才进入下一阶段。
- **恢复 builder**：herdr 会话若重启，需重新 `herdr pane split` + `herdr agent start builder --kind opencode --pane <id>`。
- opencode 权限弹窗由主 agent 通过 `herdr agent send-keys` 批准；项目根 `opencode.json` 已配 `permission.external_directory=allow`（读引擎源码不再弹）。

## 已知坑（别再踩）

- **D:/glm/simgame02 是独立 RTS 项目**，**不是 BuildSim 的副本**，勿动。
- **DLL 与源码脱节坑**：改了 C++ 必须重编 BuildSimEditor 再 PIE/无头（编辑器须先关闭）。
- **WSL→cmd.exe 引号坑**:`cmd.exe /c` 里嵌套双引号会被原样传给程序。统一用 `Intermediate/` 下的 helper .bat（build_editor / smoke_headless / smoke_shot / make_pixel_assets)，别手搓内联命令。
- **`SaveGameToSlot` 异步落盘**：紧接着 load 会读旧档造成假 PASS;sim.smoke 解法 = DeleteGameInSlot → 保存 → 轮询 DoesSaveGameExist → LoadSlotCore 返回 bool。
- **`HighResShot`/`shot` 在 `-game` 下静默不落盘**（路由正常但零日志零文件）→ 截图一律走 SceneCapture 直读（FSimConsole.cpp `CaptureSmokeShot`)。
- **材质/网格异步编译抢跑**:shader/mesh 任务在首次渲染请求后才入队，裸轮询 `jobs==0` 假通过 → 截图前两阶段捕获（预热→排空 GShaderCompilingManager+FStaticMeshCompilingManager→正式）。
- **`-game` 无头默认自选 Feature Level SM5,MIC 染色在其下静默全灰** → 渲染类运行一律带 `-sm6`。
- **MID 运行时参数覆盖在本项目不生效**（存值正确但渲染恒为默认值，PIE/-game 同）→ 染色用 MIC 烘焙;`SetMaterialInstanceVectorParameterValue` 返回值恒 false（引擎 bug)，别当判据。
- **材质 usage flag**:`set_editor_property('used_with_instanced_static_meshes')` 写成员但 Usage 面板不认 → 成员 + `SetBaseMaterialUsage` 双写（make_pixel_material.py 已这么做）。
- **颜色白化**：调色板是"想要的屏幕色"(sRGB)，直接喂线性 base color 会白成灰 → 资产侧统一 sRGB→linear 转换（脚本里有 `srgb_to_linear`)。
- **PIE 顺序**：建筑渲染器只由 `sim.play` 生成——先 `sim.play` 再 `sim.test4`，否则只见带/物品不见建筑（像"建筑透明")。
- **BasicShapes Cube 顶面 UV 轴**:U 横跨局部 Y、V 沿局部 X（带体箭头必须滚 V 轴、箭头指向 +V；滚 U 会横穿带面）。tex_belt_arrow 的朝向即按此画。
- **python 模块内函数顺序**:`make_pixel_material.py` 的 `try: main()` 调用必须在所有 def 之后（曾 `cat >>` 追加函数落在调用点后 → NameError)。
- **ISM per-instance custom data**:`ISM->NumCustomDataFloats=N` 在 RegisterComponent 前设；材质用 `MaterialExpressionPerInstanceCustomData`(data_index）读——带体箭头均铺的实现路径。
- **带体箭头构造规则（验收口径）**：箭头角平分线 ≡ 带体中轴线。实现：单字形跨满带宽（U 周期=带宽 48)、长度每 32uu 一箭头、字形居中留边；斜纹乱花的根因是带宽方向铺 1.5 个箭头交错。方向语义：V 轴 = local +X = A→B 流向，字形尖端 +V,Panner speed_y=-0.5（负速度图案沿 +V 爬）。已实测：直带/对角带居中偏差 ≤3px、尖端向下游。
- **SceneCapture 里材质时间冻结**：两张相隔 600 tick 的捕获逐字节一致（Panner 不走），别想用双帧截图测滚动方向；静态形状分析（apex 位置/离散度剖面）可测尖端朝向。
- **矿斑"先画先得"的顺序坑**：矿团 AddBlob 互相覆盖时先画的类型锁定格子——rig 矿机位的矿团必须半径 1 且先于玩家矿簇生成（曾 (0,0) 铁矿被铜团抢走、(0,2) 又被铁团回抢，smoke 连挂两次才定位）。
- **货币变现别吃 Sink buffer**：里程碑进度=buffer 现值，货币只能"伴随累计"（快照差分、只认正增量、读档重置基线）。
- **unity 构建同名 static 冲突**：两个 .cpp 里文件级 `static` 同名函数在 unity 合编时撞车（C2084/C2264；合编名单随工作区变化）——共享小函数一律放 `inline` 头（PlayUiSound 已收进 `Sim/SimAudio.h`)。
- **headless 建关卡三坑**:`spawn_actor_from_object` 对裸 StaticMesh 返回 None（按类 spawn 再设组件网格）；删掉的同路径关卡会让 NewLevel 失败（改用 load_level+清 actor 幂等）；裸图默认光照远暗于引擎模板（太阳要显式强度+天光 RecaptureSky)。
- **显示名一律中文**（2026-08-28 用户要求）：建筑/配方/里程碑 DisplayName 在 USimContentRegistry.cpp（唯一来源）；物品中文名走 `USimContentRegistry::GetItemDisplayName(tag)`（悬停/sim.stats/sim.goals 统一调它，加新物品要同步加表）；toast 用中文。
- `Interaction/USimBindingComponent.*` 是**已删除的废弃文件**，勿恢复；活版本在 `Sim/USimBindingComponent.h`。
- `Binaries/`、`Intermediate/`、`DerivedDataCache/` 被提交在 git 里，工作区常驻噪音属正常。
- 重构前的旧存档不兼容，丢弃即可。
- 里程碑注册时机：解锁靠 RegisterMilestone 的即时 ApplyUnlocks 兜底——已实现，勿删。

## 下一步候选（按建议优先级）

1. **人工 PIE 综合验收**：悬停（速率/状态）、相机手感、热键 1–8、点按换配方、矿脉/货币执法 → 通过后把阶段 10–18 一并提交（等用户发话再做 git)。
2. **C9 游戏内 HUD/工具栏**：热键已有但无可视工具栏；配方面板也可并入。
3. **C7 音效/BGM**：放置/拆除/运转/胜利/环境乐。
4. **C8 动画/特效**：矿机挖掘、工厂冒烟、拆除碎屑、图标"工作/停机"两态。
5. 真内容管线（真实数据资产+正式地图）/ Mass 物流（性能）——往后排。

## 恢复工作检查单

1. 读本文件 → 确认 git 状态
2. 改了 C++:`cmd.exe /c "D:\glm\two\Intermediate\build_editor.bat"`（编辑器须关闭）
3. 逻辑回归：`cmd.exe /c "D:\glm\two\Intermediate\smoke_headless.bat"` → 退出码 0 + `SMOKE: PASS (7/7)`
4. 改了材质脚本/资产：先 `python3 Tools/gen_pixel_textures.py`（若改图标）或 `python3 Tools/gen_audio.py`（若改音效）再 `cmd.exe /c "D:\glm\two\Intermediate\make_pixel_assets.bat"`；改了地图脚本：`cmd.exe /c "D:\glm\two\Intermediate\make_sim_map.bat"`（编辑器均须关闭）
5. 视觉回归：`cmd.exe /c "D:\glm\two\Intermediate\smoke_shot.bat"` → 退出码 0 + 读 `Saved/Screenshots/SmokeShot.png`
6. PIE 人工：先 `sim.play`；悬停/相机/热键/`sim.goals`
