// Copyright Epic Games, Inc. All Rights Reserved.
/*===========================================================================
	Generated code exported from UnrealHeaderTool.
	DO NOT modify this manually! Edit the corresponding .h files instead!
===========================================================================*/

#include "UObject/GeneratedCppIncludes.h"
#include "Sim/SimTypes.h"
#include "GameplayTagContainer.h"

PRAGMA_DISABLE_DEPRECATION_WARNINGS
static_assert(!UE_WITH_CONSTINIT_UOBJECT, "This generated code can only be compiled with !UE_WITH_CONSTINIT_UOBJECT");
void EmptyLinkFunctionForGeneratedCodeSimTypes() {}

// ********** Begin Cross Module References ********************************************************
COREUOBJECT_API UScriptStruct* Z_Construct_UScriptStruct_FVector2D(ETypeConstructPhase);
GAMEPLAYTAGS_API UScriptStruct* Z_Construct_UScriptStruct_FGameplayTag(ETypeConstructPhase);
// ********** End Cross Module References **********************************************************

// ********** Begin Same Module References *********************************************************
UPackage* Z_Construct_UPackage__Script_BuildSim(ETypeConstructPhase);
BUILDSIM_API UScriptStruct* Z_Construct_UScriptStruct_FBeltItemSave(ETypeConstructPhase);
BUILDSIM_API UScriptStruct* Z_Construct_UScriptStruct_FBeltSaveData(ETypeConstructPhase);
BUILDSIM_API UScriptStruct* Z_Construct_UScriptStruct_FBuildingSaveData(ETypeConstructPhase);
BUILDSIM_API UEnum* Z_Construct_UEnum_BuildSim_ESplitterMode(ETypeConstructPhase);
BUILDSIM_API UEnum* Z_Construct_UEnum_BuildSim_ESplitterStrategy(ETypeConstructPhase);
BUILDSIM_API UScriptStruct* Z_Construct_UScriptStruct_FItemStack(ETypeConstructPhase);
BUILDSIM_API UScriptStruct* Z_Construct_UScriptStruct_FLink(ETypeConstructPhase);
// ********** End Same Module References ***********************************************************
#define UHT_STRUCT_BASE(INIT) UE::CodeGen::ConstInit::TCompiledInObjectPtr<const FStructBaseChain>(UE::Private::AsStructBaseChain(INIT))

