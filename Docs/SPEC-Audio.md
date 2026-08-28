# 阶段 21 规格:音效与 BGM(C7)

> 实施者:builder(opencode)。规划/验收:主 agent。
> 规矩:不编译、不做 git、代码注释英文、完成后输出改动清单+调用点自查表。

## 背景

游戏目前完全无声。沿用"程序生成资产"路线(与像素纹理同族):**Python 纯标准库合成 WAV → headless 导入 → 事件点播放**。不引外部音频素材、不引新依赖。

## 资产管线

### 1. `Tools/gen_audio.py`(新文件,纯标准库:`wave`/`struct`/`math`/`array`)

- 输出 `Content/Art/Audio/*.wav`(44.1kHz,16-bit PCM,单声道):
  - `place.wav`:140Hz 正弦 90ms 指数衰减 + 15ms 轻噪声(放置"咚");
  - `demolish.wav`:滑动平均低通后的噪声爆发 180ms 快衰减(拆除"咔嚓");
  - `belt.wav`:正弦扫频 500→900Hz,70ms(连线"咻");
  - `recipe.wav`:660→880Hz 双音,60ms(换配方"嘀");
  - `milestone.wav`:880+1320Hz 泛音,400ms 衰减(里程碑"叮");
  - `victory.wav`:523/659/784Hz 三连音各 180ms 微叠(胜利);
  - `bgm.wav`:**24s 无缝循环垫乐**——双声部(A2+E3 微失谐)加 6s 一换的低音进行(A2/G2/F2/E2),慢 LFO 呼吸;**频率取 1/24s 的整数倍保证首尾相位连续**;音量做低(峰值 ≤0.25)。
- 合成参数以"听感干净"为准,别过度设计;注释写明每段包络/频率。

### 2. 导入(并入现有 `Content/Python/make_pixel_material.py`,新增 `import_audio()` 挂进 `main()`)

- `AssetImportTask` 逐文件导入 `/Game/Art/Audio/S_<stem>`(S_place、S_demolish、…、S_bgm),幂等(replace_existing),保存。
- `S_bgm` 额外 `set_editor_property('looping', True)`;其余不动。
- `Intermediate/make_pixel_assets.bat` 不用改(同一个入口)。

## 播放接线(C++,全部 `UGameplayStatics::PlaySound2D` 一次性小函数搞定)

- `UPlacementComponent`:
  - 放置成功(Place 成功分支)、连线成功(HandleBeltPickTarget 成功分支):分别 S_place、S_belt;
  - 拆除:`DemolishBuilding` 成功与框选批量拆除结束处:S_demolish;
  - `HandleRecipeCycle` 成功:S_recipe。
- `ABuildingRenderer::HandleMilestoneCompleted` → S_milestone;`HandleVictory` → S_victory(这两处已有 toast,声音并置)。
- **BGM**:`ABuildSimPawn::BeginPlay` 挂 `UAudioComponent`(NewObject+Register,`SetSound(S_bgm)`,`bLooping` 由资产控制,音量 0.25,`Play()`)。
- 声音资产加载:各处以 `LoadObject<USoundWave>(nullptr, TEXT("/Game/Art/Audio/S_xxx.S_xxx"))` 静态缓存,缺失只 Warning 不崩(沿用 MIC 模式)。
- 音量常量在各自调用点注释说明;v1 不做音量设置界面。

## 明确不做

- 3D 空间衰减/声像(全 2D);音量设置 UI;更多曲库;音频压缩格式调优。
- 拆除碎屑/冒烟(C8 第二波,另行)。

## 验收(主 agent 执行)

1. `python3 Tools/gen_audio.py` 出 7 个 wav;`make_pixel_assets.bat` 后 `/Game/Art/Audio/` 下 7 个资产,S_bgm looping=true。
2. 编译通过;`smoke_headless.bat` 仍 PASS 10/10(零逻辑改动)。
3. PIE 人工:放置/连线/拆除/换配方/里程碑/胜利各出声一次;BGM 循环无明显接缝、音量不吵。
