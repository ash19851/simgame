// Copyright Epic Games, Inc. All Rights Reserved.
/*===========================================================================
	Generated code exported from UnrealHeaderTool.
	DO NOT modify this manually! Edit the corresponding .h files instead!
===========================================================================*/

#include "UObject/GeneratedCppIncludes.h"
#include "Sim/Data/URecipeDataAsset.h"
#include "GameplayTagContainer.h"
#include "Sim/SimTypes.h"

PRAGMA_DISABLE_DEPRECATION_WARNINGS
static_assert(!UE_WITH_CONSTINIT_UOBJECT, "This generated code can only be compiled with !UE_WITH_CONSTINIT_UOBJECT");
void EmptyLinkFunctionForGeneratedCodeURecipeDataAsset() {}

// ********** Begin Cross Module References ********************************************************
ENGINE_API UClass* Z_Construct_UClass_UPrimaryDataAsset(ETypeConstructPhase);
GAMEPLAYTAGS_API UScriptStruct* Z_Construct_UScriptStruct_FGameplayTag(ETypeConstructPhase);
// ********** End Cross Module References **********************************************************

// ********** Begin Same Module References *********************************************************
UPackage* Z_Construct_UPackage__Script_BuildSim(ETypeConstructPhase);
BUILDSIM_API UScriptStruct* Z_Construct_UScriptStruct_FItemStack(ETypeConstructPhase);
BUILDSIM_API UClass* Z_Construct_UClass_URecipeDataAsset(ETypeConstructPhase);
BUILDSIM_API UScriptStruct* Z_Construct_UScriptStruct_FRecipeOutput(ETypeConstructPhase);
BUILDSIM_API UClass* Z_Construct_UClass_URecipeDataAsset(ETypeConstructPhase);
// ********** End Same Module References ***********************************************************
#define UHT_STRUCT_BASE(INIT) UE::CodeGen::ConstInit::TCompiledInObjectPtr<const FStructBaseChain>(UE::Private::AsStructBaseChain(INIT))

