// Copyright Epic Games, Inc. All Rights Reserved.
/*===========================================================================
	Generated code exported from UnrealHeaderTool.
	DO NOT modify this manually! Edit the corresponding .h files instead!
===========================================================================*/

#include "UObject/GeneratedCppIncludes.h"
#include "Sim/Data/UBuildingDataAsset.h"
#include "GameplayTagContainer.h"

PRAGMA_DISABLE_DEPRECATION_WARNINGS
static_assert(!UE_WITH_CONSTINIT_UOBJECT, "This generated code can only be compiled with !UE_WITH_CONSTINIT_UOBJECT");
void EmptyLinkFunctionForGeneratedCodeUBuildingDataAsset() {}

// ********** Begin Cross Module References ********************************************************
ENGINE_API UClass* Z_Construct_UClass_UPrimaryDataAsset(ETypeConstructPhase);
GAMEPLAYTAGS_API UScriptStruct* Z_Construct_UScriptStruct_FGameplayTag(ETypeConstructPhase);
ENGINE_API UClass* Z_Construct_UClass_UStaticMesh(ETypeConstructPhase);
// ********** End Cross Module References **********************************************************

// ********** Begin Same Module References *********************************************************
UPackage* Z_Construct_UPackage__Script_BuildSim(ETypeConstructPhase);
BUILDSIM_API UClass* Z_Construct_UClass_UBuildingDataAsset(ETypeConstructPhase);
BUILDSIM_API UClass* Z_Construct_UClass_UBuildingDataAsset(ETypeConstructPhase);
BUILDSIM_API UClass* Z_Construct_UClass_URecipeDataAsset(ETypeConstructPhase);
// ********** End Same Module References ***********************************************************
#define UHT_STRUCT_BASE(INIT) UE::CodeGen::ConstInit::TCompiledInObjectPtr<const FStructBaseChain>(UE::Private::AsStructBaseChain(INIT))

