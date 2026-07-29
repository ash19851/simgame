// Copyright Epic Games, Inc. All Rights Reserved.
/*===========================================================================
	Generated code exported from UnrealHeaderTool.
	DO NOT modify this manually! Edit the corresponding .h files instead!
===========================================================================*/

#include "UObject/GeneratedCppIncludes.h"
#include "Sim/USimContentRegistry.h"
#include "GameplayTagContainer.h"

PRAGMA_DISABLE_DEPRECATION_WARNINGS
static_assert(!UE_WITH_CONSTINIT_UOBJECT, "This generated code can only be compiled with !UE_WITH_CONSTINIT_UOBJECT");
void EmptyLinkFunctionForGeneratedCodeUSimContentRegistry() {}

// ********** Begin Cross Module References ********************************************************
COREUOBJECT_API UClass* Z_Construct_UClass_UObject(ETypeConstructPhase);
GAMEPLAYTAGS_API UScriptStruct* Z_Construct_UScriptStruct_FGameplayTag(ETypeConstructPhase);
// ********** End Cross Module References **********************************************************

// ********** Begin Same Module References *********************************************************
UPackage* Z_Construct_UPackage__Script_BuildSim(ETypeConstructPhase);
BUILDSIM_API UClass* Z_Construct_UClass_USimContentRegistry(ETypeConstructPhase);
BUILDSIM_API UClass* Z_Construct_UClass_UBuildingDataAsset(ETypeConstructPhase);
BUILDSIM_API UClass* Z_Construct_UClass_URecipeDataAsset(ETypeConstructPhase);
BUILDSIM_API UClass* Z_Construct_UClass_USimContentRegistry(ETypeConstructPhase);
// ********** End Same Module References ***********************************************************
#define UHT_STRUCT_BASE(INIT) UE::CodeGen::ConstInit::TCompiledInObjectPtr<const FStructBaseChain>(UE::Private::AsStructBaseChain(INIT))

// ********** Begin Class USimContentRegistry Function RegisterBuilding ****************************
#ifdef UHT_STATICS
#error UHT_STATICS already defined
#endif
#define UHT_STATICS Z_Construct_UFunction_USimContentRegistry_RegisterBuilding_Statics
struct UHT_STATICS
{
	struct SimContentRegistry_eventRegisterBuilding_Parms
	{
		const UBuildingDataAsset* Def;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Type_MetaData[] = {
		{ "Category", "Sim" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Adds a building def. Stored under a strong UPROPERTY reference. */" },
#endif
		{ "ModuleRelativePath", "Public/Sim/USimContentRegistry.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Adds a building def. Stored under a strong UPROPERTY reference." },
#endif
	};
#endif // WITH_METADATA

// ********** Begin Function RegisterBuilding constinit property declarations **********************
	static const UECodeGen_Private::FObjectPropertyParams NewProp_Def;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
// ********** End Function RegisterBuilding constinit property declarations ************************
	static const UECodeGen_Private::FFunctionParams FuncParams;
};

// ********** Begin Function RegisterBuilding Property Definitions *********************************
const UECodeGen_Private::FObjectPropertyParams UHT_STATICS::NewProp_Def = { "Def", nullptr, (EPropertyFlags)0x0010000000000082, UECodeGen_Private::EPropertyGenFlags::Object, nullptr, nullptr, 1, STRUCT_OFFSET(SimContentRegistry_eventRegisterBuilding_Parms, Def), Z_Construct_UClass_UBuildingDataAsset, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FPropertyParamsBase* const UHT_STATICS::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_Def,
};
static_assert(UE_ARRAY_COUNT(UHT_STATICS::PropPointers) < 2048);
// ********** End Function RegisterBuilding Property Definitions ***********************************
const UECodeGen_Private::FFunctionParams UHT_STATICS::FuncParams = { { (FTypeConstructFunc*)Z_Construct_UClass_USimContentRegistry, nullptr, "RegisterBuilding", UHT_STATICS::PropPointers, UE_ARRAY_COUNT(UHT_STATICS::PropPointers), DataSizeOf<UHT_STATICS::SimContentRegistry_eventRegisterBuilding_Parms>(), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x04020401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(UHT_STATICS::Type_MetaData), UHT_STATICS::Type_MetaData)},  };
static_assert(sizeof(UHT_STATICS::SimContentRegistry_eventRegisterBuilding_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_USimContentRegistry_RegisterBuilding(ETypeConstructPhase Phase)
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, UHT_STATICS::FuncParams);
	}
	return ReturnFunction;
}
#undef UHT_STATICS
DEFINE_FUNCTION(USimContentRegistry::execRegisterBuilding)
{
	P_GET_OBJECT(UBuildingDataAsset,Z_Param_Def);
	P_FINISH;
	P_NATIVE_BEGIN;
	P_THIS->RegisterBuilding(Z_Param_Def);
	P_NATIVE_END;
}
// ********** End Class USimContentRegistry Function RegisterBuilding ******************************

