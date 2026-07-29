// Copyright Epic Games, Inc. All Rights Reserved.
/*===========================================================================
	Generated code exported from UnrealHeaderTool.
	DO NOT modify this manually! Edit the corresponding .h files instead!
===========================================================================*/

#include "UObject/GeneratedCppIncludes.h"
#include "Sim/UBuildingSubsystem.h"
#include "Engine/GameInstance.h"
#include "GameplayTagContainer.h"

PRAGMA_DISABLE_DEPRECATION_WARNINGS
static_assert(!UE_WITH_CONSTINIT_UOBJECT, "This generated code can only be compiled with !UE_WITH_CONSTINIT_UOBJECT");
void EmptyLinkFunctionForGeneratedCodeUBuildingSubsystem() {}

// ********** Begin Cross Module References ********************************************************
COREUOBJECT_API UScriptStruct* Z_Construct_UScriptStruct_FVector2D(ETypeConstructPhase);
ENGINE_API UClass* Z_Construct_UClass_UGameInstanceSubsystem(ETypeConstructPhase);
GAMEPLAYTAGS_API UScriptStruct* Z_Construct_UScriptStruct_FGameplayTag(ETypeConstructPhase);
// ********** End Cross Module References **********************************************************

// ********** Begin Same Module References *********************************************************
UPackage* Z_Construct_UPackage__Script_BuildSim(ETypeConstructPhase);
BUILDSIM_API UClass* Z_Construct_UClass_UBuildingSubsystem(ETypeConstructPhase);
BUILDSIM_API UFunction* Z_Construct_UDelegateFunction_BuildSim_OnBuildingPlaced__DelegateSignature(ETypeConstructPhase);
BUILDSIM_API UFunction* Z_Construct_UDelegateFunction_BuildSim_OnBuildingRemoved__DelegateSignature(ETypeConstructPhase);
BUILDSIM_API UClass* Z_Construct_UClass_UBuildingSubsystem(ETypeConstructPhase);
// ********** End Same Module References ***********************************************************
#define UHT_STRUCT_BASE(INIT) UE::CodeGen::ConstInit::TCompiledInObjectPtr<const FStructBaseChain>(UE::Private::AsStructBaseChain(INIT))

// ********** Begin Delegate FOnBuildingPlaced *****************************************************
#ifdef UHT_STATICS
#error UHT_STATICS already defined
#endif
#define UHT_STATICS Z_Construct_UDelegateFunction_BuildSim_OnBuildingPlaced__DelegateSignature_Statics
struct UHT_STATICS
{
	struct _Script_BuildSim_eventOnBuildingPlaced_Parms
	{
		int32 Id;
		FGameplayTag Type;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Type_MetaData[] = {
		{ "ModuleRelativePath", "Public/Sim/UBuildingSubsystem.h" },
	};
#endif // WITH_METADATA

// ********** Begin Delegate FOnBuildingPlaced constinit property declarations *********************
	static const UECodeGen_Private::FIntPropertyParams NewProp_Id;
	static const UECodeGen_Private::FStructPropertyParams NewProp_Type;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
// ********** End Delegate FOnBuildingPlaced constinit property declarations ***********************
	static const UECodeGen_Private::FDelegateFunctionParams FuncParams;
};

// ********** Begin Delegate FOnBuildingPlaced Property Definitions ********************************
const UECodeGen_Private::FIntPropertyParams UHT_STATICS::NewProp_Id = { "Id", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Int, nullptr, nullptr, 1, STRUCT_OFFSET(_Script_BuildSim_eventOnBuildingPlaced_Parms, Id), METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FStructPropertyParams UHT_STATICS::NewProp_Type = { "Type", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Struct, nullptr, nullptr, 1, STRUCT_OFFSET(_Script_BuildSim_eventOnBuildingPlaced_Parms, Type), Z_Construct_UScriptStruct_FGameplayTag, METADATA_PARAMS(0, nullptr) }; // 63c9638e64e309ea70a1c1e4688171f6669f0b1b
const UECodeGen_Private::FPropertyParamsBase* const UHT_STATICS::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_Id,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_Type,
};
static_assert(UE_ARRAY_COUNT(UHT_STATICS::PropPointers) < 2048);
// ********** End Delegate FOnBuildingPlaced Property Definitions **********************************
const UECodeGen_Private::FDelegateFunctionParams UHT_STATICS::FuncParams = { { (FTypeConstructFunc*)Z_Construct_UPackage__Script_BuildSim, nullptr, "OnBuildingPlaced__DelegateSignature", UHT_STATICS::PropPointers, UE_ARRAY_COUNT(UHT_STATICS::PropPointers), DataSizeOf<UHT_STATICS::_Script_BuildSim_eventOnBuildingPlaced_Parms>(), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x00130000, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(UHT_STATICS::Type_MetaData), UHT_STATICS::Type_MetaData)},  };
static_assert(sizeof(UHT_STATICS::_Script_BuildSim_eventOnBuildingPlaced_Parms) < MAX_uint16);
UFunction* Z_Construct_UDelegateFunction_BuildSim_OnBuildingPlaced__DelegateSignature(ETypeConstructPhase Phase)
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUDelegateFunction(&ReturnFunction, UHT_STATICS::FuncParams);
	}
	return ReturnFunction;
}
#undef UHT_STATICS
// ********** End Delegate FOnBuildingPlaced *******************************************************

