# 阶段 17 规格:配方选择交互(点按循环)

> 实施者:builder(opencode)。规划/验收:主 agent。
> 规矩:不编译、不做 git、代码注释英文、完成后输出改动清单+调用点自查表。

## 背景

- 换配方目前只有 `sim.recipe <id> <index>` 控制台命令,游戏内玩家无法操作。
- 项目无 UMG;悬停信息(DrawDebugString)已能显示当前配方+进度,是现成的反馈面。
- 热键 1–8 已被工具占用,滚轮已被缩放占用——不引入面板/快捷键,走最简交互。

## 设计:None 模式点按循环

- **入口**:`UPlacementComponent` 在 `EPlacementMode::None`(未选工具)下,左键点击一个有配方的建筑 → 切到**下一个已解锁配方**(跳过锁定项,循环 wrap),屏幕 toast `配方 → 炼铜`(红色?不,用普通白/绿色,别用错误的红色)+ 日志一行。无配方建筑(矿机/带/分流/回收站)点击无反应(安静,不 toast)。
- **实现位置**:TickComponent 的模式 switch 里 None 分支目前无点击处理;按既有 `HandlePlaceBuilding` 的输入读取方式(`WasInputKeyJustPressed(LeftMouseButton)`)在 None 分支新增 `HandleRecipeCycle()`:
  1. `PickBuildingUnderCursor()` 拿建筑;
  2. `Buildings->FindDefinition(B->Type)`,`Def->Recipes.Num() == 0` → return;
  3. 从 `(B->RecipeId + 1) % Num` 起扫 N 次,找第一个 `Progression->IsRecipeUnlocked(R->RecipeTag)` 为真的索引(Progression 为空视为全解锁);找不到 → return;
  4. `Buildings->SetRecipe(B->Id, Found)`(模拟层宽容不查锁,锁已在第 3 步查过);
  5. toast:`GEngine->AddOnScreenDebugMessage(-1, 2.f, FColor::Cyan, FString::Printf(TEXT("配方 → %s"), *RecipeDisplayName))`。
- **Esc 回 None**:先读阶段 13 的热键代码确认 Esc 已会退回 None 模式;若没有,在热键区补 Esc → `SelectNone()`(一行)。
- **进度重置**:`SetRecipe` 自身的进度重置行为保持不变,注释里说明换配方即重置进度属预期。
- **明确不做**:面板列表 UI、点选指定项、Shift 反循环、配方图标条。(面板留给后续 HUD 阶段。)

## 验收(主 agent 执行)

1. 编译通过;`smoke_headless.bat` 仍 PASS 9/9(逻辑无回归;本阶段纯交互层,smoke 不模拟点击)。
2. PIE 人工:None 模式点工厂 → 配方逐个循环且锁定项被跳过(先 `sim.goals` 看锁);toast 中文;悬停信息即时反映新配方与进度;点矿机/分流器无反应;换配方后原进度清零。
