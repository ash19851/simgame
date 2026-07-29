#include "Actor/ABuildingActor.h"
#include "Sim/USimBindingComponent.h"
#include "Sim/UBuildingSubsystem.h"
#include "Sim/USimRootSubsystem.h"
#include "Sim/Data/UBuildingDataAsset.h"

#include "Components/StaticMeshComponent.h"
#include "UObject/ConstructorHelpers.h"

ABuildingActor::ABuildingActor()
{
	PrimaryActorTick.bCanEverTick = true;

	RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));

	Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
	Mesh->SetupAttachment(RootComponent);
	Mesh->SetMobility(EComponentMobility::Movable);

	Binding = CreateDefaultSubobject<USimBindingComponent>(TEXT("Binding"));
}

void ABuildingActor::BeginPlay()
{
	Super::BeginPlay();
}

void ABuildingActor::Bind(int32 Id)
{
	if (Binding) Binding->BoundId = Id;
}

void ABuildingActor::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	if (!Binding || Binding->BoundId == INDEX_NONE) return;

	USimRootSubsystem* Sim = nullptr;
	if (const UWorld* World = GetWorld())
	{
		if (UGameInstance* GI = World->GetGameInstance())
		{
			Sim = GI->GetSubsystem<USimRootSubsystem>();
		}
	}
	if (!Sim) return;

	const UBuildingSubsystem* Buildings = Sim->GetBuildings();
	if (!Buildings) return;

	const FBuildingInstance* B = Buildings->Find(Binding->BoundId);
	if (!B) return;

	// Sync visual position to the sim's truth.
	SetActorLocation(FVector(B->Position.X, B->Position.Y, 0.f));
	SetActorRotation(FRotator(0.f, B->Rotation, 0.f));
}
