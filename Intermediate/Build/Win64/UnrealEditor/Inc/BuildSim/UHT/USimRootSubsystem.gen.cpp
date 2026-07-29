// Copyright Epic Games, Inc. All Rights Reserved.
/*===========================================================================
	Generated code exported from UnrealHeaderTool.
	DO NOT modify this manually! Edit the corresponding .h files instead!
===========================================================================*/

#include "UObject/GeneratedCppIncludes.h"
#include "Sim/USimRootSubsystem.h"
#include "Engine/GameInstance.h"

PRAGMA_DISABLE_DEPRECATION_WARNINGS
static_assert(!UE_WITH_CONSTINIT_UOBJECT, "This generated code can only be compiled with !UE_WITH_CONSTINIT_UOBJECT");
void EmptyLinkFunctionForGeneratedCodeUSimRootSubsystem() {}

// ********** Begin Cross Module References ********************************************************
ENGINE_API UClass* Z_Construct_UClass_UGameInstanceSubsystem(ETypeConstructPhase);
COREUOBJECT_API UClass* Z_Construct_UClass_UObject(ETypeConstructPhase);
// ********** End Cross Module References **********************************************************

// ********** Begin Same Module References *********************************************************
UPackage* Z_Construct_UPackage__Script_BuildSim(ETypeConstructPhase);
BUILDSIM_API UFunction* Z_Construct_UDelegateFunction_BuildSim_OnSimPausedChanged__DelegateSignature(ETypeConstructPhase);
BUILDSIM_API UFunction* Z_Construct_UDelegateFunction_BuildSim_OnSimSpeedChanged__DelegateSignature(ETypeConstructPhase);
BUILDSIM_API UFunction* Z_Construct_UDelegateFunction_BuildSim_OnSimTicked__DelegateSignature(ETypeConstructPhase);
BUILDSIM_API UClass* Z_Construct_UClass_USimRootSubsystem(ETypeConstructPhase);
BUILDSIM_API UClass* Z_Construct_UClass_UBuildingSubsystem(ETypeConstructPhase);
BUILDSIM_API UClass* Z_Construct_UClass_UEconomySubsystem(ETypeConstructPhase);
BUILDSIM_API UClass* Z_Construct_UClass_ULogisticsSubsystem(ETypeConstructPhase);
BUILDSIM_API UClass* Z_Construct_UClass_USimRootSubsystem(ETypeConstructPhase);
// ********** End Same Module References ***********************************************************
#define UHT_STRUCT_BASE(INIT) UE::CodeGen::ConstInit::TCompiledInObjectPtr<const FStructBaseChain>(UE::Private::AsStructBaseChain(INIT))

// ********** Begin Delegate FOnSimSpeedChanged ****************************************************
#ifdef UHT_STATICS
#error UHT_STATICS already defined
#endif
#define UHT_STATICS Z_Construct_UDelegateFunction_BuildSim_OnSimSpeedChanged__DelegateSignature_Statics
struct UHT_STATICS
{
	struct _Script_BuildSim_eventOnSimSpeedChanged_Parms
	{
		float NewSpeed;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Type_MetaData[] = {
		{ "ModuleRelativePath", "Public/Sim/USimRootSubsystem.h" },
	};
#endif // WITH_METADATA

// ********** Begin Delegate FOnSimSpeedChanged constinit property declarations ********************
	static const UECodeGen_Private::FFloatPropertyParams NewProp_NewSpeed;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
// ********** End Delegate FOnSimSpeedChanged constinit property declarations **********************
	static const UECodeGen_Private::FDelegateFunctionParams FuncParams;
};

// ********** Begin Delegate FOnSimSpeedChanged Property Definitions *******************************
const UECodeGen_Private::FFloatPropertyParams UHT_STATICS::NewProp_NewSpeed = { "NewSpeed", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Float, nullptr, nullptr, 1, STRUCT_OFFSET(_Script_BuildSim_eventOnSimSpeedChanged_Parms, NewSpeed), METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FPropertyParamsBase* const UHT_STATICS::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_NewSpeed,
};
static_assert(UE_ARRAY_COUNT(UHT_STATICS::PropPointers) < 2048);
// ********** End Delegate FOnSimSpeedChanged Property Definitions *********************************
const UECodeGen_Private::FDelegateFunctionParams UHT_STATICS::FuncParams = { { (FTypeConstructFunc*)Z_Construct_UPackage__Script_BuildSim, nullptr, "OnSimSpeedChanged__DelegateSignature", UHT_STATICS::PropPointers, UE_ARRAY_COUNT(UHT_STATICS::PropPointers), DataSizeOf<UHT_STATICS::_Script_BuildSim_eventOnSimSpeedChanged_Parms>(), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x00130000, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(UHT_STATICS::Type_MetaData), UHT_STATICS::Type_MetaData)},  };
static_assert(sizeof(UHT_STATICS::_Script_BuildSim_eventOnSimSpeedChanged_Parms) < MAX_uint16);
UFunction* Z_Construct_UDelegateFunction_BuildSim_OnSimSpeedChanged__DelegateSignature(ETypeConstructPhase Phase)
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUDelegateFunction(&ReturnFunction, UHT_STATICS::FuncParams);
	}
	return ReturnFunction;
}
#undef UHT_STATICS
// ********** End Delegate FOnSimSpeedChanged ******************************************************

// ********** Begin Delegate FOnSimTicked **********************************************************
#ifdef UHT_STATICS
#error UHT_STATICS already defined
#endif
#define UHT_STATICS Z_Construct_UDelegateFunction_BuildSim_OnSimTicked__DelegateSignature_Statics
struct UHT_STATICS
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Type_MetaData[] = {
		{ "ModuleRelativePath", "Public/Sim/USimRootSubsystem.h" },
	};
#endif // WITH_METADATA

// ********** Begin Delegate FOnSimTicked constinit property declarations **************************
// ********** End Delegate FOnSimTicked constinit property declarations ****************************
	static const UECodeGen_Private::FDelegateFunctionParams FuncParams;
};
const UECodeGen_Private::FDelegateFunctionParams UHT_STATICS::FuncParams = { { (FTypeConstructFunc*)Z_Construct_UPackage__Script_BuildSim, nullptr, "OnSimTicked__DelegateSignature", nullptr, 0, 0, RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x00130000, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(UHT_STATICS::Type_MetaData), UHT_STATICS::Type_MetaData)},  };
UFunction* Z_Construct_UDelegateFunction_BuildSim_OnSimTicked__DelegateSignature(ETypeConstructPhase Phase)
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUDelegateFunction(&ReturnFunction, UHT_STATICS::FuncParams);
	}
	return ReturnFunction;
}
#undef UHT_STATICS
// ********** End Delegate FOnSimTicked ************************************************************