// ********** Begin Class USimContentRegistry Function RegisterRecipe ******************************
#ifdef UHT_STATICS
#error UHT_STATICS already defined
#endif
#define UHT_STATICS Z_Construct_UFunction_USimContentRegistry_RegisterRecipe_Statics
struct UHT_STATICS
{
	struct SimContentRegistry_eventRegisterRecipe_Parms
	{
		const URecipeDataAsset* Def;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Type_MetaData[] = {
		{ "Category", "Sim" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Adds a recipe def. */" },
#endif
		{ "ModuleRelativePath", "Public/Sim/USimContentRegistry.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Adds a recipe def." },
#endif
	};
#endif // WITH_METADATA

// ********** Begin Function RegisterRecipe constinit property declarations ************************
	static const UECodeGen_Private::FObjectPropertyParams NewProp_Def;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
// ********** End Function RegisterRecipe constinit property declarations **************************
	static const UECodeGen_Private::FFunctionParams FuncParams;
};

// ********** Begin Function RegisterRecipe Property Definitions ***********************************
const UECodeGen_Private::FObjectPropertyParams UHT_STATICS::NewProp_Def = { "Def", nullptr, (EPropertyFlags)0x0010000000000082, UECodeGen_Private::EPropertyGenFlags::Object, nullptr, nullptr, 1, STRUCT_OFFSET(SimContentRegistry_eventRegisterRecipe_Parms, Def), Z_Construct_UClass_URecipeDataAsset, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FPropertyParamsBase* const UHT_STATICS::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_Def,
};
static_assert(UE_ARRAY_COUNT(UHT_STATICS::PropPointers) < 2048);
// ********** End Function RegisterRecipe Property Definitions *************************************
const UECodeGen_Private::FFunctionParams UHT_STATICS::FuncParams = { { (FTypeConstructFunc*)Z_Construct_UClass_USimContentRegistry, nullptr, "RegisterRecipe", UHT_STATICS::PropPointers, UE_ARRAY_COUNT(UHT_STATICS::PropPointers), DataSizeOf<UHT_STATICS::SimContentRegistry_eventRegisterRecipe_Parms>(), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x04020401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(UHT_STATICS::Type_MetaData), UHT_STATICS::Type_MetaData)},  };
static_assert(sizeof(UHT_STATICS::SimContentRegistry_eventRegisterRecipe_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_USimContentRegistry_RegisterRecipe(ETypeConstructPhase Phase)
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, UHT_STATICS::FuncParams);
	}
	return ReturnFunction;
}
#undef UHT_STATICS
DEFINE_FUNCTION(USimContentRegistry::execRegisterRecipe)
{
	P_GET_OBJECT(URecipeDataAsset,Z_Param_Def);
	P_FINISH;
	P_NATIVE_BEGIN;
	P_THIS->RegisterRecipe(Z_Param_Def);
	P_NATIVE_END;
}
// ********** End Class USimContentRegistry Function RegisterRecipe ********************************