// ********** Begin Enum ESplitterMode *************************************************************
#ifdef UHT_STATICS
#error UHT_STATICS already defined
#endif
#define UHT_STATICS Z_Construct_UEnum_BuildSim_ESplitterMode_Statics
template<> BUILDSIM_NON_ATTRIBUTED_API UEnum* StaticEnum<ESplitterMode>()
{
	return Z_Construct_UEnum_BuildSim_ESplitterMode(ETypeConstructPhase::Outer);
}
struct UHT_STATICS
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Type_MetaData[] = {
		{ "BlueprintType", "true" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Splitter routing mode. Merger is the same building run in reverse. */" },
#endif
		{ "Merger.DisplayName", "Merger (N in -> 1 out)" },
		{ "Merger.Name", "ESplitterMode::Merger" },
		{ "ModuleRelativePath", "Public/Sim/SimTypes.h" },
		{ "Splitter.DisplayName", "Splitter (1 in -> N out)" },
		{ "Splitter.Name", "ESplitterMode::Splitter" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Splitter routing mode. Merger is the same building run in reverse." },
#endif
	};
#endif // WITH_METADATA
	static constexpr UECodeGen_Private::FEnumeratorParam Enumerators[] = {
		{ "ESplitterMode::Splitter", (int64)ESplitterMode::Splitter },
		{ "ESplitterMode::Merger", (int64)ESplitterMode::Merger },
	};
	static const UECodeGen_Private::FEnumParams EnumParams;
}; // struct UHT_STATICS 
const UECodeGen_Private::FEnumParams UHT_STATICS::EnumParams = {
	(FTypeConstructFunc*)Z_Construct_UPackage__Script_BuildSim,
	nullptr,
	"ESplitterMode",
	"ESplitterMode",
	UHT_STATICS::Enumerators,
	RF_Public|RF_Transient|RF_MarkAsNative,
	UE_ARRAY_COUNT(UHT_STATICS::Enumerators),
	EEnumFlags::None,
	(uint8)UEnum::ECppForm::EnumClass,
	(uint8)UEnum::EUnderlyingType::uint8,
	METADATA_PARAMS(UE_ARRAY_COUNT(UHT_STATICS::Type_MetaData), UHT_STATICS::Type_MetaData)
};
static FEnumRegistrationInfo ZRIE_ESplitterMode;
UEnum* Z_Construct_UEnum_BuildSim_ESplitterMode(ETypeConstructPhase Phase)
{
	if (Phase == ETypeConstructPhase::Outer)
	{
		if (!ZRIE_ESplitterMode.OuterSingleton)
		{
			ZRIE_ESplitterMode.OuterSingleton = GetStaticEnum(Z_Construct_UEnum_BuildSim_ESplitterMode, (UObject*)Z_Construct_UPackage__Script_BuildSim(ETypeConstructPhase::Outer), TEXT("ESplitterMode"));
		}
		return ZRIE_ESplitterMode.OuterSingleton;
	}
	if (!ZRIE_ESplitterMode.InnerSingleton)
	{
		UECodeGen_Private::ConstructUEnum(ZRIE_ESplitterMode.InnerSingleton, UHT_STATICS::EnumParams);
	}
	return ZRIE_ESplitterMode.InnerSingleton;
}
#undef UHT_STATICS
// ********** End Enum ESplitterMode ***************************************************************

// ********** Begin Enum ESplitterStrategy *********************************************************
#ifdef UHT_STATICS
#error UHT_STATICS already defined
#endif
#define UHT_STATICS Z_Construct_UEnum_BuildSim_ESplitterStrategy_Statics
template<> BUILDSIM_NON_ATTRIBUTED_API UEnum* StaticEnum<ESplitterStrategy>()
{
	return Z_Construct_UEnum_BuildSim_ESplitterStrategy(ETypeConstructPhase::Outer);
}
struct UHT_STATICS
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Type_MetaData[] = {
		{ "BlueprintType", "true" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** How a Splitter picks among its outputs. Merger currently always uses\n *  priority-by-link-order (first link wins). */" },
#endif
		{ "Filter.Comment", "/** Per-output item-tag whitelist; items go to whichever matching output has room. */" },
		{ "Filter.DisplayName", "Filter" },
		{ "Filter.Name", "ESplitterStrategy::Filter" },
		{ "Filter.ToolTip", "Per-output item-tag whitelist; items go to whichever matching output has room." },
		{ "ModuleRelativePath", "Public/Sim/SimTypes.h" },
		{ "Priority.Comment", "/** Earlier links get items first; later links only get items when earlier ones are full. */" },
		{ "Priority.DisplayName", "Priority" },
		{ "Priority.Name", "ESplitterStrategy::Priority" },
		{ "Priority.ToolTip", "Earlier links get items first; later links only get items when earlier ones are full." },
		{ "RoundRobin.Comment", "/** Output links take turns in order (A,B,A,B,...). */" },
		{ "RoundRobin.DisplayName", "Round Robin" },
		{ "RoundRobin.Name", "ESplitterStrategy::RoundRobin" },
		{ "RoundRobin.ToolTip", "Output links take turns in order (A,B,A,B,...)." },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "How a Splitter picks among its outputs. Merger currently always uses\npriority-by-link-order (first link wins)." },
#endif
	};
#endif // WITH_METADATA
	static constexpr UECodeGen_Private::FEnumeratorParam Enumerators[] = {
		{ "ESplitterStrategy::RoundRobin", (int64)ESplitterStrategy::RoundRobin },
		{ "ESplitterStrategy::Priority", (int64)ESplitterStrategy::Priority },
		{ "ESplitterStrategy::Filter", (int64)ESplitterStrategy::Filter },
	};
	static const UECodeGen_Private::FEnumParams EnumParams;
}; // struct UHT_STATICS 
const UECodeGen_Private::FEnumParams UHT_STATICS::EnumParams = {
	(FTypeConstructFunc*)Z_Construct_UPackage__Script_BuildSim,
	nullptr,
	"ESplitterStrategy",
	"ESplitterStrategy",
	UHT_STATICS::Enumerators,
	RF_Public|RF_Transient|RF_MarkAsNative,
	UE_ARRAY_COUNT(UHT_STATICS::Enumerators),
	EEnumFlags::None,
	(uint8)UEnum::ECppForm::EnumClass,
	(uint8)UEnum::EUnderlyingType::uint8,
	METADATA_PARAMS(UE_ARRAY_COUNT(UHT_STATICS::Type_MetaData), UHT_STATICS::Type_MetaData)
};
static FEnumRegistrationInfo ZRIE_ESplitterStrategy;
UEnum* Z_Construct_UEnum_BuildSim_ESplitterStrategy(ETypeConstructPhase Phase)
{
	if (Phase == ETypeConstructPhase::Outer)
	{
		if (!ZRIE_ESplitterStrategy.OuterSingleton)
		{
			ZRIE_ESplitterStrategy.OuterSingleton = GetStaticEnum(Z_Construct_UEnum_BuildSim_ESplitterStrategy, (UObject*)Z_Construct_UPackage__Script_BuildSim(ETypeConstructPhase::Outer), TEXT("ESplitterStrategy"));
		}
		return ZRIE_ESplitterStrategy.OuterSingleton;
	}
	if (!ZRIE_ESplitterStrategy.InnerSingleton)
	{
		UECodeGen_Private::ConstructUEnum(ZRIE_ESplitterStrategy.InnerSingleton, UHT_STATICS::EnumParams);
	}
	return ZRIE_ESplitterStrategy.InnerSingleton;
}
#undef UHT_STATICS
// ********** End Enum ESplitterStrategy ***********************************************************