// ********** Begin ScriptStruct FRecipeOutput *****************************************************
#ifdef UHT_STATICS
#error UHT_STATICS already defined
#endif
#define UHT_STATICS Z_Construct_UScriptStruct_FRecipeOutput_Statics
struct UHT_STATICS
{
	static inline consteval int32 GetStructSize() { return DataSizeOf<FRecipeOutput>(); }
	static inline consteval int16 GetStructAlignment() { return alignof(FRecipeOutput); }
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Type_MetaData[] = {
		{ "BlueprintType", "true" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** A single craft result plus the tag that identifies the recipe. */" },
#endif
		{ "ModuleRelativePath", "Public/Sim/Data/URecipeDataAsset.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "A single craft result plus the tag that identifies the recipe." },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_Item_MetaData[] = {
		{ "Category", "Recipe" },
		{ "ModuleRelativePath", "Public/Sim/Data/URecipeDataAsset.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_Count_MetaData[] = {
		{ "Category", "Recipe" },
		{ "ClampMin", "1" },
		{ "ModuleRelativePath", "Public/Sim/Data/URecipeDataAsset.h" },
	};
#endif // WITH_METADATA

// ********** Begin ScriptStruct FRecipeOutput constinit property declarations *********************
	static const UECodeGen_Private::FStructPropertyParams NewProp_Item;
	static const UECodeGen_Private::FIntPropertyParams NewProp_Count;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
// ********** End ScriptStruct FRecipeOutput constinit property declarations ***********************
	static void* NewStructOps()
	{
		return (UScriptStruct::ICppStructOps*)new UScriptStruct::TCppStructOps<FRecipeOutput>();
	}
	static const UECodeGen_Private::FStructParams StructParams;
}; // struct UHT_STATICS

// ********** Begin ScriptStruct FRecipeOutput Property Definitions ********************************
const UECodeGen_Private::FStructPropertyParams UHT_STATICS::NewProp_Item = { "Item", nullptr, (EPropertyFlags)0x0010000000000015, UECodeGen_Private::EPropertyGenFlags::Struct, nullptr, nullptr, 1, STRUCT_OFFSET(FRecipeOutput, Item), Z_Construct_UScriptStruct_FGameplayTag, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_Item_MetaData), NewProp_Item_MetaData) }; // 63c9638e64e309ea70a1c1e4688171f6669f0b1b
const UECodeGen_Private::FIntPropertyParams UHT_STATICS::NewProp_Count = { "Count", nullptr, (EPropertyFlags)0x0010000000000015, UECodeGen_Private::EPropertyGenFlags::Int, nullptr, nullptr, 1, STRUCT_OFFSET(FRecipeOutput, Count), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_Count_MetaData), NewProp_Count_MetaData) };
const UECodeGen_Private::FPropertyParamsBase* const UHT_STATICS::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_Item,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_Count,
};
static_assert(UE_ARRAY_COUNT(UHT_STATICS::PropPointers) < 2048);
// ********** End ScriptStruct FRecipeOutput Property Definitions **********************************
const UECodeGen_Private::FStructParams UHT_STATICS::StructParams = {
	(FTypeConstructFunc*)Z_Construct_UPackage__Script_BuildSim,
	nullptr,
	&NewStructOps,
	"RecipeOutput",
	UHT_STATICS::PropPointers,
	UE_ARRAY_COUNT(UHT_STATICS::PropPointers),
	DataSizeOf<FRecipeOutput>(),
	alignof(FRecipeOutput),
	RF_Public|RF_Transient|RF_MarkAsNative,
	EStructFlags(0x00000001),
	METADATA_PARAMS(UE_ARRAY_COUNT(UHT_STATICS::Type_MetaData), UHT_STATICS::Type_MetaData)
};
static FStructRegistrationInfo Z_Registration_Info_UScriptStruct_FRecipeOutput;
UScriptStruct* Z_Construct_UScriptStruct_FRecipeOutput(ETypeConstructPhase Phase)
{
	if (Phase == ETypeConstructPhase::Outer)
	{
		if (!Z_Registration_Info_UScriptStruct_FRecipeOutput.OuterSingleton)
		{
			Z_Registration_Info_UScriptStruct_FRecipeOutput.OuterSingleton = GetStaticStruct(Z_Construct_UScriptStruct_FRecipeOutput, (UObject*)Z_Construct_UPackage__Script_BuildSim(ETypeConstructPhase::Outer), TEXT("RecipeOutput"));
		}
		return Z_Registration_Info_UScriptStruct_FRecipeOutput.OuterSingleton;
	}
	if (!Z_Registration_Info_UScriptStruct_FRecipeOutput.InnerSingleton)
	{
		UECodeGen_Private::ConstructUScriptStruct(Z_Registration_Info_UScriptStruct_FRecipeOutput.InnerSingleton, UHT_STATICS::StructParams);
	}
	return CastChecked<UScriptStruct>(Z_Registration_Info_UScriptStruct_FRecipeOutput.InnerSingleton);
}
#undef UHT_STATICS
// ********** End ScriptStruct FRecipeOutput *******************************************************