// ********** Begin Delegate FOnBuildingRemoved ****************************************************
#ifdef UHT_STATICS
#error UHT_STATICS already defined
#endif
#define UHT_STATICS Z_Construct_UDelegateFunction_BuildSim_OnBuildingRemoved__DelegateSignature_Statics
struct UHT_STATICS
{
	struct _Script_BuildSim_eventOnBuildingRemoved_Parms
	{
		int32 Id;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Type_MetaData[] = {
		{ "ModuleRelativePath", "Public/Sim/UBuildingSubsystem.h" },
	};
#endif // WITH_METADATA

// ********** Begin Delegate FOnBuildingRemoved constinit property declarations ********************
	static const UECodeGen_Private::FIntPropertyParams NewProp_Id;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
// ********** End Delegate FOnBuildingRemoved constinit property declarations **********************
	static const UECodeGen_Private::FDelegateFunctionParams FuncParams;
};

// ********** Begin Delegate FOnBuildingRemoved Property Definitions *******************************
const UECodeGen_Private::FIntPropertyParams UHT_STATICS::NewProp_Id = { "Id", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Int, nullptr, nullptr, 1, STRUCT_OFFSET(_Script_BuildSim_eventOnBuildingRemoved_Parms, Id), METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FPropertyParamsBase* const UHT_STATICS::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_Id,
};
static_assert(UE_ARRAY_COUNT(UHT_STATICS::PropPointers) < 2048);
// ********** End Delegate FOnBuildingRemoved Property Definitions *********************************
const UECodeGen_Private::FDelegateFunctionParams UHT_STATICS::FuncParams = { { (FTypeConstructFunc*)Z_Construct_UPackage__Script_BuildSim, nullptr, "OnBuildingRemoved__DelegateSignature", UHT_STATICS::PropPointers, UE_ARRAY_COUNT(UHT_STATICS::PropPointers), DataSizeOf<UHT_STATICS::_Script_BuildSim_eventOnBuildingRemoved_Parms>(), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x00130000, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(UHT_STATICS::Type_MetaData), UHT_STATICS::Type_MetaData)},  };
static_assert(sizeof(UHT_STATICS::_Script_BuildSim_eventOnBuildingRemoved_Parms) < MAX_uint16);
UFunction* Z_Construct_UDelegateFunction_BuildSim_OnBuildingRemoved__DelegateSignature(ETypeConstructPhase Phase)
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUDelegateFunction(&ReturnFunction, UHT_STATICS::FuncParams);
	}
	return ReturnFunction;
}
#undef UHT_STATICS
// ********** End Delegate FOnBuildingRemoved ******************************************************

