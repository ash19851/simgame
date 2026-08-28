#include "Interaction/ABuildSimPawn.h"
#include "Camera/CameraComponent.h"
#include "Components/AudioComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "GameFramework/PlayerController.h"
#include "Components/SceneComponent.h"
#include "Materials/Material.h"
#include "Sound/SoundWave.h"

namespace
{
	// Fixed framing constants. The arm pitches down -55deg from behind, so
	// the camera faces +X (east): W pans east, D pans +Y, and the viewport's
	// top/right edges map to +X/+Y accordingly.
	// Discrete ortho zoom ladder: OrthoWidth = BaseOrthoWidth << level
	// (512/1024/2048/4096/8192). Integer power-of-two steps keep the
	// world-to-pixel ratio stable under the pixel-art post process.
	constexpr float BaseOrthoWidth = 512.f;
	constexpr int32 NumZoomLevels = 5;
	constexpr int32 DefaultZoomLevel = 2;
	// Cursor-edge scroll band in pixels around the viewport border.
	constexpr float EdgeScrollPx = 24.f;
}

ABuildSimPawn::ABuildSimPawn()
{
	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.bStartWithTickEnabled = true;

	Root = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	SetRootComponent(Root);

	// Fixed -55deg boom. No collision probe (nothing above the ground plane
	// to hit) and no rotation inheritance — the pawn never rotates anyway,
	// but cursor deprojection and edge-scroll math assume a fixed camera.
	// Ortho framing ignores the arm length; only the pitch is meaningful.
	CameraArm = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraArm"));
	CameraArm->SetupAttachment(Root);
	CameraArm->SetRelativeRotation(FRotator(-55.f, 0.f, 0.f));
	CameraArm->TargetArmLength = 2000.f;
	CameraArm->bDoCollisionTest = false;
	CameraArm->bInheritPitch = false;
	CameraArm->bInheritYaw = false;
	CameraArm->bInheritRoll = false;

	Camera = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
	Camera->SetupAttachment(CameraArm, USpringArmComponent::SocketName);
	Camera->SetProjectionMode(ECameraProjectionMode::Orthographic);
	ZoomLevel = FMath::Clamp(DefaultZoomLevel, 0, NumZoomLevels - 1);
	Camera->SetOrthoWidth(BaseOrthoWidth * static_cast<float>(1 << ZoomLevel));
}

void ABuildSimPawn::BeginPlay()
{
	Super::BeginPlay();

	// Pure top-down mover: clamp Z to 0 so arm math and the cursor's
	// Z=0-plane deprojection stay consistent.
	SetActorLocation(FVector(GetActorLocation().X, GetActorLocation().Y, 0.f));

	// Pixel-art post process: hook M_Pixelate into the camera's blendable
	// chain when the asset exists (it is generated headlessly by
	// Content/Python/make_pixel_material.py). A missing asset just means an
	// unfiltered scene — warn, never crash.
	if (UMaterial* PixelMat = LoadObject<UMaterial>(nullptr, TEXT("/Game/Art/M_Pixelate.M_Pixelate")))
	{
		Camera->PostProcessSettings.WeightedBlendables.Array.Add(FWeightedBlendable(1.f, PixelMat));
		UE_LOG(LogTemp, Log, TEXT("Pixelate post process enabled (M_Pixelate)"));
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("M_Pixelate not found — running without pixel post process"));
	}

	// BGM (phase 21): the 24s seamless ambient pad loops via the sound
	// asset's own looping flag; volume 0.25 keeps it well under the SFX
	// (v1: no volume UI). Missing asset = silent game, one warning.
	if (USoundWave* Bgm = LoadObject<USoundWave>(nullptr, TEXT("/Game/Art/Audio/S_bgm.S_bgm")))
	{
		UAudioComponent* BgmPlayer = NewObject<UAudioComponent>(this);
		BgmPlayer->bAutoActivate = false;  // Play() is issued explicitly below
		BgmPlayer->SetupAttachment(GetRootComponent());
		BgmPlayer->RegisterComponent();
		BgmPlayer->SetSound(Bgm);
		BgmPlayer->SetVolumeMultiplier(0.25f);
		BgmPlayer->Play();
		UE_LOG(LogTemp, Log, TEXT("BGM started (S_bgm)"));
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("S_bgm not found — running without music"));
	}
}

void ABuildSimPawn::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	ApplyZoom();
	ApplyPanning(DeltaSeconds);
}

void ABuildSimPawn::ApplyZoom()
{
	// Wheel steps move a discrete ortho zoom level; width doubles per step
	// and clamps at the ladder ends. No level change = no camera touch.
	if (!Camera) return;

	APlayerController* PC = Cast<APlayerController>(GetController());
	if (!PC) return;

	int32 NewLevel = ZoomLevel;
	if (PC->WasInputKeyJustPressed(EKeys::MouseScrollUp))   NewLevel -= 1;  // zoom in
	if (PC->WasInputKeyJustPressed(EKeys::MouseScrollDown)) NewLevel += 1;  // zoom out
	NewLevel = FMath::Clamp(NewLevel, 0, NumZoomLevels - 1);

	if (NewLevel != ZoomLevel)
	{
		ZoomLevel = NewLevel;
		Camera->SetOrthoWidth(BaseOrthoWidth * static_cast<float>(1 << ZoomLevel));
	}
}

void ABuildSimPawn::ApplyPanning(float Dt)
{
	APlayerController* PC = Cast<APlayerController>(GetController());
	if (!PC) return;

	// Fixed pan speed (spring arm length is constant in ortho mode; zoom no
	// longer changes it, so the old arm-scaled speed collapsed to a constant).
	const float Speed = CameraArm ? CameraArm->TargetArmLength * 0.75f : 1500.f;

	// Direct key reads, same direct-key style as UPlacementComponent (this
	// project deliberately uses no input-mapping assets).
	FVector2D Move(0.f, 0.f);
	if (PC->IsInputKeyDown(EKeys::W) || PC->IsInputKeyDown(EKeys::Up))    Move.X += 1.f;
	if (PC->IsInputKeyDown(EKeys::S) || PC->IsInputKeyDown(EKeys::Down))  Move.X -= 1.f;
	if (PC->IsInputKeyDown(EKeys::D) || PC->IsInputKeyDown(EKeys::Right)) Move.Y += 1.f;
	if (PC->IsInputKeyDown(EKeys::A) || PC->IsInputKeyDown(EKeys::Left))  Move.Y -= 1.f;

	// Edge scroll: only when the cursor is inside the viewport; a missing /
	// outside cursor (GetMousePosition fails) never scrolls. Screen axes map
	// to the fixed framing: viewport top = +X (away from camera), right = +Y.
	float MouseX = 0.f, MouseY = 0.f;
	int32 ViewW = 0, ViewH = 0;
	if (PC->GetMousePosition(MouseX, MouseY))
	{
		PC->GetViewportSize(ViewW, ViewH);
		if (ViewW > 0 && ViewH > 0)
		{
			if (MouseX <= EdgeScrollPx)                              Move.Y -= 1.f;
			if (MouseX >= static_cast<float>(ViewW) - EdgeScrollPx)  Move.Y += 1.f;
			if (MouseY <= EdgeScrollPx)                              Move.X += 1.f;
			if (MouseY >= static_cast<float>(ViewH) - EdgeScrollPx)  Move.X -= 1.f;
		}
	}

	if (Move.IsNearlyZero()) return;
	Move.Normalize();  // diagonals and key+edge combos must not be faster
	AddActorWorldOffset(FVector(Move.X * Speed * Dt, Move.Y * Speed * Dt, 0.f));
}
