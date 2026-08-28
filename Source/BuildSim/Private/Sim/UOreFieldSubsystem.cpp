#include "Sim/UOreFieldSubsystem.h"

#include "Sim/USimRootSubsystem.h"

DEFINE_LOG_CATEGORY_STATIC(LogOreField, Log, All);

void UOreFieldSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	// The layout is code-written and lazy; nothing to depend on here.
	Super::Initialize(Collection);
}

EOreType UOreFieldSubsystem::GetOreAt(FIntPoint Cell)
{
	EnsureGenerated();
	if (IronCells.Contains(Cell))   return EOreType::Iron;
	if (CopperCells.Contains(Cell)) return EOreType::Copper;
	return EOreType::None;
}

bool UOreFieldSubsystem::HasOreAt(FIntPoint Cell, EOreType Type)
{
	return GetOreAt(Cell) == Type;
}

const TSet<FIntPoint>& UOreFieldSubsystem::GetIronCells()
{
	EnsureGenerated();
	return IronCells;
}

const TSet<FIntPoint>& UOreFieldSubsystem::GetCopperCells()
{
	EnsureGenerated();
	return CopperCells;
}

void UOreFieldSubsystem::AddBlob(EOreType Type, FIntPoint Center, int32 Radius)
{
	TSet<FIntPoint>& Target = (Type == EOreType::Iron) ? IronCells : CopperCells;
	const int32 R2 = Radius * Radius;
	for (int32 Dy = -Radius; Dy <= Radius; ++Dy)
	{
		for (int32 Dx = -Radius; Dx <= Radius; ++Dx)
		{
			if (Dx * Dx + Dy * Dy > R2) continue;  // round blob silhouette
			const FIntPoint Cell(Center.X + Dx, Center.Y + Dy);
			// First paint wins: cells mandated for the test rigs keep their
			// type even when a later blob overlaps them.
			if (IronCells.Contains(Cell) || CopperCells.Contains(Cell)) continue;
			Target.Add(Cell);
		}
	}
}

void UOreFieldSubsystem::EnsureGenerated()
{
	if (bGenerated) return;
	bGenerated = true;

	//--- rig coverage (cells = world/128) ---------------------------------
	// Rig miner positions: iron miners at world (0,0) -> cell (0,0) in every
	// scenario; copper miners at world (0,256) -> (0,2) (test3) and world
	// (0,512) -> (0,4) (test4). Small blobs so the rigs sit on ore.
	// ORDER MATTERS (first paint wins): the iron home cell must be painted
	// before the copper blobs, whose radius-2 reach would otherwise claim it.
	AddBlob(EOreType::Iron,   FIntPoint(0, 0), 1);
	AddBlob(EOreType::Copper, FIntPoint(0, 2), 1);
	AddBlob(EOreType::Copper, FIntPoint(0, 4), 1);

	//--- player-facing clusters near spawn (centers within +-1500uu) ------
	// Two iron and three copper veins, radius 3-5 cells, so expansion from
	// the spawn area has both resources within reach.
	AddBlob(EOreType::Iron,   FIntPoint(8, -6),  4);
	AddBlob(EOreType::Iron,   FIntPoint(-9, 5),  4);
	AddBlob(EOreType::Copper, FIntPoint(-8, -7), 4);
	AddBlob(EOreType::Copper, FIntPoint(8, 7),   4);
	AddBlob(EOreType::Copper, FIntPoint(4, -10), 3);

	UE_LOG(LogOreField, Log, TEXT("ore field generated: %d iron cells, %d copper cells"),
		IronCells.Num(), CopperCells.Num());
}