// ********** Begin ScriptStruct FItemStack ********************************************************
#ifdef UHT_STATICS
#error UHT_STATICS already defined
#endif
#define UHT_STATICS Z_Construct_UScriptStruct_FItemStack_Statics
struct UHT_STATICS
{
	static inline consteval int32 GetStructSize() { return DataSizeOf<FItemStack>(); }
	static inline consteval int16 GetStructAlignment() { return alignof(FItemStack); }
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Type_MetaData[] = {
		{ "BlueprintType", "true" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** A stack of a single item type, used by recipes and buffers. */" },
#endif
		{ "ModuleRelativePath", "Public/Sim/SimTypes.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "A stack of a single item type, used by recipes and buffers." },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_Item_MetaData[] = {
		{ "Category", "Sim" },
		{ "ModuleRelativePath", "Public/Sim/SimTypes.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_Count_MetaData[] = {
		{ "Category", "Sim" },
		{ "ClampMin", "0" },
		{ "ModuleRelativePath", "Public/Sim/SimTypes.h" },
	};
#endif // WITH_METADATA

// ********** Begin ScriptStruct FItemStack constinit property declarations ************************
	static const UECodeGen_Private::FStructPropertyParams NewProp_Item;
	static const UECodeGen_Private::FIntPropertyParams NewProp_Count;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
// ********** End ScriptStruct FItemStack constinit property declarations **************************
	static void* NewStructOps()
	{
		return (UScriptStruct::ICppStructOps*)new UScriptStruct::TCppStructOps<FItemStack>();
	}
	static const UECodeGen_Private::FStructParams StructParams;
}; // struct UHT_STATICS

// ********** Begin ScriptStruct FItemStack Property Definitions ***********************************
const UECodeGen_Private::FStructPropertyParams UHT_STATICS::NewProp_Item = { "Item", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Struct, nullptr, nullptr, 1, STRUCT_OFFSET(FItemStack, Item), Z_Construct_UScriptStruct_FGameplayTag, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_Item_MetaData), NewProp_Item_MetaData) }; // 63c9638e64e309ea70a1c1e4688171f6669f0b1b
const UECodeGen_Private::FIntPropertyParams UHT_STATICS::NewProp_Count = { "Count", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Int, nullptr, nullptr, 1, STRUCT_OFFSET(FItemStack, Count), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_Count_MetaData), NewProp_Count_MetaData) };
const UECodeGen_Private::FPropertyParamsBase* const UHT_STATICS::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_Item,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_Count,
};
static_assert(UE_ARRAY_COUNT(UHT_STATICS::PropPointers) < 2048);
// ********** End ScriptStruct FItemStack Property Definitions *************************************
const UECodeGen_Private::FStructParams UHT_STATICS::StructParams = {
	(FTypeConstructFunc*)Z_Construct_UPackage__Script_BuildSim,
	nullptr,
	&NewStructOps,
	"ItemStack",
	UHT_STATICS::PropPointers,
	UE_ARRAY_COUNT(UHT_STATICS::PropPointers),
	DataSizeOf<FItemStack>(),
	alignof(FItemStack),
	RF_Public|RF_Transient|RF_MarkAsNative,
	EStructFlags(0x00000001),
	METADATA_PARAMS(UE_ARRAY_COUNT(UHT_STATICS::Type_MetaData), UHT_STATICS::Type_MetaData)
};
static FStructRegistrationInfo Z_Registration_Info_UScriptStruct_FItemStack;
UScriptStruct* Z_Construct_UScriptStruct_FItemStack(ETypeConstructPhase Phase)
{
	if (Phase == ETypeConstructPhase::Outer)
	{
		if (!Z_Registration_Info_UScriptStruct_FItemStack.OuterSingleton)
		{
			Z_Registration_Info_UScriptStruct_FItemStack.OuterSingleton = GetStaticStruct(Z_Construct_UScriptStruct_FItemStack, (UObject*)Z_Construct_UPackage__Script_BuildSim(ETypeConstructPhase::Outer), TEXT("ItemStack"));
		}
		return Z_Registration_Info_UScriptStruct_FItemStack.OuterSingleton;
	}
	if (!Z_Registration_Info_UScriptStruct_FItemStack.InnerSingleton)
	{
		UECodeGen_Private::ConstructUScriptStruct(Z_Registration_Info_UScriptStruct_FItemStack.InnerSingleton, UHT_STATICS::StructParams);
	}
	return CastChecked<UScriptStruct>(Z_Registration_Info_UScriptStruct_FItemStack.InnerSingleton);
}
#undef UHT_STATICS
// ********** End ScriptStruct FItemStack **********************************************************