// ********** Begin Class UBuildingSubsystem Function Count ****************************************
#ifdef UHT_STATICS
#error UHT_STATICS already defined
#endif
#define UHT_STATICS Z_Construct_UFunction_UBuildingSubsystem_Count_Statics
struct UHT_STATICS
{
	struct BuildingSubsystem_eventCount_Parms
	{
		int32 ReturnValue;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Type_MetaData[] = {
		{ "Category", "Sim" },
		{ "ModuleRelativePath", "Public/Sim/UBuildingSubsystem.h" },
	};
#endif // WITH_METADATA

// ********** Begin Function Count constinit property declarations *********************************
	static const UECodeGen_Private::FIntPropertyParams NewProp_ReturnValue;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
// ********** End Function Count constinit property declarations ***********************************
	static const UECodeGen_Private::FFunctionParams FuncParams;
};

// ********** Begin Function Count Property Definitions ********************************************
const UECodeGen_Private::FIntPropertyParams UHT_STATICS::NewProp_ReturnValue = { "ReturnValue", nullptr, (EPropertyFlags)0x0010000000000580, UECodeGen_Private::EPropertyGenFlags::Int, nullptr, nullptr, 1, STRUCT_OFFSET(BuildingSubsystem_eventCount_Parms, ReturnValue), METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FPropertyParamsBase* const UHT_STATICS::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_ReturnValue,
};
static_assert(UE_ARRAY_COUNT(UHT_STATICS::PropPointers) < 2048);
// ********** End Function Count Property Definitions **********************************************
const UECodeGen_Private::FFunctionParams UHT_STATICS::FuncParams = { { (FTypeConstructFunc*)Z_Construct_UClass_UBuildingSubsystem, nullptr, "Count", UHT_STATICS::PropPointers, UE_ARRAY_COUNT(UHT_STATICS::PropPointers), DataSizeOf<UHT_STATICS::BuildingSubsystem_eventCount_Parms>(), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x54020401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(UHT_STATICS::Type_MetaData), UHT_STATICS::Type_MetaData)},  };
static_assert(sizeof(UHT_STATICS::BuildingSubsystem_eventCount_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_UBuildingSubsystem_Count(ETypeConstructPhase Phase)
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, UHT_STATICS::FuncParams);
	}
	return ReturnFunction;
}
#undef UHT_STATICS
DEFINE_FUNCTION(UBuildingSubsystem::execCount)
{
	P_FINISH;
	P_NATIVE_BEGIN;
	*(int32*)Z_Param__Result=P_THIS->Count();
	P_NATIVE_END;
}
// ********** End Class UBuildingSubsystem Function Count ******************************************