// ********** Begin Delegate FOnSimPausedChanged ***************************************************
#ifdef UHT_STATICS
#error UHT_STATICS already defined
#endif
#define UHT_STATICS Z_Construct_UDelegateFunction_BuildSim_OnSimPausedChanged__DelegateSignature_Statics
struct UHT_STATICS
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Type_MetaData[] = {
		{ "ModuleRelativePath", "Public/Sim/USimRootSubsystem.h" },
	};
#endif // WITH_METADATA

// ********** Begin Delegate FOnSimPausedChanged constinit property declarations *******************
// ********** End Delegate FOnSimPausedChanged constinit property declarations *********************
	static const UECodeGen_Private::FDelegateFunctionParams FuncParams;
};
const UECodeGen_Private::FDelegateFunctionParams UHT_STATICS::FuncParams = { { (FTypeConstructFunc*)Z_Construct_UPackage__Script_BuildSim, nullptr, "OnSimPausedChanged__DelegateSignature", nullptr, 0, 0, RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x00130000, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(UHT_STATICS::Type_MetaData), UHT_STATICS::Type_MetaData)},  };
UFunction* Z_Construct_UDelegateFunction_BuildSim_OnSimPausedChanged__DelegateSignature(ETypeConstructPhase Phase)
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUDelegateFunction(&ReturnFunction, UHT_STATICS::FuncParams);
	}
	return ReturnFunction;
}
#undef UHT_STATICS
// ********** End Delegate FOnSimPausedChanged *****************************************************

// ********** Begin Class USimRootSubsystem Function AdvanceBy *************************************
#ifdef UHT_STATICS
#error UHT_STATICS already defined
#endif
#define UHT_STATICS Z_Construct_UFunction_USimRootSubsystem_AdvanceBy_Statics
struct UHT_STATICS
{
	struct SimRootSubsystem_eventAdvanceBy_Parms
	{
		float SimSeconds;
		bool bFireEvents;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Type_MetaData[] = {
		{ "AdvancedDisplay", "bFireEvents" },
		{ "Category", "Sim" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Advances the simulation by the given sim-seconds, in fixed steps. */" },
#endif
		{ "CPP_Default_bFireEvents", "true" },
		{ "ModuleRelativePath", "Public/Sim/USimRootSubsystem.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Advances the simulation by the given sim-seconds, in fixed steps." },
#endif
	};
#endif // WITH_METADATA

// ********** Begin Function AdvanceBy constinit property declarations *****************************
	static const UECodeGen_Private::FFloatPropertyParams NewProp_SimSeconds;
	static void NewProp_bFireEvents_SetBit(void* Obj)
	{
		((SimRootSubsystem_eventAdvanceBy_Parms*)Obj)->bFireEvents = 1;
	}
	static const UECodeGen_Private::FBoolPropertyParams NewProp_bFireEvents;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
// ********** End Function AdvanceBy constinit property declarations *******************************
	static const UECodeGen_Private::FFunctionParams FuncParams;
};

// ********** Begin Function AdvanceBy Property Definitions ****************************************
const UECodeGen_Private::FFloatPropertyParams UHT_STATICS::NewProp_SimSeconds = { "SimSeconds", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Float, nullptr, nullptr, 1, STRUCT_OFFSET(SimRootSubsystem_eventAdvanceBy_Parms, SimSeconds), METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FBoolPropertyParams UHT_STATICS::NewProp_bFireEvents = { "bFireEvents", nullptr, (EPropertyFlags)0x0010040000000080, UECodeGen_Private::EPropertyGenFlags::Bool | UECodeGen_Private::EPropertyGenFlags::NativeBool, nullptr, nullptr, 1, sizeof(bool), sizeof(SimRootSubsystem_eventAdvanceBy_Parms), &UHT_STATICS::NewProp_bFireEvents_SetBit, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FPropertyParamsBase* const UHT_STATICS::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_SimSeconds,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_bFireEvents,
};
static_assert(UE_ARRAY_COUNT(UHT_STATICS::PropPointers) < 2048);
// ********** End Function AdvanceBy Property Definitions ******************************************
const UECodeGen_Private::FFunctionParams UHT_STATICS::FuncParams = { { (FTypeConstructFunc*)Z_Construct_UClass_USimRootSubsystem, nullptr, "AdvanceBy", UHT_STATICS::PropPointers, UE_ARRAY_COUNT(UHT_STATICS::PropPointers), DataSizeOf<UHT_STATICS::SimRootSubsystem_eventAdvanceBy_Parms>(), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x04020401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(UHT_STATICS::Type_MetaData), UHT_STATICS::Type_MetaData)},  };
static_assert(sizeof(UHT_STATICS::SimRootSubsystem_eventAdvanceBy_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_USimRootSubsystem_AdvanceBy(ETypeConstructPhase Phase)
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, UHT_STATICS::FuncParams);
	}
	return ReturnFunction;
}
#undef UHT_STATICS
DEFINE_FUNCTION(USimRootSubsystem::execAdvanceBy)
{
	P_GET_PROPERTY(FFloatProperty,Z_Param_SimSeconds);
	P_GET_UBOOL(Z_Param_bFireEvents);
	P_FINISH;
	P_NATIVE_BEGIN;
	P_THIS->AdvanceBy(Z_Param_SimSeconds,Z_Param_bFireEvents);
	P_NATIVE_END;
}
// ********** End Class USimRootSubsystem Function AdvanceBy ***************************************

// ********** Begin Class USimRootSubsystem Function Get *******************************************
#ifdef UHT_STATICS
#error UHT_STATICS already defined
#endif
#define UHT_STATICS Z_Construct_UFunction_USimRootSubsystem_Get_Statics
struct UHT_STATICS
{
	struct SimRootSubsystem_eventGet_Parms
	{
		const UObject* WorldContext;
		USimRootSubsystem* ReturnValue;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Type_MetaData[] = {
		{ "Category", "Sim" },
		{ "ModuleRelativePath", "Public/Sim/USimRootSubsystem.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_WorldContext_MetaData[] = {
		{ "NativeConst", "" },
	};
#endif // WITH_METADATA

// ********** Begin Function Get constinit property declarations ***********************************
	static const UECodeGen_Private::FObjectPropertyParams NewProp_WorldContext;
	static const UECodeGen_Private::FObjectPropertyParams NewProp_ReturnValue;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
// ********** End Function Get constinit property declarations *************************************
	static const UECodeGen_Private::FFunctionParams FuncParams;
};

// ********** Begin Function Get Property Definitions **********************************************
const UECodeGen_Private::FObjectPropertyParams UHT_STATICS::NewProp_WorldContext = { "WorldContext", nullptr, (EPropertyFlags)0x0010000000000082, UECodeGen_Private::EPropertyGenFlags::Object, nullptr, nullptr, 1, STRUCT_OFFSET(SimRootSubsystem_eventGet_Parms, WorldContext), Z_Construct_UClass_UObject, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_WorldContext_MetaData), NewProp_WorldContext_MetaData) };
const UECodeGen_Private::FObjectPropertyParams UHT_STATICS::NewProp_ReturnValue = { "ReturnValue", nullptr, (EPropertyFlags)0x0010000000000580, UECodeGen_Private::EPropertyGenFlags::Object, nullptr, nullptr, 1, STRUCT_OFFSET(SimRootSubsystem_eventGet_Parms, ReturnValue), Z_Construct_UClass_USimRootSubsystem, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FPropertyParamsBase* const UHT_STATICS::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_WorldContext,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_ReturnValue,
};
static_assert(UE_ARRAY_COUNT(UHT_STATICS::PropPointers) < 2048);
// ********** End Function Get Property Definitions ************************************************
const UECodeGen_Private::FFunctionParams UHT_STATICS::FuncParams = { { (FTypeConstructFunc*)Z_Construct_UClass_USimRootSubsystem, nullptr, "Get", UHT_STATICS::PropPointers, UE_ARRAY_COUNT(UHT_STATICS::PropPointers), DataSizeOf<UHT_STATICS::SimRootSubsystem_eventGet_Parms>(), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x14022401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(UHT_STATICS::Type_MetaData), UHT_STATICS::Type_MetaData)},  };
static_assert(sizeof(UHT_STATICS::SimRootSubsystem_eventGet_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_USimRootSubsystem_Get(ETypeConstructPhase Phase)
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, UHT_STATICS::FuncParams);
	}
	return ReturnFunction;
}
#undef UHT_STATICS
DEFINE_FUNCTION(USimRootSubsystem::execGet)
{
	P_GET_OBJECT(UObject,Z_Param_WorldContext);
	P_FINISH;
	P_NATIVE_BEGIN;
	*(USimRootSubsystem**)Z_Param__Result=USimRootSubsystem::Get(Z_Param_WorldContext);
	P_NATIVE_END;
}
// ********** End Class USimRootSubsystem Function Get *********************************************

