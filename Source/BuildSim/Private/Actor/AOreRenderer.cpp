#include "Actor/AOreRenderer.h"
#include "Sim/UOreFieldSubsystem.h"
#include "Sim/USimRootSubsystem.h"

#include "Components/InstancedStaticMeshComponent.h"
#include "Components/SceneComponent.h"
#include "Engine/GameInstance.h"
#include "Engine/StaticMesh.h"
#include "Engine/World.h"
#include "Materials/MaterialInterface.h"

DEFINE_LOG_CATEGORY_STATIC(LogOreRenderer, Log, All);

AOreRenderer::AOreRenderer()
{
	// The ore field never changes in v1 — build once, never tick.
	PrimaryActorTick.bCanEverTick = false;

	USceneComponent* Root = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	SetRootComponent(Root);
}

void AOreRenderer::BeginPlay()
{
	Super::BeginPlay();

	UOreFieldSubsystem* Ore = nullptr;
	if (const UWorld* World = GetWorld())
	{
		if (UGameInstance* GI = World->GetGameInstance())
		{
			Ore = GI->GetSubsystem<UOreFieldSubsystem>();
		}
	}
	if (!Ore) return;

	// Lazy generation happens inside these getters on first call.
	BuildPatch(IronISM,   TEXT("MI_Icon_OrePatch_Iron"),   Ore->GetIronCells());
	BuildPatch(CopperISM, TEXT("MI_Icon_OrePatch_Copper"), Ore->GetCopperCells());
}

void AOreRenderer::BuildPatch(UInstancedStaticMeshComponent*& OutISM, const TCHAR* MicName, const TSet<FIntPoint>& Cells)
{
	if (Cells.Num() == 0) return;

	UStaticMesh* Plane = LoadObject<UStaticMesh>(nullptr, TEXT("StaticMesh'/Engine/BasicShapes/Plane.Plane'"));
	if (!Plane) return;

	OutISM = NewObject<UInstancedStaticMeshComponent>(this);
	OutISM->SetupAttachment(GetRootComponent());
	OutISM->RegisterComponent();
	OutISM->SetStaticMesh(Plane);

	// Same asset-driven pattern as the building/belt renderers: pre-baked
	// MIC, mesh default material as the one-shot-warning fallback.
	UMaterialInterface* Mic = LoadObject<UMaterialInterface>(nullptr,
		*FString::Printf(TEXT("/Game/Art/%s.%s"), MicName, MicName));
	if (!Mic)
	{
		UE_LOG(LogOreRenderer, Warning, TEXT("%s not found — ore patches fall back to the mesh material"), MicName);
		Mic = Plane->GetMaterial(0);
	}
	if (Mic)
	{
		OutISM->SetMaterial(0, Mic);
	}

	// One quad per ore cell: centered on the cell (cells are grid-aligned),
	// inset to 94% of the 128uu cell so patches read as separate islands,
	// Z=1 to float just above the ground plane without z-fighting. The
	// engine plane is 100uu, hence the /100 scale.
	const float CellSize = USimRootSubsystem::GridCellSize;
	const float Scale = CellSize * 0.94f / 100.f;
	TArray<FTransform> Xforms;
	Xforms.Reserve(Cells.Num());
	for (const FIntPoint& Cell : Cells)
	{
		Xforms.Add(FTransform(FQuat::Identity,
			FVector(Cell.X * CellSize, Cell.Y * CellSize, 1.f),
			FVector(Scale, Scale, 1.f)));
	}
	OutISM->AddInstances(Xforms, true);  // true = world space
}