// ********** Begin ScriptStruct FLink *************************************************************
#ifdef UHT_STATICS
#error UHT_STATICS already defined
#endif
#define UHT_STATICS Z_Construct_UScriptStruct_FLink_Statics
struct UHT_STATICS
{
	static inline consteval int32 GetStructSize() { return DataSizeOf<FLink>(); }
	static inline consteval int16 GetStructAlignment() { return alignof(FLink); }
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Type_MetaData[] = {
		{ "BlueprintType", "true" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** A directed connection (belt) between two buildings. */" },
#endif
		{ "ModuleRelativePath", "Public/Sim/SimTypes.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "A directed connection (belt) between two buildings." },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_From_MetaData[] = {
		{ "Category", "Sim" },
		{ "ModuleRelativePath", "Public/Sim/SimTypes.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_To_MetaData[] = {
		{ "Category", "Sim" },
		{ "ModuleRelativePath", "Public/Sim/SimTypes.h" },
	};
#endif // WITH_METADATA

// ********** Begin ScriptStruct FLink constinit property declarations *****************************
	static const UECodeGen_Private::FIntPropertyParams NewProp_From;
	static const UECodeGen_Private::FIntPropertyParams NewProp_To;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
// ********** End ScriptStruct FLink constinit property declarations *******************************
	static void* NewStructOps()
	{
		return (UScriptStruct::ICppStructOps*)new UScriptStruct::TCppStructOps<FLink>();
	}
	static const UECodeGen_Private::FStructParams StructParams;
}; // struct UHT_STATICS

// ********** Begin ScriptStruct FLink Property Definitions ****************************************
const UECodeGen_Private::FIntPropertyParams UHT_STATICS::NewProp_From = { "From", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Int, nullptr, nullptr, 1, STRUCT_OFFSET(FLink, From), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_From_MetaData), NewProp_From_MetaData) };
const UECodeGen_Private::FIntPropertyParams UHT_STATICS::NewProp_To = { "To", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Int, nullptr, nullptr, 1, STRUCT_OFFSET(FLink, To), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_To_MetaData), NewProp_To_MetaData) };
const UECodeGen_Private::FPropertyParamsBase* const UHT_STATICS::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_From,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_To,
};
static_assert(UE_ARRAY_COUNT(UHT_STATICS::PropPointers) < 2048);
// ********** End ScriptStruct FLink Property Definitions ******************************************
const UECodeGen_Private::FStructParams UHT_STATICS::StructParams = {
	(FTypeConstructFunc*)Z_Construct_UPackage__Script_BuildSim,
	nullptr,
	&NewStructOps,
	"Link",
	UHT_STATICS::PropPointers,
	UE_ARRAY_COUNT(UHT_STATICS::PropPointers),
	DataSizeOf<FLink>(),
	alignof(FLink),
	RF_Public|RF_Transient|RF_MarkAsNative,
	EStructFlags(0x00000001),
	METADATA_PARAMS(UE_ARRAY_COUNT(UHT_STATICS::Type_MetaData), UHT_STATICS::Type_MetaData)
};
static FStructRegistrationInfo Z_Registration_Info_UScriptStruct_FLink;
UScriptStruct* Z_Construct_UScriptStruct_FLink(ETypeConstructPhase Phase)
{
	if (Phase == ETypeConstructPhase::Outer)
	{
		if (!Z_Registration_Info_UScriptStruct_FLink.OuterSingleton)
		{
			Z_Registration_Info_UScriptStruct_FLink.OuterSingleton = GetStaticStruct(Z_Construct_UScriptStruct_FLink, (UObject*)Z_Construct_UPackage__Script_BuildSim(ETypeConstructPhase::Outer), TEXT("Link"));
		}
		return Z_Registration_Info_UScriptStruct_FLink.OuterSingleton;
	}
	if (!Z_Registration_Info_UScriptStruct_FLink.InnerSingleton)
	{
		UECodeGen_Private::ConstructUScriptStruct(Z_Registration_Info_UScriptStruct_FLink.InnerSingleton, UHT_STATICS::StructParams);
	}
	return CastChecked<UScriptStruct>(Z_Registration_Info_UScriptStruct_FLink.InnerSingleton);
}
#undef UHT_STATICS
// ********** End ScriptStruct FLink ***************************************************************

