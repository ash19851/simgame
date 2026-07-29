#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Sim/SimTypes.h"
#include "ABuildingActor.generated.h"

class USimBindingComponent;
class UStaticMeshComponent;

/**
 * Pure visual representation of a building. Holds no gameplay state.
 *
 * Placement: created by the test harness / game flow after the sim has already
 * created the FBuildingInstance. The Actor reads from the sim every frame via
 * its USimBindingComponent.
 */
UCLASS()
class ABuildingActor : public AActor
{
	GENERATED_BODY()

public:
	ABuildingActor();

	UFUNCTION(BlueprintCallable, Category = Sim)
	void Bind(int32 Id);

protected:
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Sim)
	TObjectPtr<USimBindingComponent> Binding;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Sim)
	TObjectPtr<UStaticMeshComponent> Mesh;
};
