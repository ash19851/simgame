# 阶段 12 规格：自定义 GameMode + 俯视相机

> 实施者：builder（opencode）。规划/验收：主 agent。
> 规矩：不编译、不做 git、代码注释英文、完成后输出改动清单。

## 背景（含一个重要发现）

- 现在 PIE 用引擎默认 GameModeBase + DefaultPawn 飞行相机：WASD 乱飞、无边界、手感差。
- **关键发现**：`ABuildSimPlayerController` 当前根本没被使用——没有任何 GameMode 把 PlayerControllerClass 指向它（`sim.build` 在 sim.play 前报 "no Placement component" 就是证据，Cmd_Play 靠 NewObject 兜底）。阶段 8 的 `SetIgnoreLookInput(true)` 也因此是死代码。本阶段一并根治。
- 交互层（UPlacementComponent）的鼠标拾取走 `DeprojectMousePositionToWorld` + Z=0 平面，与相机无关，不受影响。

## 设计

### 1. `ABuildSimGameMode`（新文件，放 Interaction/）

```cpp
AGameModeBase 子类，构造里：
  DefaultPawnClass = ABuildSimPawn::StaticClass();
  PlayerControllerClass = ABuildSimPlayerController::StaticClass();
```
就这些，不加别的。

### 2. `ABuildSimPawn`（新文件，放 Interaction/）

- 组件：`USceneComponent` Root → `USpringArmComponent` CameraArm（`SetRelativeRotation(FRotator(-55,0,0))`、`TargetArmLength = 2000`、`bDoCollisionTest = false`、`bInheritPitch/Yaw/Roll = false`）→ `UCameraComponent` 挂臂端。
- **不要** MovementComponent/重力/碰撞响应——纯 Tick 驱动 `SetActorLocation` 平移；BeginPlay 把 Z 钳到 0。
- Tick(Dt) 输入全部直读键（沿用 UPlacementComponent 的 direct-key 风格，不配 input mapping 资产）：
  - **WASD/方向键平移**：`PC->IsInputKeyDown(EKeys::W)` 等，速度 = `TargetArmLength * 0.75f` uu/s（随缩放缩放），只动 XY。
  - **边缘滚屏**：`PC->GetMousePosition` + `PC->GetViewportSize`，光标距边 ≤24px 时按同速度往对应方向平移；光标在视口外不计。
  - **滚轮缩放**：`WasInputKeyJustPressed(EKeys::MouseScrollUp/Down)` → `TargetArmLength` ×0.85 / ÷0.85，clamp [600, 5000]。
- 类注释写明：俯视固定机位，无旋转输入；旋转由阶段 8 的 SetIgnoreLookInput 双保险。

### 3. `Config/DefaultEngine.ini`

追加：
```ini
[/Script/EngineSettings.GameMapsSettings]
GlobalDefaultGameMode=/Script/BuildSim.BuildSimGameMode
```

### 4. 兼容性检查（自查表要回答）

- `sim.play` 的 `FindComponentByClass<UPlacementComponent>()` 在自定义 PC 下直接命中默认子对象（NewObject 兜底路径不再触发）——确认不重复创建。
- `Cmd_Undo`/`Cmd_Build` 的 `Cast<ABuildSimPlayerController>` 现在能命中（之前投给默认 PC 会 cast 失败？读代码确认并说明）。
- 测试 rig（sim.test2/3/4）不依赖 Pawn——确认 EnsureTestRigAndRenderer 无 pawn 假设。

## 明确不做

不配 Enhanced Input 资产、不做相机滞缓/边界钳制/小地图、不动 UPlacementComponent。

## 验收（用户 PIE）

PIE 初始即俯视机位；WASD/边缘滚屏平移、滚轮缩放；拖拽铺带/框拆镜头纹丝不动（ignore-look 生效）；sim.play/build/undo/test* 全部照常。