// ********** Begin ScriptStruct FBuildingSaveData *************************************************
#ifdef UHT_STATICS
#error UHT_STATICS already defined
#endif
#define UHT_STATICS Z_Construct_UScriptStruct_FBuildingSaveData_Statics
struct UHT_STATICS
{
	static inline consteval int32 GetStructSize() { return DataSizeOf<FBuildingSaveData>(); }
	static inline consteval int16 GetStructAlignment() { return alignof(FBuildingSaveData); }
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Type_MetaData[] = {
		{ "BlueprintType", "true" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Savable snapshot of a building. */" },
#endif
		{ "ModuleRelativePath", "Public/Sim/SimTypes.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Savable snapshot of a building." },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_Type_MetaData[] = {
		{ "ModuleRelativePath", "Public/Sim/SimTypes.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_RecipeId_MetaData[] = {
		{ "ModuleRelativePath", "Public/Sim/SimTypes.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_Position_MetaData[] = {
		{ "ModuleRelativePath", "Public/Sim/SimTypes.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_Rotation_MetaData[] = {
		{ "ModuleRelativePath", "Public/Sim/SimTypes.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_Progress_MetaData[] = {
		{ "ModuleRelativePath", "Public/Sim/SimTypes.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_bCrafting_MetaData[] = {
		{ "ModuleRelativePath", "Public/Sim/SimTypes.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_Buffer_MetaData[] = {
		{ "ModuleRelativePath", "Public/Sim/SimTypes.h" },
	};
#endif // WITH_METADATA

// ********** Begin ScriptStruct FBuildingSaveData constinit property declarations *****************
	static const UECodeGen_Private::FStructPropertyParams NewProp_Type;
	static const UECodeGen_Private::FIntPropertyParams NewProp_RecipeId;
	static const UECodeGen_Private::FStructPropertyParams NewProp_Position;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_Rotation;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_Progress;
	static void NewProp_bCrafting_SetBit(void* Obj)
	{
		((FBuildingSaveData*)Obj)->bCrafting = 1;
	}
	static const UECodeGen_Private::FBoolPropertyParams NewProp_bCrafting;
	static const UECodeGen_Private::FIntPropertyParams NewProp_Buffer_ValueProp;
	static const UECodeGen_Private::FStructPropertyParams NewProp_Buffer_Key_KeyProp;
	static const UECodeGen_Private::FMapPropertyParams NewProp_Buffer;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
// ********** End ScriptStruct FBuildingSaveData constinit property declarations *******************
	static void* NewStructOps()
	{
		return (UScriptStruct::ICppStructOps*)new UScriptStruct::TCppStructOps<FBuildingSaveData>();
	}
	static const UECodeGen_Private::FStructParams StructParams;
}; // struct UHT_STATICS

// ********** Begin ScriptStruct FBuildingSaveData Property Definitions ****************************
const UECodeGen_Private::FStructPropertyParams UHT_STATICS::NewProp_Type = { "Type", nullptr, (EPropertyFlags)0x0010000001000000, UECodeGen_Private::EPropertyGenFlags::Struct, nullptr, nullptr, 1, STRUCT_OFFSET(FBuildingSaveData, Type), Z_Construct_UScriptStruct_FGameplayTag, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_Type_MetaData), NewProp_Type_MetaData) }; // 63c9638e64e309ea70a1c1e4688171f6669f0b1b
const UECodeGen_Private::FIntPropertyParams UHT_STATICS::NewProp_RecipeId = { "RecipeId", nullptr, (EPropertyFlags)0x0010000001000000, UECodeGen_Private::EPropertyGenFlags::Int, nullptr, nullptr, 1, STRUCT_OFFSET(FBuildingSaveData, RecipeId), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_RecipeId_MetaData), NewProp_RecipeId_MetaData) };
const UECodeGen_Private::FStructPropertyParams UHT_STATICS::NewProp_Position = { "Position", nullptr, (EPropertyFlags)0x0010000001000000, UECodeGen_Private::EPropertyGenFlags::Struct, nullptr, nullptr, 1, STRUCT_OFFSET(FBuildingSaveData, Position), Z_Construct_UScriptStruct_FVector2D, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_Position_MetaData), NewProp_Position_MetaData) };
const UECodeGen_Private::FFloatPropertyParams UHT_STATICS::NewProp_Rotation = { "Rotation", nullptr, (EPropertyFlags)0x0010000001000000, UECodeGen_Private::EPropertyGenFlags::Float, nullptr, nullptr, 1, STRUCT_OFFSET(FBuildingSaveData, Rotation), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_Rotation_MetaData), NewProp_Rotation_MetaData) };
const UECodeGen_Private::FFloatPropertyParams UHT_STATICS::NewProp_Progress = { "Progress", nullptr, (EPropertyFlags)0x0010000001000000, UECodeGen_Private::EPropertyGenFlags::Float, nullptr, nullptr, 1, STRUCT_OFFSET(FBuildingSaveData, Progress), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_Progress_MetaData), NewProp_Progress_MetaData) };
const UECodeGen_Private::FBoolPropertyParams UHT_STATICS::NewProp_bCrafting = { "bCrafting", nullptr, (EPropertyFlags)0x0010000001000000, UECodeGen_Private::EPropertyGenFlags::Bool | UECodeGen_Private::EPropertyGenFlags::NativeBool, nullptr, nullptr, 1, sizeof(bool), sizeof(FBuildingSaveData), &UHT_STATICS::NewProp_bCrafting_SetBit, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_bCrafting_MetaData), NewProp_bCrafting_MetaData) };
const UECodeGen_Private::FIntPropertyParams UHT_STATICS::NewProp_Buffer_ValueProp = { "Buffer", nullptr, (EPropertyFlags)0x0000000000000000, UECodeGen_Private::EPropertyGenFlags::Int, nullptr, nullptr, 1, 1, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FStructPropertyParams UHT_STATICS::NewProp_Buffer_Key_KeyProp = { "Buffer_Key", nullptr, (EPropertyFlags)0x0000000000000000, UECodeGen_Private::EPropertyGenFlags::Struct, nullptr, nullptr, 1, 0, Z_Construct_UScriptStruct_FGameplayTag, METADATA_PARAMS(0, nullptr) }; // 63c9638e64e309ea70a1c1e4688171f6669f0b1b
const UECodeGen_Private::FMapPropertyParams UHT_STATICS::NewProp_Buffer = { "Buffer", nullptr, (EPropertyFlags)0x0010000001000000, UECodeGen_Private::EPropertyGenFlags::Map, nullptr, nullptr, 1, STRUCT_OFFSET(FBuildingSaveData, Buffer), EMapPropertyFlags::None, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_Buffer_MetaData), NewProp_Buffer_MetaData) }; // 63c9638e64e309ea70a1c1e4688171f6669f0b1b
const UECodeGen_Private::FPropertyParamsBase* const UHT_STATICS::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_Type,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_RecipeId,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_Position,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_Rotation,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_Progress,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_bCrafting,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_Buffer_ValueProp,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_Buffer_Key_KeyProp,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_Buffer,
};
static_assert(UE_ARRAY_COUNT(UHT_STATICS::PropPointers) < 2048);
// ********** End ScriptStruct FBuildingSaveData Property Definitions ******************************
const UECodeGen_Private::FStructParams UHT_STATICS::StructParams = {
	(FTypeConstructFunc*)Z_Construct_UPackage__Script_BuildSim,
	nullptr,
	&NewStructOps,
	"BuildingSaveData",
	UHT_STATICS::PropPointers,
	UE_ARRAY_COUNT(UHT_STATICS::PropPointers),
	DataSizeOf<FBuildingSaveData>(),
	alignof(FBuildingSaveData),
	RF_Public|RF_Transient|RF_MarkAsNative,
	EStructFlags(0x00000001),
	METADATA_PARAMS(UE_ARRAY_COUNT(UHT_STATICS::Type_MetaData), UHT_STATICS::Type_MetaData)
};
static FStructRegistrationInfo Z_Registration_Info_UScriptStruct_FBuildingSaveData;
UScriptStruct* Z_Construct_UScriptStruct_FBuildingSaveData(ETypeConstructPhase Phase)
{
	if (Phase == ETypeConstructPhase::Outer)
	{
		if (!Z_Registration_Info_UScriptStruct_FBuildingSaveData.OuterSingleton)
		{
			Z_Registration_Info_UScriptStruct_FBuildingSaveData.OuterSingleton = GetStaticStruct(Z_Construct_UScriptStruct_FBuildingSaveData, (UObject*)Z_Construct_UPackage__Script_BuildSim(ETypeConstructPhase::Outer), TEXT("BuildingSaveData"));
		}
		return Z_Registration_Info_UScriptStruct_FBuildingSaveData.OuterSingleton;
	}
	if (!Z_Registration_Info_UScriptStruct_FBuildingSaveData.InnerSingleton)
	{
		UECodeGen_Private::ConstructUScriptStruct(Z_Registration_Info_UScriptStruct_FBuildingSaveData.InnerSingleton, UHT_STATICS::StructParams);
	}
	return CastChecked<UScriptStruct>(Z_Registration_Info_UScriptStruct_FBuildingSaveData.InnerSingleton);
}
#undef UHT_STATICS
// ********** End ScriptStruct FBuildingSaveData ***************************************************