// ********** Begin Class USimRootSubsystem Function GetBuildings **********************************
#ifdef UHT_STATICS
#error UHT_STATICS already defined
#endif
#define UHT_STATICS Z_Construct_UFunction_USimRootSubsystem_GetBuildings_Statics
struct UHT_STATICS
{
	struct SimRootSubsystem_eventGetBuildings_Parms
	{
		UBuildingSubsystem* ReturnValue;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Type_MetaData[] = {
		{ "Category", "Sim" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "//~ Accessors\n" },
#endif
		{ "ModuleRelativePath", "Public/Sim/USimRootSubsystem.h" },
	};
#endif // WITH_METADATA

// ********** Begin Function GetBuildings constinit property declarations **************************
	static const UECodeGen_Private::FObjectPropertyParams NewProp_ReturnValue;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
// ********** End Function GetBuildings constinit property declarations ****************************
	static const UECodeGen_Private::FFunctionParams FuncParams;
};

// ********** Begin Function GetBuildings Property Definitions *************************************
const UECodeGen_Private::FObjectPropertyParams UHT_STATICS::NewProp_ReturnValue = { "ReturnValue", nullptr, (EPropertyFlags)0x0010000000000580, UECodeGen_Private::EPropertyGenFlags::Object, nullptr, nullptr, 1, STRUCT_OFFSET(SimRootSubsystem_eventGetBuildings_Parms, ReturnValue), Z_Construct_UClass_UBuildingSubsystem, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FPropertyParamsBase* const UHT_STATICS::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_ReturnValue,
};
static_assert(UE_ARRAY_COUNT(UHT_STATICS::PropPointers) < 2048);
// ********** End Function GetBuildings Property Definitions ***************************************
const UECodeGen_Private::FFunctionParams UHT_STATICS::FuncParams = { { (FTypeConstructFunc*)Z_Construct_UClass_USimRootSubsystem, nullptr, "GetBuildings", UHT_STATICS::PropPointers, UE_ARRAY_COUNT(UHT_STATICS::PropPointers), DataSizeOf<UHT_STATICS::SimRootSubsystem_eventGetBuildings_Parms>(), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x54020401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(UHT_STATICS::Type_MetaData), UHT_STATICS::Type_MetaData)},  };
static_assert(sizeof(UHT_STATICS::SimRootSubsystem_eventGetBuildings_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_USimRootSubsystem_GetBuildings(ETypeConstructPhase Phase)
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, UHT_STATICS::FuncParams);
	}
	return ReturnFunction;
}
#undef UHT_STATICS
DEFINE_FUNCTION(USimRootSubsystem::execGetBuildings)
{
	P_FINISH;
	P_NATIVE_BEGIN;
	*(UBuildingSubsystem**)Z_Param__Result=P_THIS->GetBuildings();
	P_NATIVE_END;
}
// ********** End Class USimRootSubsystem Function GetBuildings ************************************

// ********** Begin Class USimRootSubsystem Function GetEconomy ************************************
#ifdef UHT_STATICS
#error UHT_STATICS already defined
#endif
#define UHT_STATICS Z_Construct_UFunction_USimRootSubsystem_GetEconomy_Statics
struct UHT_STATICS
{
	struct SimRootSubsystem_eventGetEconomy_Parms
	{
		UEconomySubsystem* ReturnValue;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Type_MetaData[] = {
		{ "Category", "Sim" },
		{ "ModuleRelativePath", "Public/Sim/USimRootSubsystem.h" },
	};
#endif // WITH_METADATA

// ********** Begin Function GetEconomy constinit property declarations ****************************
	static const UECodeGen_Private::FObjectPropertyParams NewProp_ReturnValue;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
// ********** End Function GetEconomy constinit property declarations ******************************
	static const UECodeGen_Private::FFunctionParams FuncParams;
};

// ********** Begin Function GetEconomy Property Definitions ***************************************
const UECodeGen_Private::FObjectPropertyParams UHT_STATICS::NewProp_ReturnValue = { "ReturnValue", nullptr, (EPropertyFlags)0x0010000000000580, UECodeGen_Private::EPropertyGenFlags::Object, nullptr, nullptr, 1, STRUCT_OFFSET(SimRootSubsystem_eventGetEconomy_Parms, ReturnValue), Z_Construct_UClass_UEconomySubsystem, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FPropertyParamsBase* const UHT_STATICS::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_ReturnValue,
};
static_assert(UE_ARRAY_COUNT(UHT_STATICS::PropPointers) < 2048);
// ********** End Function GetEconomy Property Definitions *****************************************
const UECodeGen_Private::FFunctionParams UHT_STATICS::FuncParams = { { (FTypeConstructFunc*)Z_Construct_UClass_USimRootSubsystem, nullptr, "GetEconomy", UHT_STATICS::PropPointers, UE_ARRAY_COUNT(UHT_STATICS::PropPointers), DataSizeOf<UHT_STATICS::SimRootSubsystem_eventGetEconomy_Parms>(), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x54020401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(UHT_STATICS::Type_MetaData), UHT_STATICS::Type_MetaData)},  };
static_assert(sizeof(UHT_STATICS::SimRootSubsystem_eventGetEconomy_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_USimRootSubsystem_GetEconomy(ETypeConstructPhase Phase)
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, UHT_STATICS::FuncParams);
	}
	return ReturnFunction;
}
#undef UHT_STATICS
DEFINE_FUNCTION(USimRootSubsystem::execGetEconomy)
{
	P_FINISH;
	P_NATIVE_BEGIN;
	*(UEconomySubsystem**)Z_Param__Result=P_THIS->GetEconomy();
	P_NATIVE_END;
}
// ********** End Class USimRootSubsystem Function GetEconomy **************************************