// ********** Begin Class UBuildingSubsystem Function Place ****************************************
#ifdef UHT_STATICS
#error UHT_STATICS already defined
#endif
#define UHT_STATICS Z_Construct_UFunction_UBuildingSubsystem_Place_Statics
struct UHT_STATICS
{
	struct BuildingSubsystem_eventPlace_Parms
	{
		FGameplayTag Type;
		FVector2D Position;
		float Rotation;
		int32 ReturnValue;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Type_MetaData[] = {
		{ "Category", "Sim" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Places a building of the given type at Position. Returns its id. */" },
#endif
		{ "CPP_Default_Rotation", "0.000000" },
		{ "ModuleRelativePath", "Public/Sim/UBuildingSubsystem.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Places a building of the given type at Position. Returns its id." },
#endif
	};
#endif // WITH_METADATA

// ********** Begin Function Place constinit property declarations *********************************
	static const UECodeGen_Private::FStructPropertyParams NewProp_Type;
	static const UECodeGen_Private::FStructPropertyParams NewProp_Position;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_Rotation;
	static const UECodeGen_Private::FIntPropertyParams NewProp_ReturnValue;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
// ********** End Function Place constinit property declarations ***********************************
	static const UECodeGen_Private::FFunctionParams FuncParams;
};

// ********** Begin Function Place Property Definitions ********************************************
const UECodeGen_Private::FStructPropertyParams UHT_STATICS::NewProp_Type = { "Type", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Struct, nullptr, nullptr, 1, STRUCT_OFFSET(BuildingSubsystem_eventPlace_Parms, Type), Z_Construct_UScriptStruct_FGameplayTag, METADATA_PARAMS(0, nullptr) }; // 63c9638e64e309ea70a1c1e4688171f6669f0b1b
const UECodeGen_Private::FStructPropertyParams UHT_STATICS::NewProp_Position = { "Position", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Struct, nullptr, nullptr, 1, STRUCT_OFFSET(BuildingSubsystem_eventPlace_Parms, Position), Z_Construct_UScriptStruct_FVector2D, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FFloatPropertyParams UHT_STATICS::NewProp_Rotation = { "Rotation", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Float, nullptr, nullptr, 1, STRUCT_OFFSET(BuildingSubsystem_eventPlace_Parms, Rotation), METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FIntPropertyParams UHT_STATICS::NewProp_ReturnValue = { "ReturnValue", nullptr, (EPropertyFlags)0x0010000000000580, UECodeGen_Private::EPropertyGenFlags::Int, nullptr, nullptr, 1, STRUCT_OFFSET(BuildingSubsystem_eventPlace_Parms, ReturnValue), METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FPropertyParamsBase* const UHT_STATICS::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_Type,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_Position,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_Rotation,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_ReturnValue,
};
static_assert(UE_ARRAY_COUNT(UHT_STATICS::PropPointers) < 2048);
// ********** End Function Place Property Definitions **********************************************
const UECodeGen_Private::FFunctionParams UHT_STATICS::FuncParams = { { (FTypeConstructFunc*)Z_Construct_UClass_UBuildingSubsystem, nullptr, "Place", UHT_STATICS::PropPointers, UE_ARRAY_COUNT(UHT_STATICS::PropPointers), DataSizeOf<UHT_STATICS::BuildingSubsystem_eventPlace_Parms>(), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x04820401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(UHT_STATICS::Type_MetaData), UHT_STATICS::Type_MetaData)},  };
static_assert(sizeof(UHT_STATICS::BuildingSubsystem_eventPlace_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_UBuildingSubsystem_Place(ETypeConstructPhase Phase)
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, UHT_STATICS::FuncParams);
	}
	return ReturnFunction;
}
#undef UHT_STATICS
DEFINE_FUNCTION(UBuildingSubsystem::execPlace)
{
	P_GET_STRUCT(FGameplayTag,Z_Param_Type);
	P_GET_STRUCT(FVector2D,Z_Param_Position);
	P_GET_PROPERTY(FFloatProperty,Z_Param_Rotation);
	P_FINISH;
	P_NATIVE_BEGIN;
	*(int32*)Z_Param__Result=P_THIS->Place(Z_Param_Type,Z_Param_Position,Z_Param_Rotation);
	P_NATIVE_END;
}
// ********** End Class UBuildingSubsystem Function Place ******************************************

// ********** Begin Class UBuildingSubsystem Function Remove ***************************************
#ifdef UHT_STATICS
#error UHT_STATICS already defined
#endif
#define UHT_STATICS Z_Construct_UFunction_UBuildingSubsystem_Remove_Statics
struct UHT_STATICS
{
	struct BuildingSubsystem_eventRemove_Parms
	{
		int32 Id;
		bool ReturnValue;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Type_MetaData[] = {
		{ "Category", "Sim" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Removes a building (and, downstream, any links touching it). */" },
#endif
		{ "ModuleRelativePath", "Public/Sim/UBuildingSubsystem.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Removes a building (and, downstream, any links touching it)." },
#endif
	};
#endif // WITH_METADATA

// ********** Begin Function Remove constinit property declarations ********************************
	static const UECodeGen_Private::FIntPropertyParams NewProp_Id;
	static void NewProp_ReturnValue_SetBit(void* Obj)
	{
		((BuildingSubsystem_eventRemove_Parms*)Obj)->ReturnValue = 1;
	}
	static const UECodeGen_Private::FBoolPropertyParams NewProp_ReturnValue;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
// ********** End Function Remove constinit property declarations **********************************
	static const UECodeGen_Private::FFunctionParams FuncParams;
};

// ********** Begin Function Remove Property Definitions *******************************************
const UECodeGen_Private::FIntPropertyParams UHT_STATICS::NewProp_Id = { "Id", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Int, nullptr, nullptr, 1, STRUCT_OFFSET(BuildingSubsystem_eventRemove_Parms, Id), METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FBoolPropertyParams UHT_STATICS::NewProp_ReturnValue = { "ReturnValue", nullptr, (EPropertyFlags)0x0010000000000580, UECodeGen_Private::EPropertyGenFlags::Bool | UECodeGen_Private::EPropertyGenFlags::NativeBool, nullptr, nullptr, 1, sizeof(bool), sizeof(BuildingSubsystem_eventRemove_Parms), &UHT_STATICS::NewProp_ReturnValue_SetBit, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FPropertyParamsBase* const UHT_STATICS::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_Id,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_ReturnValue,
};
static_assert(UE_ARRAY_COUNT(UHT_STATICS::PropPointers) < 2048);
// ********** End Function Remove Property Definitions *********************************************
const UECodeGen_Private::FFunctionParams UHT_STATICS::FuncParams = { { (FTypeConstructFunc*)Z_Construct_UClass_UBuildingSubsystem, nullptr, "Remove", UHT_STATICS::PropPointers, UE_ARRAY_COUNT(UHT_STATICS::PropPointers), DataSizeOf<UHT_STATICS::BuildingSubsystem_eventRemove_Parms>(), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x04020401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(UHT_STATICS::Type_MetaData), UHT_STATICS::Type_MetaData)},  };
static_assert(sizeof(UHT_STATICS::BuildingSubsystem_eventRemove_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_UBuildingSubsystem_Remove(ETypeConstructPhase Phase)
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, UHT_STATICS::FuncParams);
	}
	return ReturnFunction;
}
#undef UHT_STATICS
DEFINE_FUNCTION(UBuildingSubsystem::execRemove)
{
	P_GET_PROPERTY(FIntProperty,Z_Param_Id);
	P_FINISH;
	P_NATIVE_BEGIN;
	*(bool*)Z_Param__Result=P_THIS->Remove(Z_Param_Id);
	P_NATIVE_END;
}
// ********** End Class UBuildingSubsystem Function Remove *****************************************

// ********** Begin Class UBuildingSubsystem Function SetRecipe ************************************
#ifdef UHT_STATICS
#error UHT_STATICS already defined
#endif
#define UHT_STATICS Z_Construct_UFunction_UBuildingSubsystem_SetRecipe_Statics
struct UHT_STATICS
{
	struct BuildingSubsystem_eventSetRecipe_Parms
	{
		int32 Id;
		int32 RecipeIndex;
		bool ReturnValue;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Type_MetaData[] = {
		{ "Category", "Sim" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Assigns a recipe to a factory building. */" },
#endif
		{ "ModuleRelativePath", "Public/Sim/UBuildingSubsystem.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Assigns a recipe to a factory building." },
#endif
	};
#endif // WITH_METADATA

// ********** Begin Function SetRecipe constinit property declarations *****************************
	static const UECodeGen_Private::FIntPropertyParams NewProp_Id;
	static const UECodeGen_Private::FIntPropertyParams NewProp_RecipeIndex;
	static void NewProp_ReturnValue_SetBit(void* Obj)
	{
		((BuildingSubsystem_eventSetRecipe_Parms*)Obj)->ReturnValue = 1;
	}
	static const UECodeGen_Private::FBoolPropertyParams NewProp_ReturnValue;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
// ********** End Function SetRecipe constinit property declarations *******************************
	static const UECodeGen_Private::FFunctionParams FuncParams;
};

// ********** Begin Function SetRecipe Property Definitions ****************************************
const UECodeGen_Private::FIntPropertyParams UHT_STATICS::NewProp_Id = { "Id", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Int, nullptr, nullptr, 1, STRUCT_OFFSET(BuildingSubsystem_eventSetRecipe_Parms, Id), METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FIntPropertyParams UHT_STATICS::NewProp_RecipeIndex = { "RecipeIndex", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Int, nullptr, nullptr, 1, STRUCT_OFFSET(BuildingSubsystem_eventSetRecipe_Parms, RecipeIndex), METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FBoolPropertyParams UHT_STATICS::NewProp_ReturnValue = { "ReturnValue", nullptr, (EPropertyFlags)0x0010000000000580, UECodeGen_Private::EPropertyGenFlags::Bool | UECodeGen_Private::EPropertyGenFlags::NativeBool, nullptr, nullptr, 1, sizeof(bool), sizeof(BuildingSubsystem_eventSetRecipe_Parms), &UHT_STATICS::NewProp_ReturnValue_SetBit, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FPropertyParamsBase* const UHT_STATICS::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_Id,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_RecipeIndex,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_ReturnValue,
};
static_assert(UE_ARRAY_COUNT(UHT_STATICS::PropPointers) < 2048);
// ********** End Function SetRecipe Property Definitions ******************************************
const UECodeGen_Private::FFunctionParams UHT_STATICS::FuncParams = { { (FTypeConstructFunc*)Z_Construct_UClass_UBuildingSubsystem, nullptr, "SetRecipe", UHT_STATICS::PropPointers, UE_ARRAY_COUNT(UHT_STATICS::PropPointers), DataSizeOf<UHT_STATICS::BuildingSubsystem_eventSetRecipe_Parms>(), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x04020401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(UHT_STATICS::Type_MetaData), UHT_STATICS::Type_MetaData)},  };
static_assert(sizeof(UHT_STATICS::BuildingSubsystem_eventSetRecipe_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_UBuildingSubsystem_SetRecipe(ETypeConstructPhase Phase)
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, UHT_STATICS::FuncParams);
	}
	return ReturnFunction;
}
#undef UHT_STATICS
DEFINE_FUNCTION(UBuildingSubsystem::execSetRecipe)
{
	P_GET_PROPERTY(FIntProperty,Z_Param_Id);
	P_GET_PROPERTY(FIntProperty,Z_Param_RecipeIndex);
	P_FINISH;
	P_NATIVE_BEGIN;
	*(bool*)Z_Param__Result=P_THIS->SetRecipe(Z_Param_Id,Z_Param_RecipeIndex);
	P_NATIVE_END;
}
// ********** End Class UBuildingSubsystem Function SetRecipe **************************************

// ********** Begin Class UBuildingSubsystem *******************************************************
#ifdef UHT_STATICS
#error UHT_STATICS already defined
#endif
#define UHT_STATICS Z_Construct_UClass_UBuildingSubsystem_Statics
struct UHT_STATICS
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Type_MetaData[] = {
#if !UE_BUILD_SHIPPING
		{ "Comment", "/**\n * Authoritative store of every building in the current game.\n *\n * Buildings are plain FBuildingInstance structs in a flat array \xe2\x80\x94 no Actors,\n * no UObjects, no per-entity Tick. This is the core \"simulation != Actors\"\n * rule of the framework: the sim owns truth, Actors only render.\n *\n * Spatial queries go through a lightweight uniform-grid hash (good enough for\n * the skeleton; swap for a quadtree once placement density warrants it).\n */" },
#endif
		{ "IncludePath", "Sim/UBuildingSubsystem.h" },
		{ "ModuleRelativePath", "Public/Sim/UBuildingSubsystem.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Authoritative store of every building in the current game.\n\nBuildings are plain FBuildingInstance structs in a flat array \xe2\x80\x94 no Actors,\nno UObjects, no per-entity Tick. This is the core \"simulation != Actors\"\nrule of the framework: the sim owns truth, Actors only render.\n\nSpatial queries go through a lightweight uniform-grid hash (good enough for\nthe skeleton; swap for a quadtree once placement density warrants it)." },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_OnPlaced_MetaData[] = {
		{ "Category", "Sim" },
		{ "ModuleRelativePath", "Public/Sim/UBuildingSubsystem.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_OnRemoved_MetaData[] = {
		{ "Category", "Sim" },
		{ "ModuleRelativePath", "Public/Sim/UBuildingSubsystem.h" },
	};
#endif // WITH_METADATA

// ********** Begin Class UBuildingSubsystem constinit property declarations ***********************
	static const UECodeGen_Private::FMulticastDelegatePropertyParams NewProp_OnPlaced;
	static const UECodeGen_Private::FMulticastDelegatePropertyParams NewProp_OnRemoved;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
// ********** End Class UBuildingSubsystem constinit property declarations *************************
	static constexpr UE::CodeGen::FClassNativeFunction Funcs[] = {
		{ .NameUTF8 = UTF8TEXT("Count"), .Pointer = &UBuildingSubsystem::execCount },
		{ .NameUTF8 = UTF8TEXT("Place"), .Pointer = &UBuildingSubsystem::execPlace },
		{ .NameUTF8 = UTF8TEXT("Remove"), .Pointer = &UBuildingSubsystem::execRemove },
		{ .NameUTF8 = UTF8TEXT("SetRecipe"), .Pointer = &UBuildingSubsystem::execSetRecipe },
	};
	static FTypeConstructFunc* DependentSingletons[];
	static constexpr FClassFunctionLinkInfo FuncInfo[] = {
		{ &Z_Construct_UFunction_UBuildingSubsystem_Count, "Count" }, // fa2c551d97b1628934d7f087cc665bf411b2c029
		{ &Z_Construct_UFunction_UBuildingSubsystem_Place, "Place" }, // 5bd0105e9324df01834ce7de8e8a1284ec968b9e
		{ &Z_Construct_UFunction_UBuildingSubsystem_Remove, "Remove" }, // efa118e909da064202d232b086a2207f6ca479fe
		{ &Z_Construct_UFunction_UBuildingSubsystem_SetRecipe, "SetRecipe" }, // 3739ec064bd0ee4ad36bd40c91e7450b315b3a9c
	};
	static_assert(UE_ARRAY_COUNT(FuncInfo) < 2048);
	static constexpr FCppClassTypeInfoStatic StaticCppClassTypeInfo = {
		TCppClassTypeTraits<UBuildingSubsystem>::IsAbstract,
	};
	static const UECodeGen_Private::FClassParams ClassParams;
}; // struct UHT_STATICS

// ********** Begin Class UBuildingSubsystem Property Definitions **********************************
const UECodeGen_Private::FMulticastDelegatePropertyParams UHT_STATICS::NewProp_OnPlaced = { "OnPlaced", nullptr, (EPropertyFlags)0x0010000010080000, UECodeGen_Private::EPropertyGenFlags::InlineMulticastDelegate, nullptr, nullptr, 1, STRUCT_OFFSET(UBuildingSubsystem, OnPlaced), Z_Construct_UDelegateFunction_BuildSim_OnBuildingPlaced__DelegateSignature, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_OnPlaced_MetaData), NewProp_OnPlaced_MetaData) }; // 00c3662ef82d6e4f9157f1fadf045d4f7daef37a
const UECodeGen_Private::FMulticastDelegatePropertyParams UHT_STATICS::NewProp_OnRemoved = { "OnRemoved", nullptr, (EPropertyFlags)0x0010000010080000, UECodeGen_Private::EPropertyGenFlags::InlineMulticastDelegate, nullptr, nullptr, 1, STRUCT_OFFSET(UBuildingSubsystem, OnRemoved), Z_Construct_UDelegateFunction_BuildSim_OnBuildingRemoved__DelegateSignature, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_OnRemoved_MetaData), NewProp_OnRemoved_MetaData) }; // 44f21a107b75c93af1b125135c55666d8159dd9d
const UECodeGen_Private::FPropertyParamsBase* const UHT_STATICS::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_OnPlaced,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_OnRemoved,
};
static_assert(UE_ARRAY_COUNT(UHT_STATICS::PropPointers) < 2048);
// ********** End Class UBuildingSubsystem Property Definitions ************************************
FTypeConstructFunc* UHT_STATICS::DependentSingletons[] = {
	(FTypeConstructFunc*)Z_Construct_UClass_UGameInstanceSubsystem,
	(FTypeConstructFunc*)Z_Construct_UPackage__Script_BuildSim,
};
static_assert(UE_ARRAY_COUNT(UHT_STATICS::DependentSingletons) < 16);
const UECodeGen_Private::FClassParams UHT_STATICS::ClassParams = {
	&Z_Construct_UClass_UBuildingSubsystem,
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
	0x008000A0u,
	METADATA_PARAMS(UE_ARRAY_COUNT(UHT_STATICS::Type_MetaData), UHT_STATICS::Type_MetaData)
};
static void UBuildingSubsystem_StaticRegisterNativesUBuildingSubsystem()
{
	UClass* Class = UBuildingSubsystem::StaticClass();
	FNativeFunctionRegistrar::RegisterFunctions(Class, 		MakeConstArrayView(UHT_STATICS::Funcs));
}
FClassRegistrationInfo Z_Registration_Info_UClass_UBuildingSubsystem;
UClass* Z_Construct_UClass_UBuildingSubsystem(ETypeConstructPhase Phase)
{
	if (Phase == ETypeConstructPhase::Inner)
	{
		using TClass = UBuildingSubsystem;
		if (!Z_Registration_Info_UClass_UBuildingSubsystem.InnerSingleton)
		{
			GetPrivateStaticClassBody(
				TClass::StaticPackage(),
				TEXT("BuildingSubsystem"),
				Z_Registration_Info_UClass_UBuildingSubsystem.InnerSingleton,
				UBuildingSubsystem_StaticRegisterNativesUBuildingSubsystem,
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
		return Z_Registration_Info_UClass_UBuildingSubsystem.InnerSingleton;
	}
	if (!Z_Registration_Info_UClass_UBuildingSubsystem.OuterSingleton)
	{
		UECodeGen_Private::ConstructUClass(Z_Registration_Info_UClass_UBuildingSubsystem.OuterSingleton, UHT_STATICS::ClassParams);
	}
	return Z_Registration_Info_UClass_UBuildingSubsystem.OuterSingleton;
}
#undef UHT_STATICS
UBuildingSubsystem::UBuildingSubsystem(const FObjectInitializer& ObjectInitializer) : Super(ObjectInitializer) {}
DEFINE_VTABLE_PTR_HELPER_CTOR_NS(, UBuildingSubsystem);
UBuildingSubsystem::~UBuildingSubsystem() {}
// ********** End Class UBuildingSubsystem *********************************************************

// ********** Begin Registration *******************************************************************
#ifdef UHT_STATICS
#error UHT_STATICS already defined
#endif
#define UHT_STATICS Z_CompiledInDeferFile_FID_two_Source_BuildSim_Public_Sim_UBuildingSubsystem_h__Script_BuildSim_Statics
struct UHT_STATICS
{
	static constexpr FClassRegisterCompiledInInfo ClassInfo[] = {
		{ Z_Construct_UClass_UBuildingSubsystem, TEXT("UBuildingSubsystem"), &Z_Registration_Info_UClass_UBuildingSubsystem, CONSTRUCT_RELOAD_VERSION_INFO(FClassReloadVersionInfo, sizeof(UBuildingSubsystem), 2335662970U) },
	};
}; // UHT_STATICS 
static FRegisterCompiledInInfo Z_CompiledInDeferFile_FID_two_Source_BuildSim_Public_Sim_UBuildingSubsystem_h__Script_BuildSim_b6ac72acea0d7ac2bae1f3fe7e17cadedcc8b2d1{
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