// ********** Begin ScriptStruct FBeltItemSave *****************************************************
#ifdef UHT_STATICS
#error UHT_STATICS already defined
#endif
#define UHT_STATICS Z_Construct_UScriptStruct_FBeltItemSave_Statics
struct UHT_STATICS
{
	static inline consteval int32 GetStructSize() { return DataSizeOf<FBeltItemSave>(); }
	static inline consteval int16 GetStructAlignment() { return alignof(FBeltItemSave); }
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Type_MetaData[] = {
		{ "BlueprintType", "true" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Savable form of FBeltItem. */" },
#endif
		{ "ModuleRelativePath", "Public/Sim/SimTypes.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Savable form of FBeltItem." },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_Item_MetaData[] = {
		{ "ModuleRelativePath", "Public/Sim/SimTypes.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_Distance_MetaData[] = {
		{ "ModuleRelativePath", "Public/Sim/SimTypes.h" },
	};
#endif // WITH_METADATA

// ********** Begin ScriptStruct FBeltItemSave constinit property declarations *********************
	static const UECodeGen_Private::FStructPropertyParams NewProp_Item;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_Distance;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
// ********** End ScriptStruct FBeltItemSave constinit property declarations ***********************
	static void* NewStructOps()
	{
		return (UScriptStruct::ICppStructOps*)new UScriptStruct::TCppStructOps<FBeltItemSave>();
	}
	static const UECodeGen_Private::FStructParams StructParams;
}; // struct UHT_STATICS

// ********** Begin ScriptStruct FBeltItemSave Property Definitions ********************************
const UECodeGen_Private::FStructPropertyParams UHT_STATICS::NewProp_Item = { "Item", nullptr, (EPropertyFlags)0x0010000001000000, UECodeGen_Private::EPropertyGenFlags::Struct, nullptr, nullptr, 1, STRUCT_OFFSET(FBeltItemSave, Item), Z_Construct_UScriptStruct_FGameplayTag, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_Item_MetaData), NewProp_Item_MetaData) }; // 63c9638e64e309ea70a1c1e4688171f6669f0b1b
const UECodeGen_Private::FFloatPropertyParams UHT_STATICS::NewProp_Distance = { "Distance", nullptr, (EPropertyFlags)0x0010000001000000, UECodeGen_Private::EPropertyGenFlags::Float, nullptr, nullptr, 1, STRUCT_OFFSET(FBeltItemSave, Distance), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_Distance_MetaData), NewProp_Distance_MetaData) };
const UECodeGen_Private::FPropertyParamsBase* const UHT_STATICS::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_Item,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_Distance,
};
static_assert(UE_ARRAY_COUNT(UHT_STATICS::PropPointers) < 2048);
// ********** End ScriptStruct FBeltItemSave Property Definitions **********************************
const UECodeGen_Private::FStructParams UHT_STATICS::StructParams = {
	(FTypeConstructFunc*)Z_Construct_UPackage__Script_BuildSim,
	nullptr,
	&NewStructOps,
	"BeltItemSave",
	UHT_STATICS::PropPointers,
	UE_ARRAY_COUNT(UHT_STATICS::PropPointers),
	DataSizeOf<FBeltItemSave>(),
	alignof(FBeltItemSave),
	RF_Public|RF_Transient|RF_MarkAsNative,
	EStructFlags(0x00000001),
	METADATA_PARAMS(UE_ARRAY_COUNT(UHT_STATICS::Type_MetaData), UHT_STATICS::Type_MetaData)
};
static FStructRegistrationInfo Z_Registration_Info_UScriptStruct_FBeltItemSave;
UScriptStruct* Z_Construct_UScriptStruct_FBeltItemSave(ETypeConstructPhase Phase)
{
	if (Phase == ETypeConstructPhase::Outer)
	{
		if (!Z_Registration_Info_UScriptStruct_FBeltItemSave.OuterSingleton)
		{
			Z_Registration_Info_UScriptStruct_FBeltItemSave.OuterSingleton = GetStaticStruct(Z_Construct_UScriptStruct_FBeltItemSave, (UObject*)Z_Construct_UPackage__Script_BuildSim(ETypeConstructPhase::Outer), TEXT("BeltItemSave"));
		}
		return Z_Registration_Info_UScriptStruct_FBeltItemSave.OuterSingleton;
	}
	if (!Z_Registration_Info_UScriptStruct_FBeltItemSave.InnerSingleton)
	{
		UECodeGen_Private::ConstructUScriptStruct(Z_Registration_Info_UScriptStruct_FBeltItemSave.InnerSingleton, UHT_STATICS::StructParams);
	}
	return CastChecked<UScriptStruct>(Z_Registration_Info_UScriptStruct_FBeltItemSave.InnerSingleton);
}
#undef UHT_STATICS
// ********** End ScriptStruct FBeltItemSave *******************************************************