// ********** Begin Class USimRootSubsystem Function GetLogistics **********************************
#ifdef UHT_STATICS
#error UHT_STATICS already defined
#endif
#define UHT_STATICS Z_Construct_UFunction_USimRootSubsystem_GetLogistics_Statics
struct UHT_STATICS
{
	struct SimRootSubsystem_eventGetLogistics_Parms
	{
		ULogisticsSubsystem* ReturnValue;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Type_MetaData[] = {
		{ "Category", "Sim" },
		{ "ModuleRelativePath", "Public/Sim/USimRootSubsystem.h" },
	};
#endif // WITH_METADATA

// ********** Begin Function GetLogistics constinit property declarations **************************
	static const UECodeGen_Private::FObjectPropertyParams NewProp_ReturnValue;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
// ********** End Function GetLogistics constinit property declarations ****************************
	static const UECodeGen_Private::FFunctionParams FuncParams;
};

// ********** Begin Function GetLogistics Property Definitions *************************************
const UECodeGen_Private::FObjectPropertyParams UHT_STATICS::NewProp_ReturnValue = { "ReturnValue", nullptr, (EPropertyFlags)0x0010000000000580, UECodeGen_Private::EPropertyGenFlags::Object, nullptr, nullptr, 1, STRUCT_OFFSET(SimRootSubsystem_eventGetLogistics_Parms, ReturnValue), Z_Construct_UClass_ULogisticsSubsystem, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FPropertyParamsBase* const UHT_STATICS::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_ReturnValue,
};
static_assert(UE_ARRAY_COUNT(UHT_STATICS::PropPointers) < 2048);
// ********** End Function GetLogistics Property Definitions ***************************************
const UECodeGen_Private::FFunctionParams UHT_STATICS::FuncParams = { { (FTypeConstructFunc*)Z_Construct_UClass_USimRootSubsystem, nullptr, "GetLogistics", UHT_STATICS::PropPointers, UE_ARRAY_COUNT(UHT_STATICS::PropPointers), DataSizeOf<UHT_STATICS::SimRootSubsystem_eventGetLogistics_Parms>(), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x54020401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(UHT_STATICS::Type_MetaData), UHT_STATICS::Type_MetaData)},  };
static_assert(sizeof(UHT_STATICS::SimRootSubsystem_eventGetLogistics_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_USimRootSubsystem_GetLogistics(ETypeConstructPhase Phase)
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, UHT_STATICS::FuncParams);
	}
	return ReturnFunction;
}
#undef UHT_STATICS
DEFINE_FUNCTION(USimRootSubsystem::execGetLogistics)
{
	P_FINISH;
	P_NATIVE_BEGIN;
	*(ULogisticsSubsystem**)Z_Param__Result=P_THIS->GetLogistics();
	P_NATIVE_END;
}
// ********** End Class USimRootSubsystem Function GetLogistics ************************************

// ********** Begin Class USimRootSubsystem Function GetSimTime ************************************
#ifdef UHT_STATICS
#error UHT_STATICS already defined
#endif
#define UHT_STATICS Z_Construct_UFunction_USimRootSubsystem_GetSimTime_Statics
struct UHT_STATICS
{
	struct SimRootSubsystem_eventGetSimTime_Parms
	{
		float ReturnValue;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Type_MetaData[] = {
		{ "Category", "Sim" },
		{ "ModuleRelativePath", "Public/Sim/USimRootSubsystem.h" },
	};
#endif // WITH_METADATA

// ********** Begin Function GetSimTime constinit property declarations ****************************
	static const UECodeGen_Private::FFloatPropertyParams NewProp_ReturnValue;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
// ********** End Function GetSimTime constinit property declarations ******************************
	static const UECodeGen_Private::FFunctionParams FuncParams;
};

// ********** Begin Function GetSimTime Property Definitions ***************************************
const UECodeGen_Private::FFloatPropertyParams UHT_STATICS::NewProp_ReturnValue = { "ReturnValue", nullptr, (EPropertyFlags)0x0010000000000580, UECodeGen_Private::EPropertyGenFlags::Float, nullptr, nullptr, 1, STRUCT_OFFSET(SimRootSubsystem_eventGetSimTime_Parms, ReturnValue), METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FPropertyParamsBase* const UHT_STATICS::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_ReturnValue,
};
static_assert(UE_ARRAY_COUNT(UHT_STATICS::PropPointers) < 2048);
// ********** End Function GetSimTime Property Definitions *****************************************
const UECodeGen_Private::FFunctionParams UHT_STATICS::FuncParams = { { (FTypeConstructFunc*)Z_Construct_UClass_USimRootSubsystem, nullptr, "GetSimTime", UHT_STATICS::PropPointers, UE_ARRAY_COUNT(UHT_STATICS::PropPointers), DataSizeOf<UHT_STATICS::SimRootSubsystem_eventGetSimTime_Parms>(), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x54020401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(UHT_STATICS::Type_MetaData), UHT_STATICS::Type_MetaData)},  };
static_assert(sizeof(UHT_STATICS::SimRootSubsystem_eventGetSimTime_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_USimRootSubsystem_GetSimTime(ETypeConstructPhase Phase)
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, UHT_STATICS::FuncParams);
	}
	return ReturnFunction;
}
#undef UHT_STATICS
DEFINE_FUNCTION(USimRootSubsystem::execGetSimTime)
{
	P_FINISH;
	P_NATIVE_BEGIN;
	*(float*)Z_Param__Result=P_THIS->GetSimTime();
	P_NATIVE_END;
}
// ********** End Class USimRootSubsystem Function GetSimTime **************************************

