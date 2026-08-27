#include "Sim/UProgressionSubsystem.h"
#include "Sim/UBuildingSubsystem.h"
#include "Sim/SimGameplayTags.h"
#include "Sim/Data/UBuildingDataAsset.h"
#include "Sim/Data/UMilestoneDataAsset.h"

#include "Engine/GameInstance.h"

DEFINE_LOG_CATEGORY_STATIC(LogProgression, Log, All);

void UProgressionSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Buildings = Collection.InitializeDependency<UBuildingSubsystem>();
	check(Buildings);

	// Hard-coded starting unlocks (data-driven content can extend via
	// milestones): the iron-age loop is available from minute one.
	UnlockedBuildings = {
		FSimGameplayTags::Building_Miner(),
		FSimGameplayTags::Building_Belt(),
		FSimGameplayTags::Building_Factory(),
		FSimGameplayTags::Building_Sink(),
	};
	UnlockedRecipes = {
		FSimGameplayTags::Recipe_SmeltIron(),
	};
}

void UProgressionSubsystem::Deinitialize()
{
}

void UProgressionSubsystem::Tick(float Dt)
{
	// Checking sinks every tick is wasteful; once per sim-second is plenty
	// for delivery counting (items arrive at 0.5s+ cadence).
	CheckTimer += Dt;
	if (CheckTimer >= 1.f)
	{
		CheckTimer -= 1.f;
		CheckMilestones();
	}
}

void UProgressionSubsystem::RegisterMilestone(const UMilestoneDataAsset* Def)
{
	if (!Def || !Def->MilestoneTag.IsValid()) return;
	if (Milestones.ContainsByPredicate(
		[&Def](const TObjectPtr<const UMilestoneDataAsset>& M) { return M->MilestoneTag == Def->MilestoneTag; }))
	{
		return;  // duplicate registration (registry survives PIE restarts)
	}
	Milestones.Add(Def);

	// A milestone completed in a previous session (sim.load before defs were
	// registered, e.g. loading straight into a fresh PIE world) must apply
	// its unlocks NOW, or they are lost until an unrelated rebuild.
	if (CompletedMilestones.Contains(Def->MilestoneTag))
	{
		ApplyUnlocks(Def);
	}
}

bool UProgressionSubsystem::IsBuildingUnlocked(FGameplayTag BuildingTag) const
{
	return bUnlockedAll || UnlockedBuildings.Contains(BuildingTag);
}

bool UProgressionSubsystem::IsRecipeUnlocked(FGameplayTag RecipeTag) const
{
	return bUnlockedAll || UnlockedRecipes.Contains(RecipeTag);
}

void UProgressionSubsystem::UnlockAll()
{
	bUnlockedAll = true;
	UE_LOG(LogProgression, Log, TEXT("UnlockAll: all buildings and recipes unlocked"));
}

void UProgressionSubsystem::CountSinkDeliveries(TMap<FGameplayTag, int32>& Out) const
{
	Out.Reset();
	if (!Buildings) return;
	for (const FBuildingInstance& B : Buildings->GetAll())
	{
		if (B.Type != FSimGameplayTags::Building_Sink()) continue;
		// Test-rig sinks are isolated from progression so test deliveries
		// never advance (or pollute) milestone counting.
		if (!B.bCountsTowardMilestones) continue;
		for (const auto& KVP : B.Buffer)
		{
			Out.FindOrAdd(KVP.Key) += KVP.Value;
		}
	}
}

void UProgressionSubsystem::ApplyUnlocks(const UMilestoneDataAsset* Def)
{
	for (const FGameplayTag& Tag : Def->UnlockedBuildings) UnlockedBuildings.Add(Tag);
	for (const FGameplayTag& Tag : Def->UnlockedRecipes)   UnlockedRecipes.Add(Tag);
}

void UProgressionSubsystem::RebuildUnlocks()
{
	// Same starting set as Initialize.
	UnlockedBuildings = {
		FSimGameplayTags::Building_Miner(),
		FSimGameplayTags::Building_Belt(),
		FSimGameplayTags::Building_Factory(),
		FSimGameplayTags::Building_Sink(),
	};
	UnlockedRecipes = {
		FSimGameplayTags::Recipe_SmeltIron(),
	};
	for (const TObjectPtr<const UMilestoneDataAsset>& M : Milestones)
	{
		if (M && CompletedMilestones.Contains(M->MilestoneTag))
		{
			ApplyUnlocks(M);
		}
	}
}

void UProgressionSubsystem::CheckMilestones()
{
	if (Milestones.Num() == 0) return;

	TMap<FGameplayTag, int32> Delivered;
	CountSinkDeliveries(Delivered);

	for (const TObjectPtr<const UMilestoneDataAsset>& M : Milestones)
	{
		if (!M || CompletedMilestones.Contains(M->MilestoneTag)) continue;

		bool bMet = true;
		for (const FItemStack& Req : M->Requirements)
		{
			const int32* Have = Delivered.Find(Req.Item);
			if (!Have || *Have < Req.Count) { bMet = false; break; }
		}
		if (!bMet) continue;

		CompletedMilestones.Add(M->MilestoneTag);
		ApplyUnlocks(M);
		UE_LOG(LogProgression, Log, TEXT("Milestone completed: %s"), *M->MilestoneTag.ToString());
		OnMilestoneCompleted.Broadcast(M->MilestoneTag, M->DisplayName);

		if (M->bIsFinalVictory)
		{
			// Victory is its own signal, fired exactly once.
			UE_LOG(LogProgression, Log, TEXT("=== VICTORY: final milestone %s completed ==="), *M->MilestoneTag.ToString());
			OnVictory.Broadcast();
		}
	}
}

void UProgressionSubsystem::QueryGoals(TArray<FMilestoneGoalStatus>& Out) const
{
	Out.Reset(Milestones.Num());
	TMap<FGameplayTag, int32> Delivered;
	CountSinkDeliveries(Delivered);

	for (const TObjectPtr<const UMilestoneDataAsset>& M : Milestones)
	{
		if (!M) continue;
		FMilestoneGoalStatus& S = Out.AddDefaulted_GetRef();
		S.Tag = M->MilestoneTag;
		S.DisplayName = M->DisplayName;
		S.bCompleted = CompletedMilestones.Contains(M->MilestoneTag);
		S.Requirements = M->Requirements;
		for (const FItemStack& Req : M->Requirements)
		{
			const int32* Have = Delivered.Find(Req.Item);
			S.Delivered.Add(Have ? FMath::Min(*Have, Req.Count) : 0);
		}
	}
}

void UProgressionSubsystem::RestoreFromSave(const TArray<FGameplayTag>& Completed, bool bInUnlockedAll)
{
	CompletedMilestones.Reset();
	for (const FGameplayTag& Tag : Completed)
	{
		CompletedMilestones.Add(Tag);
	}
	bUnlockedAll = bInUnlockedAll;
	RebuildUnlocks();
	UE_LOG(LogProgression, Log, TEXT("Restored %d completed milestones (unlockAll=%d)"),
		CompletedMilestones.Num(), bUnlockedAll ? 1 : 0);
}