// ********** Begin Class USimContentRegistry ******************************************************
#ifdef UHT_STATICS
#error UHT_STATICS already defined
#endif
#define UHT_STATICS Z_Construct_UClass_USimContentRegistry_Statics
struct UHT_STATICS
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Type_MetaData[] = {
#if !UE_BUILD_SHIPPING
		{ "Comment", "/**\n * Roots synthetic (programmatically-created) DataAssets so the garbage\n * collector cannot collect them.\n *\n * Background: NewObject<UBuildingDataAsset>(GetTransientPackage(), ...) creates\n * a transient UObject with no UPROPERTY strong reference from any root set\n * member. UE's GC only follows UPROPERTY references on UCLASS instances, so a\n * bare TObjectPtr in a .cpp file scope does NOT root the object \xe2\x80\x94 it gets\n * collected at the next GC pass, leaving dangling pointers that crash the sim\n * on the next tick.\n *\n * This singleton solves it by being a UCLASS with UPROPERTY TArray fields.\n * As long as the registry itself is rooted (held by a subsystem / root set),\n * every asset in its arrays is reachable from the root set and survives GC.\n *\n * It is also the natural home for a future \"load all /Game/ DataAssets on\n * startup\" path, replacing the synthetic-def test path with real content.\n */" },
#endif
		{ "IncludePath", "Sim/USimContentRegistry.h" },
		{ "ModuleRelativePath", "Public/Sim/USimContentRegistry.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Roots synthetic (programmatically-created) DataAssets so the garbage\ncollector cannot collect them.\n\nBackground: NewObject<UBuildingDataAsset>(GetTransientPackage(), ...) creates\na transient UObject with no UPROPERTY strong reference from any root set\nmember. UE's GC only follows UPROPERTY references on UCLASS instances, so a\nbare TObjectPtr in a .cpp file scope does NOT root the object \xe2\x80\x94 it gets\ncollected at the next GC pass, leaving dangling pointers that crash the sim\non the next tick.\n\nThis singleton solves it by being a UCLASS with UPROPERTY TArray fields.\nAs long as the registry itself is rooted (held by a subsystem / root set),\nevery asset in its arrays is reachable from the root set and survives GC.\n\nIt is also the natural home for a future \"load all /Game/ DataAssets on\nstartup\" path, replacing the synthetic-def test path with real content." },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_BuildingDefs_MetaData[] = {
		{ "ModuleRelativePath", "Public/Sim/USimContentRegistry.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_RecipeDefs_MetaData[] = {
		{ "ModuleRelativePath", "Public/Sim/USimContentRegistry.h" },
	};
#endif // WITH_METADATA

// ********** Begin Class USimContentRegistry constinit property declarations **********************
	static const UECodeGen_Private::FObjectPropertyParams NewProp_BuildingDefs_ValueProp;
	static const UECodeGen_Private::FStructPropertyParams NewProp_BuildingDefs_Key_KeyProp;
	static const UECodeGen_Private::FMapPropertyParams NewProp_BuildingDefs;
	static const UECodeGen_Private::FObjectPropertyParams NewProp_RecipeDefs_ValueProp;
	static const UECodeGen_Private::FStructPropertyParams NewProp_RecipeDefs_Key_KeyProp;
	static const UECodeGen_Private::FMapPropertyParams NewProp_RecipeDefs;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
// ********** End Class USimContentRegistry constinit property declarations ************************
	static constexpr UE::CodeGen::FClassNativeFunction Funcs[] = {
		{ .NameUTF8 = UTF8TEXT("RegisterBuilding"), .Pointer = &USimContentRegistry::execRegisterBuilding },
		{ .NameUTF8 = UTF8TEXT("RegisterRecipe"), .Pointer = &USimContentRegistry::execRegisterRecipe },
	};
	static FTypeConstructFunc* DependentSingletons[];
	static constexpr FClassFunctionLinkInfo FuncInfo[] = {
		{ &Z_Construct_UFunction_USimContentRegistry_RegisterBuilding, "RegisterBuilding" }, // f945e75680936ee49f8a80dbe6f14b5d2cd8c55c
		{ &Z_Construct_UFunction_USimContentRegistry_RegisterRecipe, "RegisterRecipe" }, // 18caae6ff684b3c7c477cd06a00a93ff28b65a7f
	};
	static_assert(UE_ARRAY_COUNT(FuncInfo) < 2048);
	static constexpr FCppClassTypeInfoStatic StaticCppClassTypeInfo = {
		TCppClassTypeTraits<USimContentRegistry>::IsAbstract,
	};
	static const UECodeGen_Private::FClassParams ClassParams;
}; // struct UHT_STATICS

// ********** Begin Class USimContentRegistry Property Definitions *********************************
const UECodeGen_Private::FObjectPropertyParams UHT_STATICS::NewProp_BuildingDefs_ValueProp = { "BuildingDefs", nullptr, (EPropertyFlags)0x0104000000000000, UECodeGen_Private::EPropertyGenFlags::Object | UECodeGen_Private::EPropertyGenFlags::ObjectPtr, nullptr, nullptr, 1, 1, Z_Construct_UClass_UBuildingDataAsset, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FStructPropertyParams UHT_STATICS::NewProp_BuildingDefs_Key_KeyProp = { "BuildingDefs_Key", nullptr, (EPropertyFlags)0x0100000000000000, UECodeGen_Private::EPropertyGenFlags::Struct, nullptr, nullptr, 1, 0, Z_Construct_UScriptStruct_FGameplayTag, METADATA_PARAMS(0, nullptr) }; // 63c9638e64e309ea70a1c1e4688171f6669f0b1b
const UECodeGen_Private::FMapPropertyParams UHT_STATICS::NewProp_BuildingDefs = { "BuildingDefs", nullptr, (EPropertyFlags)0x0PHONE-REMOVED0000, UECodeGen_Private::EPropertyGenFlags::Map, nullptr, nullptr, 1, STRUCT_OFFSET(USimContentRegistry, BuildingDefs), EMapPropertyFlags::None, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_BuildingDefs_MetaData), NewProp_BuildingDefs_MetaData) }; // 63c9638e64e309ea70a1c1e4688171f6669f0b1b
const UECodeGen_Private::FObjectPropertyParams UHT_STATICS::NewProp_RecipeDefs_ValueProp = { "RecipeDefs", nullptr, (EPropertyFlags)0x0104000000000000, UECodeGen_Private::EPropertyGenFlags::Object | UECodeGen_Private::EPropertyGenFlags::ObjectPtr, nullptr, nullptr, 1, 1, Z_Construct_UClass_URecipeDataAsset, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FStructPropertyParams UHT_STATICS::NewProp_RecipeDefs_Key_KeyProp = { "RecipeDefs_Key", nullptr, (EPropertyFlags)0x0100000000000000, UECodeGen_Private::EPropertyGenFlags::Struct, nullptr, nullptr, 1, 0, Z_Construct_UScriptStruct_FGameplayTag, METADATA_PARAMS(0, nullptr) }; // 63c9638e64e309ea70a1c1e4688171f6669f0b1b
const UECodeGen_Private::FMapPropertyParams UHT_STATICS::NewProp_RecipeDefs = { "RecipeDefs", nullptr, (EPropertyFlags)0x0PHONE-REMOVED0000, UECodeGen_Private::EPropertyGenFlags::Map, nullptr, nullptr, 1, STRUCT_OFFSET(USimContentRegistry, RecipeDefs), EMapPropertyFlags::None, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_RecipeDefs_MetaData), NewProp_RecipeDefs_MetaData) }; // 63c9638e64e309ea70a1c1e4688171f6669f0b1b
const UECodeGen_Private::FPropertyParamsBase* const UHT_STATICS::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_BuildingDefs_ValueProp,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_BuildingDefs_Key_KeyProp,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_BuildingDefs,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_RecipeDefs_ValueProp,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_RecipeDefs_Key_KeyProp,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_RecipeDefs,
};
static_assert(UE_ARRAY_COUNT(UHT_STATICS::PropPointers) < 2048);
// ********** End Class USimContentRegistry Property Definitions ***********************************
FTypeConstructFunc* UHT_STATICS::DependentSingletons[] = {
	(FTypeConstructFunc*)Z_Construct_UClass_UObject,
	(FTypeConstructFunc*)Z_Construct_UPackage__Script_BuildSim,
};
static_assert(UE_ARRAY_COUNT(UHT_STATICS::DependentSingletons) < 16);
const UECodeGen_Private::FClassParams UHT_STATICS::ClassParams = {
	&Z_Construct_UClass_USimContentRegistry,
	nullptr,
	&StaticCppClassTypeInfo,
	DependentSingletons,
	FuncInfo,
	UHT_STATICS::PropPointers,
	nullptr,
	UE_ARRAY_COUNT(DependentSingletons),
	UE_ARRAY_COUNT(FuncInfo),
	UE_ARRAY_COUNT(UHT_STATICS::PropPointers),
	0,
	0x000000A0u,
	METADATA_PARAMS(UE_ARRAY_COUNT(UHT_STATICS::Type_MetaData), UHT_STATICS::Type_MetaData)
};
static void USimContentRegistry_StaticRegisterNativesUSimContentRegistry()
{
	UClass* Class = USimContentRegistry::StaticClass();
	FNativeFunctionRegistrar::RegisterFunctions(Class, 		MakeConstArrayView(UHT_STATICS::Funcs));
}
FClassRegistrationInfo Z_Registration_Info_UClass_USimContentRegistry;
UClass* Z_Construct_UClass_USimContentRegistry(ETypeConstructPhase Phase)
{
	if (Phase == ETypeConstructPhase::Inner)
	{
		using TClass = USimContentRegistry;
		if (!Z_Registration_Info_UClass_USimContentRegistry.InnerSingleton)
		{
			GetPrivateStaticClassBody(
				TClass::StaticPackage(),
				TEXT("SimContentRegistry"),
				Z_Registration_Info_UClass_USimContentRegistry.InnerSingleton,
				USimContentRegistry_StaticRegisterNativesUSimContentRegistry,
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
		return Z_Registration_Info_UClass_USimContentRegistry.InnerSingleton;
	}
	if (!Z_Registration_Info_UClass_USimContentRegistry.OuterSingleton)
	{
		UECodeGen_Private::ConstructUClass(Z_Registration_Info_UClass_USimContentRegistry.OuterSingleton, UHT_STATICS::ClassParams);
	}
	return Z_Registration_Info_UClass_USimContentRegistry.OuterSingleton;
}
#undef UHT_STATICS
USimContentRegistry::USimContentRegistry(const FObjectInitializer& ObjectInitializer) : Super(ObjectInitializer) {}
DEFINE_VTABLE_PTR_HELPER_CTOR_NS(, USimContentRegistry);
USimContentRegistry::~USimContentRegistry() {}
// ********** End Class USimContentRegistry ********************************************************

// ********** Begin Registration *******************************************************************
#ifdef UHT_STATICS
#error UHT_STATICS already defined
#endif
#define UHT_STATICS Z_CompiledInDeferFile_FID_two_Source_BuildSim_Public_Sim_USimContentRegistry_h__Script_BuildSim_Statics
struct UHT_STATICS
{
	static constexpr FClassRegisterCompiledInInfo ClassInfo[] = {
		{ Z_Construct_UClass_USimContentRegistry, TEXT("USimContentRegistry"), &Z_Registration_Info_UClass_USimContentRegistry, CONSTRUCT_RELOAD_VERSION_INFO(FClassReloadVersionInfo, sizeof(USimContentRegistry), 3356621492U) },
	};
}; // UHT_STATICS 
static FRegisterCompiledInInfo Z_CompiledInDeferFile_FID_two_Source_BuildSim_Public_Sim_USimContentRegistry_h__Script_BuildSim_64b178f48967f1269cfd7ada0948d35a46391930{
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