// ********** Begin Class USimRootSubsystem Function GetSpeed **************************************
#ifdef UHT_STATICS
#error UHT_STATICS already defined
#endif
#define UHT_STATICS Z_Construct_UFunction_USimRootSubsystem_GetSpeed_Statics
struct UHT_STATICS
{
	struct SimRootSubsystem_eventGetSpeed_Parms
	{
		float ReturnValue;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Type_MetaData[] = {
		{ "Category", "Sim" },
		{ "ModuleRelativePath", "Public/Sim/USimRootSubsystem.h" },
	};
#endif // WITH_METADATA

// ********** Begin Function GetSpeed constinit property declarations ******************************
	static const UECodeGen_Private::FFloatPropertyParams NewProp_ReturnValue;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
// ********** End Function GetSpeed constinit property declarations ********************************
	static const UECodeGen_Private::FFunctionParams FuncParams;
};

// ********** Begin Function GetSpeed Property Definitions *****************************************
const UECodeGen_Private::FFloatPropertyParams UHT_STATICS::NewProp_ReturnValue = { "ReturnValue", nullptr, (EPropertyFlags)0x0010000000000580, UECodeGen_Private::EPropertyGenFlags::Float, nullptr, nullptr, 1, STRUCT_OFFSET(SimRootSubsystem_eventGetSpeed_Parms, ReturnValue), METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FPropertyParamsBase* const UHT_STATICS::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_ReturnValue,
};
static_assert(UE_ARRAY_COUNT(UHT_STATICS::PropPointers) < 2048);
// ********** End Function GetSpeed Property Definitions *******************************************
const UECodeGen_Private::FFunctionParams UHT_STATICS::FuncParams = { { (FTypeConstructFunc*)Z_Construct_UClass_USimRootSubsystem, nullptr, "GetSpeed", UHT_STATICS::PropPointers, UE_ARRAY_COUNT(UHT_STATICS::PropPointers), DataSizeOf<UHT_STATICS::SimRootSubsystem_eventGetSpeed_Parms>(), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x54020401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(UHT_STATICS::Type_MetaData), UHT_STATICS::Type_MetaData)},  };
static_assert(sizeof(UHT_STATICS::SimRootSubsystem_eventGetSpeed_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_USimRootSubsystem_GetSpeed(ETypeConstructPhase Phase)
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, UHT_STATICS::FuncParams);
	}
	return ReturnFunction;
}
#undef UHT_STATICS
DEFINE_FUNCTION(USimRootSubsystem::execGetSpeed)
{
	P_FINISH;
	P_NATIVE_BEGIN;
	*(float*)Z_Param__Result=P_THIS->GetSpeed();
	P_NATIVE_END;
}
// ********** End Class USimRootSubsystem Function GetSpeed ****************************************

// ********** Begin Class USimRootSubsystem Function IsPaused **************************************
#ifdef UHT_STATICS
#error UHT_STATICS already defined
#endif
#define UHT_STATICS Z_Construct_UFunction_USimRootSubsystem_IsPaused_Statics
struct UHT_STATICS
{
	struct SimRootSubsystem_eventIsPaused_Parms
	{
		bool ReturnValue;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Type_MetaData[] = {
		{ "Category", "Sim" },
		{ "ModuleRelativePath", "Public/Sim/USimRootSubsystem.h" },
	};
#endif // WITH_METADATA

// ********** Begin Function IsPaused constinit property declarations ******************************
	static void NewProp_ReturnValue_SetBit(void* Obj)
	{
		((SimRootSubsystem_eventIsPaused_Parms*)Obj)->ReturnValue = 1;
	}
	static const UECodeGen_Private::FBoolPropertyParams NewProp_ReturnValue;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
// ********** End Function IsPaused constinit property declarations ********************************
	static const UECodeGen_Private::FFunctionParams FuncParams;
};

// ********** Begin Function IsPaused Property Definitions *****************************************
const UECodeGen_Private::FBoolPropertyParams UHT_STATICS::NewProp_ReturnValue = { "ReturnValue", nullptr, (EPropertyFlags)0x0010000000000580, UECodeGen_Private::EPropertyGenFlags::Bool | UECodeGen_Private::EPropertyGenFlags::NativeBool, nullptr, nullptr, 1, sizeof(bool), sizeof(SimRootSubsystem_eventIsPaused_Parms), &UHT_STATICS::NewProp_ReturnValue_SetBit, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FPropertyParamsBase* const UHT_STATICS::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_ReturnValue,
};
static_assert(UE_ARRAY_COUNT(UHT_STATICS::PropPointers) < 2048);
// ********** End Function IsPaused Property Definitions *******************************************
const UECodeGen_Private::FFunctionParams UHT_STATICS::FuncParams = { { (FTypeConstructFunc*)Z_Construct_UClass_USimRootSubsystem, nullptr, "IsPaused", UHT_STATICS::PropPointers, UE_ARRAY_COUNT(UHT_STATICS::PropPointers), DataSizeOf<UHT_STATICS::SimRootSubsystem_eventIsPaused_Parms>(), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x54020401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(UHT_STATICS::Type_MetaData), UHT_STATICS::Type_MetaData)},  };
static_assert(sizeof(UHT_STATICS::SimRootSubsystem_eventIsPaused_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_USimRootSubsystem_IsPaused(ETypeConstructPhase Phase)
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, UHT_STATICS::FuncParams);
	}
	return ReturnFunction;
}
#undef UHT_STATICS
DEFINE_FUNCTION(USimRootSubsystem::execIsPaused)
{
	P_FINISH;
	P_NATIVE_BEGIN;
	*(bool*)Z_Param__Result=P_THIS->IsPaused();
	P_NATIVE_END;
}
// ********** End Class USimRootSubsystem Function IsPaused ****************************************