// ********** Begin Class UBuildingDataAsset *******************************************************
#ifdef UHT_STATICS
#error UHT_STATICS already defined
#endif
#define UHT_STATICS Z_Construct_UClass_UBuildingDataAsset_Statics
struct UHT_STATICS
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Type_MetaData[] = {
		{ "BlueprintType", "true" },
		{ "Category", "Sim" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/**\n * Static definition of a building type (miner, factory, belt, etc.).\n * The gameplay tag is the single source of truth the sim uses to look it up.\n */" },
#endif
		{ "IncludePath", "Sim/Data/UBuildingDataAsset.h" },
		{ "ModuleRelativePath", "Public/Sim/Data/UBuildingDataAsset.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Static definition of a building type (miner, factory, belt, etc.).\nThe gameplay tag is the single source of truth the sim uses to look it up." },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_DisplayName_MetaData[] = {
		{ "Category", "Building" },
		{ "ModuleRelativePath", "Public/Sim/Data/UBuildingDataAsset.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_BuildingTag_MetaData[] = {
		{ "Categories", "Building" },
		{ "Category", "Building" },
		{ "ModuleRelativePath", "Public/Sim/Data/UBuildingDataAsset.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_ContainerCategory_MetaData[] = {
		{ "Categories", "Building" },
		{ "Category", "Building" },
		{ "ModuleRelativePath", "Public/Sim/Data/UBuildingDataAsset.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_Radius_MetaData[] = {
		{ "Category", "Building" },
		{ "ClampMin", "1" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Footprint radius used by the spatial index and placement checks. */" },
#endif
		{ "ModuleRelativePath", "Public/Sim/Data/UBuildingDataAsset.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Footprint radius used by the spatial index and placement checks." },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_Mesh_MetaData[] = {
		{ "Category", "Building" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Mesh spawned for the visual representation. */" },
#endif
		{ "ModuleRelativePath", "Public/Sim/Data/UBuildingDataAsset.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Mesh spawned for the visual representation." },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_MinedItem_MetaData[] = {
		{ "Category", "Miner" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** If set, this building passively produces this item every cycle. */" },
#endif
		{ "ModuleRelativePath", "Public/Sim/Data/UBuildingDataAsset.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "If set, this building passively produces this item every cycle." },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_MinedPerCycle_MetaData[] = {
		{ "Category", "Miner" },
		{ "ClampMin", "0" },
		{ "ModuleRelativePath", "Public/Sim/Data/UBuildingDataAsset.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_MineInterval_MetaData[] = {
		{ "Category", "Miner" },
		{ "ClampMin", "0.01" },
		{ "ModuleRelativePath", "Public/Sim/Data/UBuildingDataAsset.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_Recipes_MetaData[] = {
		{ "Category", "Factory" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/**\n\x09 * If non-empty, the player can pick from these recipes at runtime.\n\x09 * Hard references (TObjectPtr) rather than soft: skeleton-stage content is\n\x09 * always in memory, and hard refs let transient/synthetic DataAssets work\n\x09 * without a valid soft-object path. Switch to TSoftObjectPtr once recipes\n\x09 * are authored as real /Game/ assets and async load is desired.\n\x09 */" },
#endif
		{ "ModuleRelativePath", "Public/Sim/Data/UBuildingDataAsset.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "If non-empty, the player can pick from these recipes at runtime.\nHard references (TObjectPtr) rather than soft: skeleton-stage content is\nalways in memory, and hard refs let transient/synthetic DataAssets work\nwithout a valid soft-object path. Switch to TSoftObjectPtr once recipes\nare authored as real /Game/ assets and async load is desired." },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_bAutoAssignFirstRecipe_MetaData[] = {
		{ "Category", "Factory" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** If true, the first recipe (if any) is auto-assigned on placement. */" },
#endif
		{ "ModuleRelativePath", "Public/Sim/Data/UBuildingDataAsset.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "If true, the first recipe (if any) is auto-assigned on placement." },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_bIsBelt_MetaData[] = {
		{ "Category", "Logistics" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** True for belt segments (which act as logistics edges, not crafters). */" },
#endif
		{ "ModuleRelativePath", "Public/Sim/Data/UBuildingDataAsset.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "True for belt segments (which act as logistics edges, not crafters)." },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_bIsSplitter_MetaData[] = {
		{ "Category", "Logistics" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** True for splitter/merger buildings (1<->N routing nodes). */" },
#endif
		{ "ModuleRelativePath", "Public/Sim/Data/UBuildingDataAsset.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "True for splitter/merger buildings (1<->N routing nodes)." },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_BufferCapacityPerItem_MetaData[] = {
		{ "Category", "Buffer" },
		{ "ClampMin", "1" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Internal buffer capacity per item tag. */" },
#endif
		{ "ModuleRelativePath", "Public/Sim/Data/UBuildingDataAsset.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Internal buffer capacity per item tag." },
#endif
	};
#endif // WITH_METADATA

// ********** Begin Class UBuildingDataAsset constinit property declarations ***********************
	static const UECodeGen_Private::FTextPropertyParams NewProp_DisplayName;
	static const UECodeGen_Private::FStructPropertyParams NewProp_BuildingTag;
	static const UECodeGen_Private::FStructPropertyParams NewProp_ContainerCategory;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_Radius;
	static const UECodeGen_Private::FSoftObjectPropertyParams NewProp_Mesh;
	static const UECodeGen_Private::FStructPropertyParams NewProp_MinedItem;
	static const UECodeGen_Private::FIntPropertyParams NewProp_MinedPerCycle;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_MineInterval;
	static const UECodeGen_Private::FObjectPropertyParams NewProp_Recipes_Inner;
	static const UECodeGen_Private::FArrayPropertyParams NewProp_Recipes;
	static void NewProp_bAutoAssignFirstRecipe_SetBit(void* Obj)
	{
		((UBuildingDataAsset*)Obj)->bAutoAssignFirstRecipe = 1;
	}
	static const UECodeGen_Private::FBoolPropertyParams NewProp_bAutoAssignFirstRecipe;
	static void NewProp_bIsBelt_SetBit(void* Obj)
	{
		((UBuildingDataAsset*)Obj)->bIsBelt = 1;
	}
	static const UECodeGen_Private::FBoolPropertyParams NewProp_bIsBelt;
	static void NewProp_bIsSplitter_SetBit(void* Obj)
	{
		((UBuildingDataAsset*)Obj)->bIsSplitter = 1;
	}
	static const UECodeGen_Private::FBoolPropertyParams NewProp_bIsSplitter;
	static const UECodeGen_Private::FIntPropertyParams NewProp_BufferCapacityPerItem;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
// ********** End Class UBuildingDataAsset constinit property declarations *************************
	static FTypeConstructFunc* DependentSingletons[];
	static constexpr FCppClassTypeInfoStatic StaticCppClassTypeInfo = {
		TCppClassTypeTraits<UBuildingDataAsset>::IsAbstract,
	};
	static const UECodeGen_Private::FClassParams ClassParams;
}; // struct UHT_STATICS

// ********** Begin Class UBuildingDataAsset Property Definitions **********************************
const UECodeGen_Private::FTextPropertyParams UHT_STATICS::NewProp_DisplayName = { "DisplayName", nullptr, (EPropertyFlags)0x0010000000010015, UECodeGen_Private::EPropertyGenFlags::Text, nullptr, nullptr, 1, STRUCT_OFFSET(UBuildingDataAsset, DisplayName), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_DisplayName_MetaData), NewProp_DisplayName_MetaData) };
const UECodeGen_Private::FStructPropertyParams UHT_STATICS::NewProp_BuildingTag = { "BuildingTag", nullptr, (EPropertyFlags)0x0010000000010015, UECodeGen_Private::EPropertyGenFlags::Struct, nullptr, nullptr, 1, STRUCT_OFFSET(UBuildingDataAsset, BuildingTag), Z_Construct_UScriptStruct_FGameplayTag, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_BuildingTag_MetaData), NewProp_BuildingTag_MetaData) }; // 63c9638e64e309ea70a1c1e4688171f6669f0b1b
const UECodeGen_Private::FStructPropertyParams UHT_STATICS::NewProp_ContainerCategory = { "ContainerCategory", nullptr, (EPropertyFlags)0x0010000000010015, UECodeGen_Private::EPropertyGenFlags::Struct, nullptr, nullptr, 1, STRUCT_OFFSET(UBuildingDataAsset, ContainerCategory), Z_Construct_UScriptStruct_FGameplayTag, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_ContainerCategory_MetaData), NewProp_ContainerCategory_MetaData) }; // 63c9638e64e309ea70a1c1e4688171f6669f0b1b
const UECodeGen_Private::FFloatPropertyParams UHT_STATICS::NewProp_Radius = { "Radius", nullptr, (EPropertyFlags)0x0010000000010015, UECodeGen_Private::EPropertyGenFlags::Float, nullptr, nullptr, 1, STRUCT_OFFSET(UBuildingDataAsset, Radius), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_Radius_MetaData), NewProp_Radius_MetaData) };
const UECodeGen_Private::FSoftObjectPropertyParams UHT_STATICS::NewProp_Mesh = { "Mesh", nullptr, (EPropertyFlags)0x00PHONE-REMOVED015, UECodeGen_Private::EPropertyGenFlags::SoftObject, nullptr, nullptr, 1, STRUCT_OFFSET(UBuildingDataAsset, Mesh), Z_Construct_UClass_UStaticMesh, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_Mesh_MetaData), NewProp_Mesh_MetaData) };
const UECodeGen_Private::FStructPropertyParams UHT_STATICS::NewProp_MinedItem = { "MinedItem", nullptr, (EPropertyFlags)0x0010000000010015, UECodeGen_Private::EPropertyGenFlags::Struct, nullptr, nullptr, 1, STRUCT_OFFSET(UBuildingDataAsset, MinedItem), Z_Construct_UScriptStruct_FGameplayTag, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_MinedItem_MetaData), NewProp_MinedItem_MetaData) }; // 63c9638e64e309ea70a1c1e4688171f6669f0b1b
const UECodeGen_Private::FIntPropertyParams UHT_STATICS::NewProp_MinedPerCycle = { "MinedPerCycle", nullptr, (EPropertyFlags)0x0010000000010015, UECodeGen_Private::EPropertyGenFlags::Int, nullptr, nullptr, 1, STRUCT_OFFSET(UBuildingDataAsset, MinedPerCycle), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_MinedPerCycle_MetaData), NewProp_MinedPerCycle_MetaData) };
const UECodeGen_Private::FFloatPropertyParams UHT_STATICS::NewProp_MineInterval = { "MineInterval", nullptr, (EPropertyFlags)0x0010000000010015, UECodeGen_Private::EPropertyGenFlags::Float, nullptr, nullptr, 1, STRUCT_OFFSET(UBuildingDataAsset, MineInterval), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_MineInterval_MetaData), NewProp_MineInterval_MetaData) };
const UECodeGen_Private::FObjectPropertyParams UHT_STATICS::NewProp_Recipes_Inner = { "Recipes", nullptr, (EPropertyFlags)0x0104000000000000, UECodeGen_Private::EPropertyGenFlags::Object | UECodeGen_Private::EPropertyGenFlags::ObjectPtr, nullptr, nullptr, 1, 0, Z_Construct_UClass_URecipeDataAsset, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FArrayPropertyParams UHT_STATICS::NewProp_Recipes = { "Recipes", nullptr, (EPropertyFlags)0x01PHONE-REMOVED015, UECodeGen_Private::EPropertyGenFlags::Array, nullptr, nullptr, 1, STRUCT_OFFSET(UBuildingDataAsset, Recipes), EArrayPropertyFlags::None, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_Recipes_MetaData), NewProp_Recipes_MetaData) };
const UECodeGen_Private::FBoolPropertyParams UHT_STATICS::NewProp_bAutoAssignFirstRecipe = { "bAutoAssignFirstRecipe", nullptr, (EPropertyFlags)0x0010000000010015, UECodeGen_Private::EPropertyGenFlags::Bool, nullptr, nullptr, 1, sizeof(uint8), sizeof(UBuildingDataAsset), &UHT_STATICS::NewProp_bAutoAssignFirstRecipe_SetBit, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_bAutoAssignFirstRecipe_MetaData), NewProp_bAutoAssignFirstRecipe_MetaData) };
const UECodeGen_Private::FBoolPropertyParams UHT_STATICS::NewProp_bIsBelt = { "bIsBelt", nullptr, (EPropertyFlags)0x0010000000010015, UECodeGen_Private::EPropertyGenFlags::Bool, nullptr, nullptr, 1, sizeof(uint8), sizeof(UBuildingDataAsset), &UHT_STATICS::NewProp_bIsBelt_SetBit, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_bIsBelt_MetaData), NewProp_bIsBelt_MetaData) };
const UECodeGen_Private::FBoolPropertyParams UHT_STATICS::NewProp_bIsSplitter = { "bIsSplitter", nullptr, (EPropertyFlags)0x0010000000010015, UECodeGen_Private::EPropertyGenFlags::Bool, nullptr, nullptr, 1, sizeof(uint8), sizeof(UBuildingDataAsset), &UHT_STATICS::NewProp_bIsSplitter_SetBit, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_bIsSplitter_MetaData), NewProp_bIsSplitter_MetaData) };
const UECodeGen_Private::FIntPropertyParams UHT_STATICS::NewProp_BufferCapacityPerItem = { "BufferCapacityPerItem", nullptr, (EPropertyFlags)0x0010000000010015, UECodeGen_Private::EPropertyGenFlags::Int, nullptr, nullptr, 1, STRUCT_OFFSET(UBuildingDataAsset, BufferCapacityPerItem), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_BufferCapacityPerItem_MetaData), NewProp_BufferCapacityPerItem_MetaData) };
const UECodeGen_Private::FPropertyParamsBase* const UHT_STATICS::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_DisplayName,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_BuildingTag,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_ContainerCategory,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_Radius,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_Mesh,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_MinedItem,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_MinedPerCycle,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_MineInterval,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_Recipes_Inner,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_Recipes,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_bAutoAssignFirstRecipe,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_bIsBelt,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_bIsSplitter,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_BufferCapacityPerItem,
};
static_assert(UE_ARRAY_COUNT(UHT_STATICS::PropPointers) < 2048);
// ********** End Class UBuildingDataAsset Property Definitions ************************************
FTypeConstructFunc* UHT_STATICS::DependentSingletons[] = {
	(FTypeConstructFunc*)Z_Construct_UClass_UPrimaryDataAsset,
	(FTypeConstructFunc*)Z_Construct_UPackage__Script_BuildSim,
};
static_assert(UE_ARRAY_COUNT(UHT_STATICS::DependentSingletons) < 16);
const UECodeGen_Private::FClassParams UHT_STATICS::ClassParams = {
	&Z_Construct_UClass_UBuildingDataAsset,
	nullptr,
	&StaticCppClassTypeInfo,
	DependentSingletons,
	nullptr,
	UHT_STATICS::PropPointers,
	nullptr,
	UE_ARRAY_COUNT(DependentSingletons),
	0,
	UE_ARRAY_COUNT(UHT_STATICS::PropPointers),
	0,
	0x000100A0u,
	METADATA_PARAMS(UE_ARRAY_COUNT(UHT_STATICS::Type_MetaData), UHT_STATICS::Type_MetaData)
};
FClassRegistrationInfo Z_Registration_Info_UClass_UBuildingDataAsset;
UClass* Z_Construct_UClass_UBuildingDataAsset(ETypeConstructPhase Phase)
{
	if (Phase == ETypeConstructPhase::Inner)
	{
		using TClass = UBuildingDataAsset;
		if (!Z_Registration_Info_UClass_UBuildingDataAsset.InnerSingleton)
		{
			GetPrivateStaticClassBody(
				TClass::StaticPackage(),
				TEXT("BuildingDataAsset"),
				Z_Registration_Info_UClass_UBuildingDataAsset.InnerSingleton,
				nullptr,
				DataSizeOf<TClass>(),
				alignof(TClass),
				TClass::StaticClassFlags,
				TClass::StaticClassCastFlags(),
				TClass::StaticConfigName(),
				(UClass::ClassConstructorType)InternalConstructor<TClass>,
				(UClass::ClassVTableHelperCtorCallerType)InternalVTableHelperCtorCaller<TClass>,
				UOBJECT_CPPCLASS_STATICFUNCTIONS_FORCLASS(TClass),
				&TClass::Super::StaticClass,
				&TClass::WithinClass::StaticClass
			);
		}
		return Z_Registration_Info_UClass_UBuildingDataAsset.InnerSingleton;
	}
	if (!Z_Registration_Info_UClass_UBuildingDataAsset.OuterSingleton)
	{
		UECodeGen_Private::ConstructUClass(Z_Registration_Info_UClass_UBuildingDataAsset.OuterSingleton, UHT_STATICS::ClassParams);
	}
	return Z_Registration_Info_UClass_UBuildingDataAsset.OuterSingleton;
}
#undef UHT_STATICS
DEFINE_VTABLE_PTR_HELPER_CTOR_NS(, UBuildingDataAsset);
UBuildingDataAsset::~UBuildingDataAsset() {}
// ********** End Class UBuildingDataAsset *********************************************************

