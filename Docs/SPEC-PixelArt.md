# 阶段 15 规格:像素风视觉层(15a 像素化渲染 + 15b 截图自动验收)

> 实施者:builder(opencode)。规划/验收:主 agent。
> 规矩:不编译、不做 git、代码注释英文、完成后输出改动清单+调用点自查表。

## 背景

- 美术方向定为像素风(Mindustry/shapez 路数:俯视 + 低分辨率 + 最近邻放大 + 限定调色板)。
- 本阶段做**渲染管线**与**验收基建**,不依赖任何美术资产;像素纹理由后续阶段(15c,Python 程序生成)接入。
- 视觉验收首次纳入自动化:无头渲染运行 + 截图,主 agent 直接读 PNG 验收,不再依赖人工 PIE。

## 改动面

### 1. `ABuildSimPawn`(正交相机 + 整数缩放档)

- `Camera->ProjectionMode = ECameraProjectionMode::Orthographic`(构造里设)。
- 缩放改为离散档位:`ZoomLevel` int(0..4),`OrthoWidth = 512 << ZoomLevel`(即 512/1024/2048/4096/8192),滚轮 in/out 各 ±1 档并 clamp。`ApplyZoom()` 内部改为应用 OrthoWidth;弹簧臂保留(俯角 -55° 与臂长 2000 不动,ortho 下臂长不影响取景)。
- 相机 PostProcess 链:BeginPlay 里 `LoadObject<UMaterial>(nullptr, TEXT("/Game/Art/M_Pixelate.M_Pixelate"))`,非空则加入 `Camera->PostProcessSettings.WeightedBlendables`(weight 1)。加载失败只 Warning,不崩溃。

### 2. 像素化后处理材质 + 染色材质(headless Python 生成,资产入库)

- `Content/Python/make_pixel_material.py`:
  - `M_Pixelate`(MD_POST_PROCESS):`uv_q = (floor(uv * ViewSize / P) + 0.5) * P / R`,P=4;`SceneTexture(PostProcessInput0, filtered=false)` 接 EmissiveColor。
  - `M_FlatTint`(Surface/Lit):VectorParameter `Tint` → BaseColor,Roughness 0.85,Metallic 0,ISM usage flag 双写。
  - 17 个 MIC(`MI_Building_*`/`MI_BeltBody`/`MI_Item_*`):parent=M_FlatTint,`Tint` 烘焙为 sRGB→linear 后的目标色。**运行时染色一律加载这些 MIC,不做 MID 参数覆盖**(见修订记录)。
- 渲染器接线:`ABuildingRenderer::GetIsmFor` 按建筑 tag 加载 `MI_Building_<Leaf>`;`ABeltRenderer` 带体用 `MI_BeltBody`、物品用 `MI_Item_<...>`;资产缺失回退网格默认材质 + 一次性 Warning。
- `Intermediate/make_pixel_assets.bat`:`UnrealEditor-Cmd.exe <uproject> -run=pythonscript -script=... -unattended -nosplash`(不带 -nullrhi,材质要真 RHI 编译)。

### 3. `FSimConsole`:smoke 加截图能力(SceneCapture 直读方案)

- `sim.smoke` 参数扩展:`[steps] [quit] [shot]`(任意位置出现的 `shot` 置标志)。
- `shot` 时,在汇总指纹之后、退出之前,`CaptureSmokeShot`:
  1. 取景:`TActorIterator<ABuildSimPawn>` 找 pawn,移到全部建筑 Position bounds 中心;OrthoWidth 取能容纳 bounds 的最小档位(最大跨度 ×1.2,向上取 512<<n)。
  2. **捕获不走控制台截图命令**(见下方"15b 修订"):SpawnActor 临时空 actor + `USceneCaptureComponent2D`,Transform/OrthoWidth 同 pawn 相机,`ProjectionType=Orthographic`,`bCaptureEveryFrame=false`,`CaptureSource=SCS_FinalColorLDR`(含后处理链,`PostProcessSettings.WeightedBlendables` 从相机拷入 M_Pixelate);`TextureTarget` = `NewObject<UTextureRenderTarget2D>` + `InitCustomFormat(1280, 720, PF_B8G8R8A8, true)`;**两阶段捕获**(先预热一发让 shader/网格任务入队,排空双编译管理器后再正式捕获);截图带**自带太阳+天光**(空世界无光照,建筑全是 lit 材质)+手动曝光。
  3. 就绪后 `FImageUtils::GetRenderTargetImage` + `SaveImageByExtension` → `Saved/Screenshots/SmokeShot.png`,日志 `[SMOKE] shot: saved <path>`。
  4. 写盘同步完成,保存后立即按 PASS/FAIL 退出;临时 actor Destroy。