// ********** Begin Class USimRootSubsystem Function SetPaused *************************************
#ifdef UHT_STATICS
#error UHT_STATICS already defined
#endif
#define UHT_STATICS Z_Construct_UFunction_USimRootSubsystem_SetPaused_Statics
struct UHT_STATICS
{
	struct SimRootSubsystem_eventSetPaused_Parms
	{
		bool bInPaused;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Type_MetaData[] = {
		{ "Category", "Sim" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "//~ Speed & pause\n" },
#endif
		{ "ModuleRelativePath", "Public/Sim/USimRootSubsystem.h" },
	};
#endif // WITH_METADATA

// ********** Begin Function SetPaused constinit property declarations *****************************
	static void NewProp_bInPaused_SetBit(void* Obj)
	{
		((SimRootSubsystem_eventSetPaused_Parms*)Obj)->bInPaused = 1;
	}
	static const UECodeGen_Private::FBoolPropertyParams NewProp_bInPaused;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
// ********** End Function SetPaused constinit property declarations *******************************
	static const UECodeGen_Private::FFunctionParams FuncParams;
};

// ********** Begin Function SetPaused Property Definitions ****************************************
const UECodeGen_Private::FBoolPropertyParams UHT_STATICS::NewProp_bInPaused = { "bInPaused", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Bool | UECodeGen_Private::EPropertyGenFlags::NativeBool, nullptr, nullptr, 1, sizeof(bool), sizeof(SimRootSubsystem_eventSetPaused_Parms), &UHT_STATICS::NewProp_bInPaused_SetBit, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FPropertyParamsBase* const UHT_STATICS::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_bInPaused,
};
static_assert(UE_ARRAY_COUNT(UHT_STATICS::PropPointers) < 2048);
// ********** End Function SetPaused Property Definitions ******************************************
const UECodeGen_Private::FFunctionParams UHT_STATICS::FuncParams = { { (FTypeConstructFunc*)Z_Construct_UClass_USimRootSubsystem, nullptr, "SetPaused", UHT_STATICS::PropPointers, UE_ARRAY_COUNT(UHT_STATICS::PropPointers), DataSizeOf<UHT_STATICS::SimRootSubsystem_eventSetPaused_Parms>(), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x04020401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(UHT_STATICS::Type_MetaData), UHT_STATICS::Type_MetaData)},  };
static_assert(sizeof(UHT_STATICS::SimRootSubsystem_eventSetPaused_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_USimRootSubsystem_SetPaused(ETypeConstructPhase Phase)
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, UHT_STATICS::FuncParams);
	}
	return ReturnFunction;
}
#undef UHT_STATICS
DEFINE_FUNCTION(USimRootSubsystem::execSetPaused)
{
	P_GET_UBOOL(Z_Param_bInPaused);
	P_FINISH;
	P_NATIVE_BEGIN;
	P_THIS->SetPaused(Z_Param_bInPaused);
	P_NATIVE_END;
}
// ********** End Class USimRootSubsystem Function SetPaused ***************************************

// ********** Begin Class USimRootSubsystem Function SetSpeed **************************************
#ifdef UHT_STATICS
#error UHT_STATICS already defined
#endif
#define UHT_STATICS Z_Construct_UFunction_USimRootSubsystem_SetSpeed_Statics
struct UHT_STATICS
{
	struct SimRootSubsystem_eventSetSpeed_Parms
	{
		float NewSpeed;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Type_MetaData[] = {
		{ "Category", "Sim" },
		{ "ModuleRelativePath", "Public/Sim/USimRootSubsystem.h" },
	};
#endif // WITH_METADATA

// ********** Begin Function SetSpeed constinit property declarations ******************************
	static const UECodeGen_Private::FFloatPropertyParams NewProp_NewSpeed;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
// ********** End Function SetSpeed constinit property declarations ********************************
	static const UECodeGen_Private::FFunctionParams FuncParams;
};

// ********** Begin Function SetSpeed Property Definitions *****************************************
const UECodeGen_Private::FFloatPropertyParams UHT_STATICS::NewProp_NewSpeed = { "NewSpeed", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Float, nullptr, nullptr, 1, STRUCT_OFFSET(SimRootSubsystem_eventSetSpeed_Parms, NewSpeed), METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FPropertyParamsBase* const UHT_STATICS::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_NewSpeed,
};
static_assert(UE_ARRAY_COUNT(UHT_STATICS::PropPointers) < 2048);
// ********** End Function SetSpeed Property Definitions *******************************************
const UECodeGen_Private::FFunctionParams UHT_STATICS::FuncParams = { { (FTypeConstructFunc*)Z_Construct_UClass_USimRootSubsystem, nullptr, "SetSpeed", UHT_STATICS::PropPointers, UE_ARRAY_COUNT(UHT_STATICS::PropPointers), DataSizeOf<UHT_STATICS::SimRootSubsystem_eventSetSpeed_Parms>(), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x04020401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(UHT_STATICS::Type_MetaData), UHT_STATICS::Type_MetaData)},  };
static_assert(sizeof(UHT_STATICS::SimRootSubsystem_eventSetSpeed_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_USimRootSubsystem_SetSpeed(ETypeConstructPhase Phase)
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, UHT_STATICS::FuncParams);
	}
	return ReturnFunction;
}
#undef UHT_STATICS
DEFINE_FUNCTION(USimRootSubsystem::execSetSpeed)
{
	P_GET_PROPERTY(FFloatProperty,Z_Param_NewSpeed);
	P_FINISH;
	P_NATIVE_BEGIN;
	P_THIS->SetSpeed(Z_Param_NewSpeed);
	P_NATIVE_END;
}
// ********** End Class USimRootSubsystem Function SetSpeed ****************************************

// ********** Begin Class USimRootSubsystem Function StepOnce **************************************
#ifdef UHT_STATICS
#error UHT_STATICS already defined
#endif
#define UHT_STATICS Z_Construct_UFunction_USimRootSubsystem_StepOnce_Statics
struct UHT_STATICS
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Type_MetaData[] = {
		{ "Category", "Sim" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Advances the simulation by one SimDt. Useful for debugging/testing. */" },
#endif
		{ "ModuleRelativePath", "Public/Sim/USimRootSubsystem.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Advances the simulation by one SimDt. Useful for debugging/testing." },
#endif
	};
#endif // WITH_METADATA

// ********** Begin Function StepOnce constinit property declarations ******************************
// ********** End Function StepOnce constinit property declarations ********************************
	static const UECodeGen_Private::FFunctionParams FuncParams;
};
const UECodeGen_Private::FFunctionParams UHT_STATICS::FuncParams = { { (FTypeConstructFunc*)Z_Construct_UClass_USimRootSubsystem, nullptr, "StepOnce", nullptr, 0, 0, RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x04020401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(UHT_STATICS::Type_MetaData), UHT_STATICS::Type_MetaData)},  };
UFunction* Z_Construct_UFunction_USimRootSubsystem_StepOnce(ETypeConstructPhase Phase)
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, UHT_STATICS::FuncParams);
	}
	return ReturnFunction;
}
#undef UHT_STATICS
DEFINE_FUNCTION(USimRootSubsystem::execStepOnce)
{
	P_FINISH;
	P_NATIVE_BEGIN;
	P_THIS->StepOnce();
	P_NATIVE_END;
}
// ********** End Class USimRootSubsystem Function StepOnce ****************************************