// ********** Begin Registration *******************************************************************
#ifdef UHT_STATICS
#error UHT_STATICS already defined
#endif
#define UHT_STATICS Z_CompiledInDeferFile_FID_two_Source_BuildSim_Public_Sim_Data_UBuildingDataAsset_h__Script_BuildSim_Statics
struct UHT_STATICS
{
	static constexpr FClassRegisterCompiledInInfo ClassInfo[] = {
		{ Z_Construct_UClass_UBuildingDataAsset, TEXT("UBuildingDataAsset"), &Z_Registration_Info_UClass_UBuildingDataAsset, CONSTRUCT_RELOAD_VERSION_INFO(FClassReloadVersionInfo, sizeof(UBuildingDataAsset), 3095360848U) },
	};
}; // UHT_STATICS 
static FRegisterCompiledInInfo Z_CompiledInDeferFile_FID_two_Source_BuildSim_Public_Sim_Data_UBuildingDataAsset_h__Script_BuildSim_05523bfc62512bfd27b9672d4cbb8e5e1ae39c5d{
	TEXT("/Script/BuildSim"),
	UHT_STATICS::ClassInfo, UE_ARRAY_COUNT(UHT_STATICS::ClassInfo),
	nullptr, 0,
	nullptr, 0,
	nullptr, 0,
};
#undef UHT_STATICS
// ********** End Registration *********************************************************************
#undef UHT_STRUCT_BASE

PRAGMA_ENABLE_DEPRECATION_WARNINGS