// ********** Begin ScriptStruct FBeltSaveData *****************************************************
#ifdef UHT_STATICS
#error UHT_STATICS already defined
#endif
#define UHT_STATICS Z_Construct_UScriptStruct_FBeltSaveData_Statics
struct UHT_STATICS
{
	static inline consteval int32 GetStructSize() { return DataSizeOf<FBeltSaveData>(); }
	static inline consteval int16 GetStructAlignment() { return alignof(FBeltSaveData); }
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Type_MetaData[] = {
		{ "BlueprintType", "true" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Savable snapshot of a belt. */" },
#endif
		{ "ModuleRelativePath", "Public/Sim/SimTypes.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Savable snapshot of a belt." },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_BeltId_MetaData[] = {
		{ "ModuleRelativePath", "Public/Sim/SimTypes.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_Length_MetaData[] = {
		{ "ModuleRelativePath", "Public/Sim/SimTypes.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_Speed_MetaData[] = {
		{ "ModuleRelativePath", "Public/Sim/SimTypes.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_ItemSize_MetaData[] = {
		{ "ModuleRelativePath", "Public/Sim/SimTypes.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_Items_MetaData[] = {
		{ "ModuleRelativePath", "Public/Sim/SimTypes.h" },
	};
#endif // WITH_METADATA

// ********** Begin ScriptStruct FBeltSaveData constinit property declarations *********************
	static const UECodeGen_Private::FIntPropertyParams NewProp_BeltId;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_Length;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_Speed;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_ItemSize;
	static const UECodeGen_Private::FStructPropertyParams NewProp_Items_Inner;
	static const UECodeGen_Private::FArrayPropertyParams NewProp_Items;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
// ********** End ScriptStruct FBeltSaveData constinit property declarations ***********************
	static void* NewStructOps()
	{
		return (UScriptStruct::ICppStructOps*)new UScriptStruct::TCppStructOps<FBeltSaveData>();
	}
	static const UECodeGen_Private::FStructParams StructParams;
}; // struct UHT_STATICS

// ********** Begin ScriptStruct FBeltSaveData Property Definitions ********************************
const UECodeGen_Private::FIntPropertyParams UHT_STATICS::NewProp_BeltId = { "BeltId", nullptr, (EPropertyFlags)0x0010000001000000, UECodeGen_Private::EPropertyGenFlags::Int, nullptr, nullptr, 1, STRUCT_OFFSET(FBeltSaveData, BeltId), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_BeltId_MetaData), NewProp_BeltId_MetaData) };
const UECodeGen_Private::FFloatPropertyParams UHT_STATICS::NewProp_Length = { "Length", nullptr, (EPropertyFlags)0x0010000001000000, UECodeGen_Private::EPropertyGenFlags::Float, nullptr, nullptr, 1, STRUCT_OFFSET(FBeltSaveData, Length), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_Length_MetaData), NewProp_Length_MetaData) };
const UECodeGen_Private::FFloatPropertyParams UHT_STATICS::NewProp_Speed = { "Speed", nullptr, (EPropertyFlags)0x0010000001000000, UECodeGen_Private::EPropertyGenFlags::Float, nullptr, nullptr, 1, STRUCT_OFFSET(FBeltSaveData, Speed), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_Speed_MetaData), NewProp_Speed_MetaData) };
const UECodeGen_Private::FFloatPropertyParams UHT_STATICS::NewProp_ItemSize = { "ItemSize", nullptr, (EPropertyFlags)0x0010000001000000, UECodeGen_Private::EPropertyGenFlags::Float, nullptr, nullptr, 1, STRUCT_OFFSET(FBeltSaveData, ItemSize), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_ItemSize_MetaData), NewProp_ItemSize_MetaData) };
const UECodeGen_Private::FStructPropertyParams UHT_STATICS::NewProp_Items_Inner = { "Items", nullptr, (EPropertyFlags)0x0000000000000000, UECodeGen_Private::EPropertyGenFlags::Struct, nullptr, nullptr, 1, 0, Z_Construct_UScriptStruct_FBeltItemSave, METADATA_PARAMS(0, nullptr) }; // 7604985ad8062bff7220e5b86814f3a03cec4633
const UECodeGen_Private::FArrayPropertyParams UHT_STATICS::NewProp_Items = { "Items", nullptr, (EPropertyFlags)0x0010000001000000, UECodeGen_Private::EPropertyGenFlags::Array, nullptr, nullptr, 1, STRUCT_OFFSET(FBeltSaveData, Items), EArrayPropertyFlags::None, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_Items_MetaData), NewProp_Items_MetaData) }; // 7604985ad8062bff7220e5b86814f3a03cec4633
const UECodeGen_Private::FPropertyParamsBase* const UHT_STATICS::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_BeltId,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_Length,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_Speed,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_ItemSize,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_Items_Inner,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_Items,
};
static_assert(UE_ARRAY_COUNT(UHT_STATICS::PropPointers) < 2048);
// ********** End ScriptStruct FBeltSaveData Property Definitions **********************************
const UECodeGen_Private::FStructParams UHT_STATICS::StructParams = {
	(FTypeConstructFunc*)Z_Construct_UPackage__Script_BuildSim,
	nullptr,
	&NewStructOps,
	"BeltSaveData",
	UHT_STATICS::PropPointers,
	UE_ARRAY_COUNT(UHT_STATICS::PropPointers),
	DataSizeOf<FBeltSaveData>(),
	alignof(FBeltSaveData),
	RF_Public|RF_Transient|RF_MarkAsNative,
	EStructFlags(0x00000001),
	METADATA_PARAMS(UE_ARRAY_COUNT(UHT_STATICS::Type_MetaData), UHT_STATICS::Type_MetaData)
};
static FStructRegistrationInfo Z_Registration_Info_UScriptStruct_FBeltSaveData;
UScriptStruct* Z_Construct_UScriptStruct_FBeltSaveData(ETypeConstructPhase Phase)
{
	if (Phase == ETypeConstructPhase::Outer)
	{
		if (!Z_Registration_Info_UScriptStruct_FBeltSaveData.OuterSingleton)
		{
			Z_Registration_Info_UScriptStruct_FBeltSaveData.OuterSingleton = GetStaticStruct(Z_Construct_UScriptStruct_FBeltSaveData, (UObject*)Z_Construct_UPackage__Script_BuildSim(ETypeConstructPhase::Outer), TEXT("BeltSaveData"));
		}
		return Z_Registration_Info_UScriptStruct_FBeltSaveData.OuterSingleton;
	}
	if (!Z_Registration_Info_UScriptStruct_FBeltSaveData.InnerSingleton)
	{
		UECodeGen_Private::ConstructUScriptStruct(Z_Registration_Info_UScriptStruct_FBeltSaveData.InnerSingleton, UHT_STATICS::StructParams);
	}
	return CastChecked<UScriptStruct>(Z_Registration_Info_UScriptStruct_FBeltSaveData.InnerSingleton);
}
#undef UHT_STATICS
// ********** End ScriptStruct FBeltSaveData *******************************************************