- 新文件 `Intermediate/smoke_shot.bat`:`UnrealEditor.exe ... -game -windowed -ResX=1280 -ResY=720 -unattended -nosplash **-sm6** -ExecCmds="sim.smoke shot quit" -log`(不带 -nullrhi 要真渲染;**-sm6 必须**,默认自选 SM5 时 MIC 染色全灰;会在桌面短暂弹窗)。

## 15b 修订记录(2026-08-28):为什么不用控制台截图命令

`HighResShot` 与 `shot` 两条控制台路径在本项目 `-game`(-windowed,有无 `-unattended` 均同)下都**静默不落盘**:`GEngine->Exec` 路由正常、GameViewport/FViewport 均存在(已加诊断日志确认),但 FScreenshotRequest 的捕获依赖 Slate 视口真实绘制/Present 节拍,在该运行模式下不可靠且零日志。故改为 SceneCapture 直读方案(完全绕开 Slate 视口节拍,确定性)。

## 15 修订记录(2026-08-28,深夜):染色管线实测坑(全部已踩)

1. **MID 运行时参数覆盖不走**:MID 存值/参数注册/图连接全正常但渲染恒为默认值 → 改 **MIC 资产烘焙**(17 个 MI_*,颜色离线写死,运行时零参数解析;python 侧 `SetMaterialInstanceVectorParameterValue` 在本引擎版本返回值恒 false,别拿它当判据)。
2. **ISM usage flag**:`set_editor_property('used_with_instanced_static_meshes')` 写了成员但编辑器 Usage 面板不认 → 成员+官方 `SetBaseMaterialUsage` 双写。
3. **颜色空间**:调色板数值是"想要的屏幕色"(sRGB),直接当 FLinearColor 用会白化像灰 → 资产侧统一 sRGB→linear(精确 EOTF)。
4. **-game 默认 SM5**:无头 `-game` 自选 Feature Level SM5,MIC 着色全灰零日志 → `smoke_shot.bat` 固化 `-sm6`。
5. **截图抢跑竞态**:材质 shader/引擎网格异步编译,任务在首次渲染请求后才入队,裸轮询 `jobs==0` 假通过 → 两阶段捕获(预热→排空→正式)。
6. **PIE 验证顺序**:建筑渲染器只由 `sim.play` 生成——PIE 先 `sim.play` 再 `sim.test4`,否则只见带/物品不见建筑(像"建筑透明")。

## 15c 增补(2026-08-28):像素纹理管线

- **生成**:`Tools/gen_pixel_textures.py`(PIL)→ `Content/Art/PixelSrc/*.png`,14 张白形透明底图标（建筑 32px、物品 16px、带箭头 16px)。改图标改这里。
- **导入**:make_pixel_material.py `import_icon_textures()` → `/Game/Art/Tex/T_*`(AssetImportTask,Nearest + NoMipmaps + 2DPixels 组，幂等 replace)。
- **材质**:`M_Icon`(Unlit/Masked/TwoSided,`Tex`×`Tint` → Emissive,`Tex.A` → OpacityMask)+ 15 个 `MI_Icon_*` MIC（建筑 5 + 物品 10,Tex/Tint 烘焙，tint 取自 sRGB 表转 linear)。`M_BeltArrows`:深色底 + 箭头纹理，UV = TexCoord×(CustomData1/16, CustomData0/16)(U 跨带宽、V 沿段长),Panner 滚 V 轴 0.5。
- **渲染器**:`ABuildingRenderer` 加图标贴片 ISM(Plane mesh，每类型一个,MI_Icon_<Leaf>,顶面 Z=体高+2,55% footprint，不随建筑 yaw 转）;`ABeltRenderer` 带体 ISM 换 M_BeltArrows + `NumCustomDataFloats=2` + 每段 SetCustomDataValue(段长/宽)；物品 ISM 换 Plane 网格 + `MI_Icon_Item_*`(30uu,Z=12)。
- **验收**:smoke_shot 截图可见全部图标与沿带向的滚动箭头。

## 明确不做

- 不做像素纹理/sprite(15c);不做调色板量化/dithering(15d)。
- 不改打包/cooking 路径(`/Game/Art/M_Pixelate` 仅编辑器内可加载,出包再议)。
- 不做像素尺寸运行时可调(MID 参数化留给 15d)。

## 验收(主 agent 执行,已全部通过)

1. `build_editor.bat` 编译通过。
2. `make_pixel_assets.bat` → `Content/Art/` 下 19 个资产生成。
3. `smoke_headless.bat`(nullrhi 逻辑版)PASS 7/7(回归)。
4. `smoke_shot.bat` → 退出码 0 + `Saved/Screenshots/SmokeShot.png`:工厂完整入镜、块状像素化、正交无透视、**建筑按类型彩色**(黄工厂/品红 Splitter/绿 Sink/蓝铁矿机/橙铜矿机)、带体深色、物品按材料彩色。
5. PIE 人工复验(2026-08-28):`sim.play` → `sim.test4` → 像素化生效、建筑彩色、物品彩色。