// ********** Begin Class USimRootSubsystem ********************************************************
#ifdef UHT_STATICS
#error UHT_STATICS already defined
#endif
#define UHT_STATICS Z_Construct_UClass_USimRootSubsystem_Statics
struct UHT_STATICS
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Type_MetaData[] = {
		{ "BlueprintType", "true" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/**\n * The heartbeat of the simulation.\n *\n * Owns the fixed-timestep scheduler. Every subsystem advances by the same\n * discrete SimDt regardless of render fps. This is what makes the simulation:\n *   - deterministic across 1x/2x/5x speed (speed = more ticks per frame)\n *   - stable on slow machines (no spiral-of-death thanks to the clamp)\n *   - reproducible from save (we can re-step from any snapshot)\n *\n * Lives on the GameInstance so it survives map transitions and is the natural\n * owner of cross-world state for a level-based game.\n */" },
#endif
		{ "IncludePath", "Sim/USimRootSubsystem.h" },
		{ "ModuleRelativePath", "Public/Sim/USimRootSubsystem.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "The heartbeat of the simulation.\n\nOwns the fixed-timestep scheduler. Every subsystem advances by the same\ndiscrete SimDt regardless of render fps. This is what makes the simulation:\n  - deterministic across 1x/2x/5x speed (speed = more ticks per frame)\n  - stable on slow machines (no spiral-of-death thanks to the clamp)\n  - reproducible from save (we can re-step from any snapshot)\n\nLives on the GameInstance so it survives map transitions and is the natural\nowner of cross-world state for a level-based game." },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_OnSpeedChanged_MetaData[] = {
		{ "Category", "Sim" },
		{ "ModuleRelativePath", "Public/Sim/USimRootSubsystem.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_OnPausedChanged_MetaData[] = {
		{ "Category", "Sim" },
		{ "ModuleRelativePath", "Public/Sim/USimRootSubsystem.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_OnTicked_MetaData[] = {
		{ "Category", "Sim" },
		{ "ModuleRelativePath", "Public/Sim/USimRootSubsystem.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_Buildings_MetaData[] = {
		{ "ModuleRelativePath", "Public/Sim/USimRootSubsystem.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_Economy_MetaData[] = {
		{ "ModuleRelativePath", "Public/Sim/USimRootSubsystem.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_Logistics_MetaData[] = {
		{ "ModuleRelativePath", "Public/Sim/USimRootSubsystem.h" },
	};
#endif // WITH_METADATA

// ********** Begin Class USimRootSubsystem constinit property declarations ************************
	static const UECodeGen_Private::FMulticastDelegatePropertyParams NewProp_OnSpeedChanged;
	static const UECodeGen_Private::FMulticastDelegatePropertyParams NewProp_OnPausedChanged;
	static const UECodeGen_Private::FMulticastDelegatePropertyParams NewProp_OnTicked;
	static const UECodeGen_Private::FObjectPropertyParams NewProp_Buildings;
	static const UECodeGen_Private::FObjectPropertyParams NewProp_Economy;
	static const UECodeGen_Private::FObjectPropertyParams NewProp_Logistics;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
// ********** End Class USimRootSubsystem constinit property declarations **************************
	static constexpr UE::CodeGen::FClassNativeFunction Funcs[] = {
		{ .NameUTF8 = UTF8TEXT("AdvanceBy"), .Pointer = &USimRootSubsystem::execAdvanceBy },
		{ .NameUTF8 = UTF8TEXT("Get"), .Pointer = &USimRootSubsystem::execGet },
		{ .NameUTF8 = UTF8TEXT("GetBuildings"), .Pointer = &USimRootSubsystem::execGetBuildings },
		{ .NameUTF8 = UTF8TEXT("GetEconomy"), .Pointer = &USimRootSubsystem::execGetEconomy },
		{ .NameUTF8 = UTF8TEXT("GetLogistics"), .Pointer = &USimRootSubsystem::execGetLogistics },
		{ .NameUTF8 = UTF8TEXT("GetSimTime"), .Pointer = &USimRootSubsystem::execGetSimTime },
		{ .NameUTF8 = UTF8TEXT("GetSpeed"), .Pointer = &USimRootSubsystem::execGetSpeed },
		{ .NameUTF8 = UTF8TEXT("IsPaused"), .Pointer = &USimRootSubsystem::execIsPaused },
		{ .NameUTF8 = UTF8TEXT("SetPaused"), .Pointer = &USimRootSubsystem::execSetPaused },
		{ .NameUTF8 = UTF8TEXT("SetSpeed"), .Pointer = &USimRootSubsystem::execSetSpeed },
		{ .NameUTF8 = UTF8TEXT("StepOnce"), .Pointer = &USimRootSubsystem::execStepOnce },
	};
	static FTypeConstructFunc* DependentSingletons[];
	static constexpr FClassFunctionLinkInfo FuncInfo[] = {
		{ &Z_Construct_UFunction_USimRootSubsystem_AdvanceBy, "AdvanceBy" }, // aa069eb21a5cd50a44c263c21d2553d8fda82ca9
		{ &Z_Construct_UFunction_USimRootSubsystem_Get, "Get" }, // 77a96669a3e153303c9c81364ea7396d11ec1724
		{ &Z_Construct_UFunction_USimRootSubsystem_GetBuildings, "GetBuildings" }, // aafa21e61f77094698d02c99540fcd6fabdd92e5
		{ &Z_Construct_UFunction_USimRootSubsystem_GetEconomy, "GetEconomy" }, // 008dd758a07d20db8c085dcca948b31c6ba75e8c
		{ &Z_Construct_UFunction_USimRootSubsystem_GetLogistics, "GetLogistics" }, // 4be5bb5c9844bf8ae5c86d47a11ae6881424c09d
		{ &Z_Construct_UFunction_USimRootSubsystem_GetSimTime, "GetSimTime" }, // d9616a907e86f3762ed39a81022a1a0e7e9abc8d
		{ &Z_Construct_UFunction_USimRootSubsystem_GetSpeed, "GetSpeed" }, // 4726c5d76c32686a528ff4c33f3ecb13fc4eec4d
		{ &Z_Construct_UFunction_USimRootSubsystem_IsPaused, "IsPaused" }, // fb6c0ee901b479c95a55e8186e81200ed6cfe4ac
		{ &Z_Construct_UFunction_USimRootSubsystem_SetPaused, "SetPaused" }, // 54a7cf99078327f10c18f37d44eba56aaf15a4a7
		{ &Z_Construct_UFunction_USimRootSubsystem_SetSpeed, "SetSpeed" }, // 4c28f28bbd3274092f598b3e93c89b3a3775f09f
		{ &Z_Construct_UFunction_USimRootSubsystem_StepOnce, "StepOnce" }, // 45ea33065b9717d29b4c0113a2786c76238982a6
	};
	static_assert(UE_ARRAY_COUNT(FuncInfo) < 2048);
	static constexpr FCppClassTypeInfoStatic StaticCppClassTypeInfo = {
		TCppClassTypeTraits<USimRootSubsystem>::IsAbstract,
	};
	static const UECodeGen_Private::FClassParams ClassParams;
}; // struct UHT_STATICS

// ********** Begin Class USimRootSubsystem Property Definitions ***********************************
const UECodeGen_Private::FMulticastDelegatePropertyParams UHT_STATICS::NewProp_OnSpeedChanged = { "OnSpeedChanged", nullptr, (EPropertyFlags)0x0010000010080000, UECodeGen_Private::EPropertyGenFlags::InlineMulticastDelegate, nullptr, nullptr, 1, STRUCT_OFFSET(USimRootSubsystem, OnSpeedChanged), Z_Construct_UDelegateFunction_BuildSim_OnSimSpeedChanged__DelegateSignature, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_OnSpeedChanged_MetaData), NewProp_OnSpeedChanged_MetaData) }; // e78a579f2a44ad51bfb3a3e189ad4911ad5947b1
const UECodeGen_Private::FMulticastDelegatePropertyParams UHT_STATICS::NewProp_OnPausedChanged = { "OnPausedChanged", nullptr, (EPropertyFlags)0x0010000010080000, UECodeGen_Private::EPropertyGenFlags::InlineMulticastDelegate, nullptr, nullptr, 1, STRUCT_OFFSET(USimRootSubsystem, OnPausedChanged), Z_Construct_UDelegateFunction_BuildSim_OnSimPausedChanged__DelegateSignature, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_OnPausedChanged_MetaData), NewProp_OnPausedChanged_MetaData) }; // 2ffe45c56263ace934bf79c7c00fdeeb0352aa98
const UECodeGen_Private::FMulticastDelegatePropertyParams UHT_STATICS::NewProp_OnTicked = { "OnTicked", nullptr, (EPropertyFlags)0x0010000010080000, UECodeGen_Private::EPropertyGenFlags::InlineMulticastDelegate, nullptr, nullptr, 1, STRUCT_OFFSET(USimRootSubsystem, OnTicked), Z_Construct_UDelegateFunction_BuildSim_OnSimTicked__DelegateSignature, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_OnTicked_MetaData), NewProp_OnTicked_MetaData) }; // aad0b52d016d9503833d6558a714ee3e459aeb68
const UECodeGen_Private::FObjectPropertyParams UHT_STATICS::NewProp_Buildings = { "Buildings", nullptr, (EPropertyFlags)0x0020080000002000, UECodeGen_Private::EPropertyGenFlags::Object, nullptr, nullptr, 1, STRUCT_OFFSET(USimRootSubsystem, Buildings), Z_Construct_UClass_UBuildingSubsystem, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_Buildings_MetaData), NewProp_Buildings_MetaData) };
const UECodeGen_Private::FObjectPropertyParams UHT_STATICS::NewProp_Economy = { "Economy", nullptr, (EPropertyFlags)0x0020080000002000, UECodeGen_Private::EPropertyGenFlags::Object, nullptr, nullptr, 1, STRUCT_OFFSET(USimRootSubsystem, Economy), Z_Construct_UClass_UEconomySubsystem, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_Economy_MetaData), NewProp_Economy_MetaData) };
const UECodeGen_Private::FObjectPropertyParams UHT_STATICS::NewProp_Logistics = { "Logistics", nullptr, (EPropertyFlags)0x0020080000002000, UECodeGen_Private::EPropertyGenFlags::Object, nullptr, nullptr, 1, STRUCT_OFFSET(USimRootSubsystem, Logistics), Z_Construct_UClass_ULogisticsSubsystem, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_Logistics_MetaData), NewProp_Logistics_MetaData) };
const UECodeGen_Private::FPropertyParamsBase* const UHT_STATICS::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_OnSpeedChanged,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_OnPausedChanged,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_OnTicked,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_Buildings,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_Economy,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_Logistics,
};
static_assert(UE_ARRAY_COUNT(UHT_STATICS::PropPointers) < 2048);
// ********** End Class USimRootSubsystem Property Definitions *************************************
FTypeConstructFunc* UHT_STATICS::DependentSingletons[] = {
	(FTypeConstructFunc*)Z_Construct_UClass_UGameInstanceSubsystem,
	(FTypeConstructFunc*)Z_Construct_UPackage__Script_BuildSim,
};
static_assert(UE_ARRAY_COUNT(UHT_STATICS::DependentSingletons) < 16);
const UECodeGen_Private::FClassParams UHT_STATICS::ClassParams = {
	&Z_Construct_UClass_USimRootSubsystem,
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
static void USimRootSubsystem_StaticRegisterNativesUSimRootSubsystem()
{
	UClass* Class = USimRootSubsystem::StaticClass();
	FNativeFunctionRegistrar::RegisterFunctions(Class, 		MakeConstArrayView(UHT_STATICS::Funcs));
}
FClassRegistrationInfo Z_Registration_Info_UClass_USimRootSubsystem;
UClass* Z_Construct_UClass_USimRootSubsystem(ETypeConstructPhase Phase)
{
	if (Phase == ETypeConstructPhase::Inner)
	{
		using TClass = USimRootSubsystem;
		if (!Z_Registration_Info_UClass_USimRootSubsystem.InnerSingleton)
		{
			GetPrivateStaticClassBody(
				TClass::StaticPackage(),
				TEXT("SimRootSubsystem"),
				Z_Registration_Info_UClass_USimRootSubsystem.InnerSingleton,
				USimRootSubsystem_StaticRegisterNativesUSimRootSubsystem,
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
		return Z_Registration_Info_UClass_USimRootSubsystem.InnerSingleton;
	}
	if (!Z_Registration_Info_UClass_USimRootSubsystem.OuterSingleton)
	{
		UECodeGen_Private::ConstructUClass(Z_Registration_Info_UClass_USimRootSubsystem.OuterSingleton, UHT_STATICS::ClassParams);
	}
	return Z_Registration_Info_UClass_USimRootSubsystem.OuterSingleton;
}
#undef UHT_STATICS
USimRootSubsystem::USimRootSubsystem(const FObjectInitializer& ObjectInitializer) : Super(ObjectInitializer) {}
DEFINE_VTABLE_PTR_HELPER_CTOR_NS(, USimRootSubsystem);
USimRootSubsystem::~USimRootSubsystem() {}
// ********** End Class USimRootSubsystem **********************************************************

// ********** Begin Registration *******************************************************************
#ifdef UHT_STATICS
#error UHT_STATICS already defined
#endif
#define UHT_STATICS Z_CompiledInDeferFile_FID_two_Source_BuildSim_Public_Sim_USimRootSubsystem_h__Script_BuildSim_Statics
struct UHT_STATICS
{
	static constexpr FClassRegisterCompiledInInfo ClassInfo[] = {
		{ Z_Construct_UClass_USimRootSubsystem, TEXT("USimRootSubsystem"), &Z_Registration_Info_UClass_USimRootSubsystem, CONSTRUCT_RELOAD_VERSION_INFO(FClassReloadVersionInfo, sizeof(USimRootSubsystem), 702601753U) },
	};
}; // UHT_STATICS 
static FRegisterCompiledInInfo Z_CompiledInDeferFile_FID_two_Source_BuildSim_Public_Sim_USimRootSubsystem_h__Script_BuildSim_5622167c8d041e564d0e3c249a15d9c46067d811{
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