// ********** Begin Registration *******************************************************************
#ifdef UHT_STATICS
#error UHT_STATICS already defined
#endif
#define UHT_STATICS Z_CompiledInDeferFile_FID_two_Source_BuildSim_Public_Sim_SimTypes_h__Script_BuildSim_Statics
struct UHT_STATICS
{
	static constexpr FEnumRegisterCompiledInInfo EnumInfo[] = {
		{ Z_Construct_UEnum_BuildSim_ESplitterMode, TEXT("ESplitterMode"), &ZRIE_ESplitterMode, CONSTRUCT_RELOAD_VERSION_INFO(FEnumReloadVersionInfo, 3864207826U) },
		{ Z_Construct_UEnum_BuildSim_ESplitterStrategy, TEXT("ESplitterStrategy"), &ZRIE_ESplitterStrategy, CONSTRUCT_RELOAD_VERSION_INFO(FEnumReloadVersionInfo, 205049602U) },
	};
	static constexpr FStructRegisterCompiledInInfo ScriptStructInfo[] = {
		{ Z_Construct_UScriptStruct_FItemStack, Z_Construct_UScriptStruct_FItemStack_Statics::NewStructOps, TEXT("ItemStack"),&Z_Registration_Info_UScriptStruct_FItemStack, CONSTRUCT_RELOAD_VERSION_INFO(FStructReloadVersionInfo, sizeof(FItemStack), 1098740075U) },
		{ Z_Construct_UScriptStruct_FLink, Z_Construct_UScriptStruct_FLink_Statics::NewStructOps, TEXT("Link"),&Z_Registration_Info_UScriptStruct_FLink, CONSTRUCT_RELOAD_VERSION_INFO(FStructReloadVersionInfo, sizeof(FLink), 642957281U) },
		{ Z_Construct_UScriptStruct_FBuildingSaveData, Z_Construct_UScriptStruct_FBuildingSaveData_Statics::NewStructOps, TEXT("BuildingSaveData"),&Z_Registration_Info_UScriptStruct_FBuildingSaveData, CONSTRUCT_RELOAD_VERSION_INFO(FStructReloadVersionInfo, sizeof(FBuildingSaveData), 839959738U) },
		{ Z_Construct_UScriptStruct_FBeltItemSave, Z_Construct_UScriptStruct_FBeltItemSave_Statics::NewStructOps, TEXT("BeltItemSave"),&Z_Registration_Info_UScriptStruct_FBeltItemSave, CONSTRUCT_RELOAD_VERSION_INFO(FStructReloadVersionInfo, sizeof(FBeltItemSave), 1980012634U) },
		{ Z_Construct_UScriptStruct_FBeltSaveData, Z_Construct_UScriptStruct_FBeltSaveData_Statics::NewStructOps, TEXT("BeltSaveData"),&Z_Registration_Info_UScriptStruct_FBeltSaveData, CONSTRUCT_RELOAD_VERSION_INFO(FStructReloadVersionInfo, sizeof(FBeltSaveData), 1087984078U) },
	};
}; // UHT_STATICS 
static FRegisterCompiledInInfo Z_CompiledInDeferFile_FID_two_Source_BuildSim_Public_Sim_SimTypes_h__Script_BuildSim_b0eefc5c0518ca3e29c2f8fa9284710a5bc992bb{
	TEXT("/Script/BuildSim"),
	nullptr, 0,
	UHT_STATICS::ScriptStructInfo, UE_ARRAY_COUNT(UHT_STATICS::ScriptStructInfo),
	UHT_STATICS::EnumInfo, UE_ARRAY_COUNT(UHT_STATICS::EnumInfo),
	nullptr, 0,
};
#undef UHT_STATICS
// ********** End Registration *********************************************************************
#undef UHT_STRUCT_BASE

PRAGMA_ENABLE_DEPRECATION_WARNINGS