// ********** Begin Class URecipeDataAsset *********************************************************
#ifdef UHT_STATICS
#error UHT_STATICS already defined
#endif
#define UHT_STATICS Z_Construct_UClass_URecipeDataAsset_Statics
struct UHT_STATICS
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Type_MetaData[] = {
		{ "BlueprintType", "true" },
		{ "Category", "Sim" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/**\n * A production recipe consumed by factory-type buildings.\n * Duration is in sim-seconds (independent of render fps), which is what keeps\n * the simulation deterministic across pause/speed-up.\n */" },
#endif
		{ "IncludePath", "Sim/Data/URecipeDataAsset.h" },
		{ "ModuleRelativePath", "Public/Sim/Data/URecipeDataAsset.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "A production recipe consumed by factory-type buildings.\nDuration is in sim-seconds (independent of render fps), which is what keeps\nthe simulation deterministic across pause/speed-up." },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_RecipeTag_MetaData[] = {
		{ "Categories", "Recipe" },
		{ "Category", "Recipe" },
		{ "ModuleRelativePath", "Public/Sim/Data/URecipeDataAsset.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_DisplayName_MetaData[] = {
		{ "Category", "Recipe" },
		{ "ModuleRelativePath", "Public/Sim/Data/URecipeDataAsset.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_Inputs_MetaData[] = {
		{ "Category", "Recipe" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Required inputs consumed each cycle. */" },
#endif
		{ "ModuleRelativePath", "Public/Sim/Data/URecipeDataAsset.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Required inputs consumed each cycle." },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_Outputs_MetaData[] = {
		{ "Category", "Recipe" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Produced outputs each cycle. */" },
#endif
		{ "ModuleRelativePath", "Public/Sim/Data/URecipeDataAsset.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Produced outputs each cycle." },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_Duration_MetaData[] = {
		{ "Category", "Recipe" },
		{ "ClampMin", "0.01" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Cycle length in sim-seconds. */" },
#endif
		{ "ModuleRelativePath", "Public/Sim/Data/URecipeDataAsset.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Cycle length in sim-seconds." },
#endif
	};
#endif // WITH_METADATA

// ********** Begin Class URecipeDataAsset constinit property declarations *************************
	static const UECodeGen_Private::FStructPropertyParams NewProp_RecipeTag;
	static const UECodeGen_Private::FTextPropertyParams NewProp_DisplayName;
	static const UECodeGen_Private::FStructPropertyParams NewProp_Inputs_Inner;
	static const UECodeGen_Private::FArrayPropertyParams NewProp_Inputs;
	static const UECodeGen_Private::FStructPropertyParams NewProp_Outputs_Inner;
	static const UECodeGen_Private::FArrayPropertyParams NewProp_Outputs;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_Duration;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
// ********** End Class URecipeDataAsset constinit property declarations ***************************
	static FTypeConstructFunc* DependentSingletons[];
	static constexpr FCppClassTypeInfoStatic StaticCppClassTypeInfo = {
		TCppClassTypeTraits<URecipeDataAsset>::IsAbstract,
	};
	static const UECodeGen_Private::FClassParams ClassParams;
}; // struct UHT_STATICS

// ********** Begin Class URecipeDataAsset Property Definitions ************************************
const UECodeGen_Private::FStructPropertyParams UHT_STATICS::NewProp_RecipeTag = { "RecipeTag", nullptr, (EPropertyFlags)0x0010000000010015, UECodeGen_Private::EPropertyGenFlags::Struct, nullptr, nullptr, 1, STRUCT_OFFSET(URecipeDataAsset, RecipeTag), Z_Construct_UScriptStruct_FGameplayTag, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_RecipeTag_MetaData), NewProp_RecipeTag_MetaData) }; // 63c9638e64e309ea70a1c1e4688171f6669f0b1b
const UECodeGen_Private::FTextPropertyParams UHT_STATICS::NewProp_DisplayName = { "DisplayName", nullptr, (EPropertyFlags)0x0010000000010015, UECodeGen_Private::EPropertyGenFlags::Text, nullptr, nullptr, 1, STRUCT_OFFSET(URecipeDataAsset, DisplayName), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_DisplayName_MetaData), NewProp_DisplayName_MetaData) };
const UECodeGen_Private::FStructPropertyParams UHT_STATICS::NewProp_Inputs_Inner = { "Inputs", nullptr, (EPropertyFlags)0x0000000000000000, UECodeGen_Private::EPropertyGenFlags::Struct, nullptr, nullptr, 1, 0, Z_Construct_UScriptStruct_FItemStack, METADATA_PARAMS(0, nullptr) }; // 417d716bd77b8c6362d3c48e587a70e5169fe1ea
const UECodeGen_Private::FArrayPropertyParams UHT_STATICS::NewProp_Inputs = { "Inputs", nullptr, (EPropertyFlags)0x0010000000010015, UECodeGen_Private::EPropertyGenFlags::Array, nullptr, nullptr, 1, STRUCT_OFFSET(URecipeDataAsset, Inputs), EArrayPropertyFlags::None, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_Inputs_MetaData), NewProp_Inputs_MetaData) }; // 417d716bd77b8c6362d3c48e587a70e5169fe1ea
const UECodeGen_Private::FStructPropertyParams UHT_STATICS::NewProp_Outputs_Inner = { "Outputs", nullptr, (EPropertyFlags)0x0000000000000000, UECodeGen_Private::EPropertyGenFlags::Struct, nullptr, nullptr, 1, 0, Z_Construct_UScriptStruct_FRecipeOutput, METADATA_PARAMS(0, nullptr) }; // c3c00c54442f063304bc5d23430e052e5edbd426
const UECodeGen_Private::FArrayPropertyParams UHT_STATICS::NewProp_Outputs = { "Outputs", nullptr, (EPropertyFlags)0x0010000000010015, UECodeGen_Private::EPropertyGenFlags::Array, nullptr, nullptr, 1, STRUCT_OFFSET(URecipeDataAsset, Outputs), EArrayPropertyFlags::None, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_Outputs_MetaData), NewProp_Outputs_MetaData) }; // c3c00c54442f063304bc5d23430e052e5edbd426
const UECodeGen_Private::FFloatPropertyParams UHT_STATICS::NewProp_Duration = { "Duration", nullptr, (EPropertyFlags)0x0010000000010015, UECodeGen_Private::EPropertyGenFlags::Float, nullptr, nullptr, 1, STRUCT_OFFSET(URecipeDataAsset, Duration), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_Duration_MetaData), NewProp_Duration_MetaData) };
const UECodeGen_Private::FPropertyParamsBase* const UHT_STATICS::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_RecipeTag,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_DisplayName,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_Inputs_Inner,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_Inputs,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_Outputs_Inner,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_Outputs,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_Duration,
};
static_assert(UE_ARRAY_COUNT(UHT_STATICS::PropPointers) < 2048);
// ********** End Class URecipeDataAsset Property Definitions **************************************
FTypeConstructFunc* UHT_STATICS::DependentSingletons[] = {
	(FTypeConstructFunc*)Z_Construct_UClass_UPrimaryDataAsset,
	(FTypeConstructFunc*)Z_Construct_UPackage__Script_BuildSim,
};
static_assert(UE_ARRAY_COUNT(UHT_STATICS::DependentSingletons) < 16);
const UECodeGen_Private::FClassParams UHT_STATICS::ClassParams = {
	&Z_Construct_UClass_URecipeDataAsset,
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
FClassRegistrationInfo Z_Registration_Info_UClass_URecipeDataAsset;
UClass* Z_Construct_UClass_URecipeDataAsset(ETypeConstructPhase Phase)
{
	if (Phase == ETypeConstructPhase::Inner)
	{
		using TClass = URecipeDataAsset;
		if (!Z_Registration_Info_UClass_URecipeDataAsset.InnerSingleton)
		{
			GetPrivateStaticClassBody(
				TClass::StaticPackage(),
				TEXT("RecipeDataAsset"),
				Z_Registration_Info_UClass_URecipeDataAsset.InnerSingleton,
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
		return Z_Registration_Info_UClass_URecipeDataAsset.InnerSingleton;
	}
	if (!Z_Registration_Info_UClass_URecipeDataAsset.OuterSingleton)
	{
		UECodeGen_Private::ConstructUClass(Z_Registration_Info_UClass_URecipeDataAsset.OuterSingleton, UHT_STATICS::ClassParams);
	}
	return Z_Registration_Info_UClass_URecipeDataAsset.OuterSingleton;
}
#undef UHT_STATICS
DEFINE_VTABLE_PTR_HELPER_CTOR_NS(, URecipeDataAsset);
URecipeDataAsset::~URecipeDataAsset() {}
// ********** End Class URecipeDataAsset ***********************************************************

// ********** Begin Registration *******************************************************************
#ifdef UHT_STATICS
#error UHT_STATICS already defined
#endif
#define UHT_STATICS Z_CompiledInDeferFile_FID_two_Source_BuildSim_Public_Sim_Data_URecipeDataAsset_h__Script_BuildSim_Statics
struct UHT_STATICS
{
	static constexpr FStructRegisterCompiledInInfo ScriptStructInfo[] = {
		{ Z_Construct_UScriptStruct_FRecipeOutput, Z_Construct_UScriptStruct_FRecipeOutput_Statics::NewStructOps, TEXT("RecipeOutput"),&Z_Registration_Info_UScriptStruct_FRecipeOutput, CONSTRUCT_RELOAD_VERSION_INFO(FStructReloadVersionInfo, sizeof(FRecipeOutput), 3284143188U) },
	};
	static constexpr FClassRegisterCompiledInInfo ClassInfo[] = {
		{ Z_Construct_UClass_URecipeDataAsset, TEXT("URecipeDataAsset"), &Z_Registration_Info_UClass_URecipeDataAsset, CONSTRUCT_RELOAD_VERSION_INFO(FClassReloadVersionInfo, sizeof(URecipeDataAsset), 2670848356U) },
	};
}; // UHT_STATICS 
static FRegisterCompiledInInfo Z_CompiledInDeferFile_FID_two_Source_BuildSim_Public_Sim_Data_URecipeDataAsset_h__Script_BuildSim_9a322eb05dbd5b639866952de490e74a887ea48c{
	TEXT("/Script/BuildSim"),
	UHT_STATICS::ClassInfo, UE_ARRAY_COUNT(UHT_STATICS::ClassInfo),
	UHT_STATICS::ScriptStructInfo, UE_ARRAY_COUNT(UHT_STATICS::ScriptStructInfo),
	nullptr, 0,
	nullptr, 0,
};
#undef UHT_STATICS
// ********** End Registration *********************************************************************
#undef UHT_STRUCT_BASE

PRAGMA_ENABLE_DEPRECATION_WARNINGS
