// Copyright Epic Games, Inc. All Rights Reserved.
/*===========================================================================
	Generated code exported from UnrealHeaderTool.
	DO NOT modify this manually! Edit the corresponding .h files instead!
===========================================================================*/

#include "UObject/GeneratedCppIncludes.h"
#include "Interaction/UPlacementComponent.h"
#include "GameplayTagContainer.h"

PRAGMA_DISABLE_DEPRECATION_WARNINGS
static_assert(!UE_WITH_CONSTINIT_UOBJECT, "This generated code can only be compiled with !UE_WITH_CONSTINIT_UOBJECT");
void EmptyLinkFunctionForGeneratedCodeUPlacementComponent() {}

// ********** Begin Cross Module References ********************************************************
COREUOBJECT_API UScriptStruct* Z_Construct_UScriptStruct_FVector(ETypeConstructPhase);
ENGINE_API UClass* Z_Construct_UClass_UActorComponent(ETypeConstructPhase);
GAMEPLAYTAGS_API UScriptStruct* Z_Construct_UScriptStruct_FGameplayTag(ETypeConstructPhase);
// ********** End Cross Module References **********************************************************

// ********** Begin Same Module References *********************************************************
UPackage* Z_Construct_UPackage__Script_BuildSim(ETypeConstructPhase);
BUILDSIM_API UEnum* Z_Construct_UEnum_BuildSim_EPlacementMode(ETypeConstructPhase);
BUILDSIM_API UFunction* Z_Construct_UDelegateFunction_BuildSim_OnPlacementBuildingPlaced__DelegateSignature(ETypeConstructPhase);
BUILDSIM_API UFunction* Z_Construct_UDelegateFunction_BuildSim_OnToolChanged__DelegateSignature(ETypeConstructPhase);
BUILDSIM_API UClass* Z_Construct_UClass_UPlacementComponent(ETypeConstructPhase);
BUILDSIM_API UClass* Z_Construct_UClass_UBuildingSubsystem(ETypeConstructPhase);
BUILDSIM_API UClass* Z_Construct_UClass_UPlacementComponent(ETypeConstructPhase);
BUILDSIM_API UClass* Z_Construct_UClass_USimRootSubsystem(ETypeConstructPhase);
// ********** End Same Module References ***********************************************************
#define UHT_STRUCT_BASE(INIT) UE::CodeGen::ConstInit::TCompiledInObjectPtr<const FStructBaseChain>(UE::Private::AsStructBaseChain(INIT))

// ********** Begin Delegate FOnToolChanged ********************************************************
#ifdef UHT_STATICS
#error UHT_STATICS already defined
#endif
#define UHT_STATICS Z_Construct_UDelegateFunction_BuildSim_OnToolChanged__DelegateSignature_Statics
struct UHT_STATICS
{
	struct _Script_BuildSim_eventOnToolChanged_Parms
	{
		FGameplayTag NewTool;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Type_MetaData[] = {
		{ "ModuleRelativePath", "Public/Interaction/UPlacementComponent.h" },
	};
#endif // WITH_METADATA

// ********** Begin Delegate FOnToolChanged constinit property declarations ************************
	static const UECodeGen_Private::FStructPropertyParams NewProp_NewTool;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
// ********** End Delegate FOnToolChanged constinit property declarations **************************
	static const UECodeGen_Private::FDelegateFunctionParams FuncParams;
};

// ********** Begin Delegate FOnToolChanged Property Definitions ***********************************
const UECodeGen_Private::FStructPropertyParams UHT_STATICS::NewProp_NewTool = { "NewTool", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Struct, nullptr, nullptr, 1, STRUCT_OFFSET(_Script_BuildSim_eventOnToolChanged_Parms, NewTool), Z_Construct_UScriptStruct_FGameplayTag, METADATA_PARAMS(0, nullptr) }; // 63c9638e64e309ea70a1c1e4688171f6669f0b1b
const UECodeGen_Private::FPropertyParamsBase* const UHT_STATICS::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_NewTool,
};
static_assert(UE_ARRAY_COUNT(UHT_STATICS::PropPointers) < 2048);
// ********** End Delegate FOnToolChanged Property Definitions *************************************
const UECodeGen_Private::FDelegateFunctionParams UHT_STATICS::FuncParams = { { (FTypeConstructFunc*)Z_Construct_UPackage__Script_BuildSim, nullptr, "OnToolChanged__DelegateSignature", UHT_STATICS::PropPointers, UE_ARRAY_COUNT(UHT_STATICS::PropPointers), DataSizeOf<UHT_STATICS::_Script_BuildSim_eventOnToolChanged_Parms>(), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x00130000, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(UHT_STATICS::Type_MetaData), UHT_STATICS::Type_MetaData)},  };
static_assert(sizeof(UHT_STATICS::_Script_BuildSim_eventOnToolChanged_Parms) < MAX_uint16);
UFunction* Z_Construct_UDelegateFunction_BuildSim_OnToolChanged__DelegateSignature(ETypeConstructPhase Phase)
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUDelegateFunction(&ReturnFunction, UHT_STATICS::FuncParams);
	}
	return ReturnFunction;
}
#undef UHT_STATICS
// ********** End Delegate FOnToolChanged **********************************************************

// ********** Begin Delegate FOnPlacementBuildingPlaced ********************************************
#ifdef UHT_STATICS
#error UHT_STATICS already defined
#endif
#define UHT_STATICS Z_Construct_UDelegateFunction_BuildSim_OnPlacementBuildingPlaced__DelegateSignature_Statics
struct UHT_STATICS
{
	struct _Script_BuildSim_eventOnPlacementBuildingPlaced_Parms
	{
		int32 NewBuildingId;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Type_MetaData[] = {
		{ "ModuleRelativePath", "Public/Interaction/UPlacementComponent.h" },
	};
#endif // WITH_METADATA

// ********** Begin Delegate FOnPlacementBuildingPlaced constinit property declarations ************
	static const UECodeGen_Private::FIntPropertyParams NewProp_NewBuildingId;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
// ********** End Delegate FOnPlacementBuildingPlaced constinit property declarations **************
	static const UECodeGen_Private::FDelegateFunctionParams FuncParams;
};

// ********** Begin Delegate FOnPlacementBuildingPlaced Property Definitions ***********************
const UECodeGen_Private::FIntPropertyParams UHT_STATICS::NewProp_NewBuildingId = { "NewBuildingId", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Int, nullptr, nullptr, 1, STRUCT_OFFSET(_Script_BuildSim_eventOnPlacementBuildingPlaced_Parms, NewBuildingId), METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FPropertyParamsBase* const UHT_STATICS::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_NewBuildingId,
};
static_assert(UE_ARRAY_COUNT(UHT_STATICS::PropPointers) < 2048);
// ********** End Delegate FOnPlacementBuildingPlaced Property Definitions *************************
const UECodeGen_Private::FDelegateFunctionParams UHT_STATICS::FuncParams = { { (FTypeConstructFunc*)Z_Construct_UPackage__Script_BuildSim, nullptr, "OnPlacementBuildingPlaced__DelegateSignature", UHT_STATICS::PropPointers, UE_ARRAY_COUNT(UHT_STATICS::PropPointers), DataSizeOf<UHT_STATICS::_Script_BuildSim_eventOnPlacementBuildingPlaced_Parms>(), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x00130000, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(UHT_STATICS::Type_MetaData), UHT_STATICS::Type_MetaData)},  };
static_assert(sizeof(UHT_STATICS::_Script_BuildSim_eventOnPlacementBuildingPlaced_Parms) < MAX_uint16);
UFunction* Z_Construct_UDelegateFunction_BuildSim_OnPlacementBuildingPlaced__DelegateSignature(ETypeConstructPhase Phase)
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUDelegateFunction(&ReturnFunction, UHT_STATICS::FuncParams);
	}
	return ReturnFunction;
}
#undef UHT_STATICS
// ********** End Delegate FOnPlacementBuildingPlaced **********************************************

// ********** Begin Enum EPlacementMode ************************************************************
#ifdef UHT_STATICS
#error UHT_STATICS already defined
#endif
#define UHT_STATICS Z_Construct_UEnum_BuildSim_EPlacementMode_Statics
template<> BUILDSIM_NON_ATTRIBUTED_API UEnum* StaticEnum<EPlacementMode>()
{
	return Z_Construct_UEnum_BuildSim_EPlacementMode(ETypeConstructPhase::Outer);
}
struct UHT_STATICS
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Type_MetaData[] = {
		{ "BlueprintType", "true" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Interaction modes. */" },
#endif
		{ "ConnectBelt.Comment", "/** Connecting a belt: click building A, drag, release on building B. */" },
		{ "ConnectBelt.DisplayName", "Connect Belt" },
		{ "ConnectBelt.Name", "EPlacementMode::ConnectBelt" },
		{ "ConnectBelt.ToolTip", "Connecting a belt: click building A, drag, release on building B." },
		{ "ModuleRelativePath", "Public/Interaction/UPlacementComponent.h" },
		{ "None.DisplayName", "None" },
		{ "None.Name", "EPlacementMode::None" },
		{ "PlaceBuilding.Comment", "/** Placing a building: click ground to drop it. */" },
		{ "PlaceBuilding.DisplayName", "Place Building" },
		{ "PlaceBuilding.Name", "EPlacementMode::PlaceBuilding" },
		{ "PlaceBuilding.ToolTip", "Placing a building: click ground to drop it." },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Interaction modes." },
#endif
	};
#endif // WITH_METADATA
	static constexpr UECodeGen_Private::FEnumeratorParam Enumerators[] = {
		{ "EPlacementMode::None", (int64)EPlacementMode::None },
		{ "EPlacementMode::PlaceBuilding", (int64)EPlacementMode::PlaceBuilding },
		{ "EPlacementMode::ConnectBelt", (int64)EPlacementMode::ConnectBelt },
	};
	static const UECodeGen_Private::FEnumParams EnumParams;
}; // struct UHT_STATICS 
const UECodeGen_Private::FEnumParams UHT_STATICS::EnumParams = {
	(FTypeConstructFunc*)Z_Construct_UPackage__Script_BuildSim,
	nullptr,
	"EPlacementMode",
	"EPlacementMode",
	UHT_STATICS::Enumerators,
	RF_Public|RF_Transient|RF_MarkAsNative,
	UE_ARRAY_COUNT(UHT_STATICS::Enumerators),
	EEnumFlags::None,
	(uint8)UEnum::ECppForm::EnumClass,
	(uint8)UEnum::EUnderlyingType::uint8,
	METADATA_PARAMS(UE_ARRAY_COUNT(UHT_STATICS::Type_MetaData), UHT_STATICS::Type_MetaData)
};
static FEnumRegistrationInfo ZRIE_EPlacementMode;
UEnum* Z_Construct_UEnum_BuildSim_EPlacementMode(ETypeConstructPhase Phase)
{
	if (Phase == ETypeConstructPhase::Outer)
	{
		if (!ZRIE_EPlacementMode.OuterSingleton)
		{
			ZRIE_EPlacementMode.OuterSingleton = GetStaticEnum(Z_Construct_UEnum_BuildSim_EPlacementMode, (UObject*)Z_Construct_UPackage__Script_BuildSim(ETypeConstructPhase::Outer), TEXT("EPlacementMode"));
		}
		return ZRIE_EPlacementMode.OuterSingleton;
	}
	if (!ZRIE_EPlacementMode.InnerSingleton)
	{
		UECodeGen_Private::ConstructUEnum(ZRIE_EPlacementMode.InnerSingleton, UHT_STATICS::EnumParams);
	}
	return ZRIE_EPlacementMode.InnerSingleton;
}
#undef UHT_STATICS
// ********** End Enum EPlacementMode **************************************************************

// ********** Begin Class UPlacementComponent Function GetActiveTool *******************************
#ifdef UHT_STATICS
#error UHT_STATICS already defined
#endif
#define UHT_STATICS Z_Construct_UFunction_UPlacementComponent_GetActiveTool_Statics
struct UHT_STATICS
{
	struct PlacementComponent_eventGetActiveTool_Parms
	{
		FGameplayTag ReturnValue;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Type_MetaData[] = {
		{ "Category", "Sim|Placement" },
		{ "ModuleRelativePath", "Public/Interaction/UPlacementComponent.h" },
	};
#endif // WITH_METADATA

// ********** Begin Function GetActiveTool constinit property declarations *************************
	static const UECodeGen_Private::FStructPropertyParams NewProp_ReturnValue;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
// ********** End Function GetActiveTool constinit property declarations ***************************
	static const UECodeGen_Private::FFunctionParams FuncParams;
};

// ********** Begin Function GetActiveTool Property Definitions ************************************
const UECodeGen_Private::FStructPropertyParams UHT_STATICS::NewProp_ReturnValue = { "ReturnValue", nullptr, (EPropertyFlags)0x0010000000000580, UECodeGen_Private::EPropertyGenFlags::Struct, nullptr, nullptr, 1, STRUCT_OFFSET(PlacementComponent_eventGetActiveTool_Parms, ReturnValue), Z_Construct_UScriptStruct_FGameplayTag, METADATA_PARAMS(0, nullptr) }; // 63c9638e64e309ea70a1c1e4688171f6669f0b1b
const UECodeGen_Private::FPropertyParamsBase* const UHT_STATICS::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_ReturnValue,
};
static_assert(UE_ARRAY_COUNT(UHT_STATICS::PropPointers) < 2048);
// ********** End Function GetActiveTool Property Definitions **************************************
const UECodeGen_Private::FFunctionParams UHT_STATICS::FuncParams = { { (FTypeConstructFunc*)Z_Construct_UClass_UPlacementComponent, nullptr, "GetActiveTool", UHT_STATICS::PropPointers, UE_ARRAY_COUNT(UHT_STATICS::PropPointers), DataSizeOf<UHT_STATICS::PlacementComponent_eventGetActiveTool_Parms>(), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x54020401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(UHT_STATICS::Type_MetaData), UHT_STATICS::Type_MetaData)},  };
static_assert(sizeof(UHT_STATICS::PlacementComponent_eventGetActiveTool_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_UPlacementComponent_GetActiveTool(ETypeConstructPhase Phase)
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, UHT_STATICS::FuncParams);
	}
	return ReturnFunction;
}
#undef UHT_STATICS
DEFINE_FUNCTION(UPlacementComponent::execGetActiveTool)
{
	P_FINISH;
	P_NATIVE_BEGIN;
	*(FGameplayTag*)Z_Param__Result=P_THIS->GetActiveTool();
	P_NATIVE_END;
}
// ********** End Class UPlacementComponent Function GetActiveTool *********************************

// ********** Begin Class UPlacementComponent Function GetCursorGroundLocation *********************
#ifdef UHT_STATICS
#error UHT_STATICS already defined
#endif
#define UHT_STATICS Z_Construct_UFunction_UPlacementComponent_GetCursorGroundLocation_Statics
struct UHT_STATICS
{
	struct PlacementComponent_eventGetCursorGroundLocation_Parms
	{
		FVector ReturnValue;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Type_MetaData[] = {
		{ "Category", "Sim|Placement" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Current mouse ground position (for preview placement). */" },
#endif
		{ "ModuleRelativePath", "Public/Interaction/UPlacementComponent.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Current mouse ground position (for preview placement)." },
#endif
	};
#endif // WITH_METADATA

// ********** Begin Function GetCursorGroundLocation constinit property declarations ***************
	static const UECodeGen_Private::FStructPropertyParams NewProp_ReturnValue;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
// ********** End Function GetCursorGroundLocation constinit property declarations *****************
	static const UECodeGen_Private::FFunctionParams FuncParams;
};

// ********** Begin Function GetCursorGroundLocation Property Definitions **************************
const UECodeGen_Private::FStructPropertyParams UHT_STATICS::NewProp_ReturnValue = { "ReturnValue", nullptr, (EPropertyFlags)0x0010000000000580, UECodeGen_Private::EPropertyGenFlags::Struct, nullptr, nullptr, 1, STRUCT_OFFSET(PlacementComponent_eventGetCursorGroundLocation_Parms, ReturnValue), Z_Construct_UScriptStruct_FVector, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FPropertyParamsBase* const UHT_STATICS::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_ReturnValue,
};
static_assert(UE_ARRAY_COUNT(UHT_STATICS::PropPointers) < 2048);
// ********** End Function GetCursorGroundLocation Property Definitions ****************************
const UECodeGen_Private::FFunctionParams UHT_STATICS::FuncParams = { { (FTypeConstructFunc*)Z_Construct_UClass_UPlacementComponent, nullptr, "GetCursorGroundLocation", UHT_STATICS::PropPointers, UE_ARRAY_COUNT(UHT_STATICS::PropPointers), DataSizeOf<UHT_STATICS::PlacementComponent_eventGetCursorGroundLocation_Parms>(), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x54820401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(UHT_STATICS::Type_MetaData), UHT_STATICS::Type_MetaData)},  };
static_assert(sizeof(UHT_STATICS::PlacementComponent_eventGetCursorGroundLocation_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_UPlacementComponent_GetCursorGroundLocation(ETypeConstructPhase Phase)
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, UHT_STATICS::FuncParams);
	}
	return ReturnFunction;
}
#undef UHT_STATICS
DEFINE_FUNCTION(UPlacementComponent::execGetCursorGroundLocation)
{
	P_FINISH;
	P_NATIVE_BEGIN;
	*(FVector*)Z_Param__Result=P_THIS->GetCursorGroundLocation();
	P_NATIVE_END;
}
// ********** End Class UPlacementComponent Function GetCursorGroundLocation ***********************

// ********** Begin Class UPlacementComponent Function GetDragSourceId *****************************
#ifdef UHT_STATICS
#error UHT_STATICS already defined
#endif
#define UHT_STATICS Z_Construct_UFunction_UPlacementComponent_GetDragSourceId_Statics
struct UHT_STATICS
{
	struct PlacementComponent_eventGetDragSourceId_Parms
	{
		int32 ReturnValue;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Type_MetaData[] = {
		{ "Category", "Sim|Placement" },
		{ "ModuleRelativePath", "Public/Interaction/UPlacementComponent.h" },
	};
#endif // WITH_METADATA

// ********** Begin Function GetDragSourceId constinit property declarations ***********************
	static const UECodeGen_Private::FIntPropertyParams NewProp_ReturnValue;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
// ********** End Function GetDragSourceId constinit property declarations *************************
	static const UECodeGen_Private::FFunctionParams FuncParams;
};

// ********** Begin Function GetDragSourceId Property Definitions **********************************
const UECodeGen_Private::FIntPropertyParams UHT_STATICS::NewProp_ReturnValue = { "ReturnValue", nullptr, (EPropertyFlags)0x0010000000000580, UECodeGen_Private::EPropertyGenFlags::Int, nullptr, nullptr, 1, STRUCT_OFFSET(PlacementComponent_eventGetDragSourceId_Parms, ReturnValue), METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FPropertyParamsBase* const UHT_STATICS::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_ReturnValue,
};
static_assert(UE_ARRAY_COUNT(UHT_STATICS::PropPointers) < 2048);
// ********** End Function GetDragSourceId Property Definitions ************************************
const UECodeGen_Private::FFunctionParams UHT_STATICS::FuncParams = { { (FTypeConstructFunc*)Z_Construct_UClass_UPlacementComponent, nullptr, "GetDragSourceId", UHT_STATICS::PropPointers, UE_ARRAY_COUNT(UHT_STATICS::PropPointers), DataSizeOf<UHT_STATICS::PlacementComponent_eventGetDragSourceId_Parms>(), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x54020401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(UHT_STATICS::Type_MetaData), UHT_STATICS::Type_MetaData)},  };
static_assert(sizeof(UHT_STATICS::PlacementComponent_eventGetDragSourceId_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_UPlacementComponent_GetDragSourceId(ETypeConstructPhase Phase)
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, UHT_STATICS::FuncParams);
	}
	return ReturnFunction;
}
#undef UHT_STATICS
DEFINE_FUNCTION(UPlacementComponent::execGetDragSourceId)
{
	P_FINISH;
	P_NATIVE_BEGIN;
	*(int32*)Z_Param__Result=P_THIS->GetDragSourceId();
	P_NATIVE_END;
}
// ********** End Class UPlacementComponent Function GetDragSourceId *******************************

// ********** Begin Class UPlacementComponent Function GetMode *************************************
#ifdef UHT_STATICS
#error UHT_STATICS already defined
#endif
#define UHT_STATICS Z_Construct_UFunction_UPlacementComponent_GetMode_Statics
struct UHT_STATICS
{
	struct PlacementComponent_eventGetMode_Parms
	{
		EPlacementMode ReturnValue;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Type_MetaData[] = {
		{ "Category", "Sim|Placement" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "//~ State queries for the UI / preview\n" },
#endif
		{ "ModuleRelativePath", "Public/Interaction/UPlacementComponent.h" },
	};
#endif // WITH_METADATA

// ********** Begin Function GetMode constinit property declarations *******************************
	static const UECodeGen_Private::FBytePropertyParams NewProp_ReturnValue_Underlying;
	static const UECodeGen_Private::FEnumPropertyParams NewProp_ReturnValue;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
// ********** End Function GetMode constinit property declarations *********************************
	static const UECodeGen_Private::FFunctionParams FuncParams;
};

// ********** Begin Function GetMode Property Definitions ******************************************
const UECodeGen_Private::FBytePropertyParams UHT_STATICS::NewProp_ReturnValue_Underlying = { "UnderlyingType", nullptr, (EPropertyFlags)0x0000000000000000, UECodeGen_Private::EPropertyGenFlags::Byte, nullptr, nullptr, 1, 0, nullptr, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FEnumPropertyParams UHT_STATICS::NewProp_ReturnValue = { "ReturnValue", nullptr, (EPropertyFlags)0x0010000000000580, UECodeGen_Private::EPropertyGenFlags::Enum, nullptr, nullptr, 1, STRUCT_OFFSET(PlacementComponent_eventGetMode_Parms, ReturnValue), Z_Construct_UEnum_BuildSim_EPlacementMode, METADATA_PARAMS(0, nullptr) }; // 9549d238e4e95afae468c7c5de2b5e6817ed7edc
const UECodeGen_Private::FPropertyParamsBase* const UHT_STATICS::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_ReturnValue_Underlying,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_ReturnValue,
};
static_assert(UE_ARRAY_COUNT(UHT_STATICS::PropPointers) < 2048);
// ********** End Function GetMode Property Definitions ********************************************
const UECodeGen_Private::FFunctionParams UHT_STATICS::FuncParams = { { (FTypeConstructFunc*)Z_Construct_UClass_UPlacementComponent, nullptr, "GetMode", UHT_STATICS::PropPointers, UE_ARRAY_COUNT(UHT_STATICS::PropPointers), DataSizeOf<UHT_STATICS::PlacementComponent_eventGetMode_Parms>(), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x54020401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(UHT_STATICS::Type_MetaData), UHT_STATICS::Type_MetaData)},  };
static_assert(sizeof(UHT_STATICS::PlacementComponent_eventGetMode_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_UPlacementComponent_GetMode(ETypeConstructPhase Phase)
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, UHT_STATICS::FuncParams);
	}
	return ReturnFunction;
}
#undef UHT_STATICS
DEFINE_FUNCTION(UPlacementComponent::execGetMode)
{
	P_FINISH;
	P_NATIVE_BEGIN;
	*(EPlacementMode*)Z_Param__Result=P_THIS->GetMode();
	P_NATIVE_END;
}
// ********** End Class UPlacementComponent Function GetMode ***************************************

// ********** Begin Class UPlacementComponent Function IsDragging **********************************
#ifdef UHT_STATICS
#error UHT_STATICS already defined
#endif
#define UHT_STATICS Z_Construct_UFunction_UPlacementComponent_IsDragging_Statics
struct UHT_STATICS
{
	struct PlacementComponent_eventIsDragging_Parms
	{
		bool ReturnValue;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Type_MetaData[] = {
		{ "Category", "Sim|Placement" },
		{ "ModuleRelativePath", "Public/Interaction/UPlacementComponent.h" },
	};
#endif // WITH_METADATA

// ********** Begin Function IsDragging constinit property declarations ****************************
	static void NewProp_ReturnValue_SetBit(void* Obj)
	{
		((PlacementComponent_eventIsDragging_Parms*)Obj)->ReturnValue = 1;
	}
	static const UECodeGen_Private::FBoolPropertyParams NewProp_ReturnValue;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
// ********** End Function IsDragging constinit property declarations ******************************
	static const UECodeGen_Private::FFunctionParams FuncParams;
};

// ********** Begin Function IsDragging Property Definitions ***************************************
const UECodeGen_Private::FBoolPropertyParams UHT_STATICS::NewProp_ReturnValue = { "ReturnValue", nullptr, (EPropertyFlags)0x0010000000000580, UECodeGen_Private::EPropertyGenFlags::Bool | UECodeGen_Private::EPropertyGenFlags::NativeBool, nullptr, nullptr, 1, sizeof(bool), sizeof(PlacementComponent_eventIsDragging_Parms), &UHT_STATICS::NewProp_ReturnValue_SetBit, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FPropertyParamsBase* const UHT_STATICS::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_ReturnValue,
};
static_assert(UE_ARRAY_COUNT(UHT_STATICS::PropPointers) < 2048);
// ********** End Function IsDragging Property Definitions *****************************************
const UECodeGen_Private::FFunctionParams UHT_STATICS::FuncParams = { { (FTypeConstructFunc*)Z_Construct_UClass_UPlacementComponent, nullptr, "IsDragging", UHT_STATICS::PropPointers, UE_ARRAY_COUNT(UHT_STATICS::PropPointers), DataSizeOf<UHT_STATICS::PlacementComponent_eventIsDragging_Parms>(), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x54020401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(UHT_STATICS::Type_MetaData), UHT_STATICS::Type_MetaData)},  };
static_assert(sizeof(UHT_STATICS::PlacementComponent_eventIsDragging_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_UPlacementComponent_IsDragging(ETypeConstructPhase Phase)
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, UHT_STATICS::FuncParams);
	}
	return ReturnFunction;
}
#undef UHT_STATICS
DEFINE_FUNCTION(UPlacementComponent::execIsDragging)
{
	P_FINISH;
	P_NATIVE_BEGIN;
	*(bool*)Z_Param__Result=P_THIS->IsDragging();
	P_NATIVE_END;
}
// ********** End Class UPlacementComponent Function IsDragging ************************************

// ********** Begin Class UPlacementComponent Function SelectBeltTool ******************************
#ifdef UHT_STATICS
#error UHT_STATICS already defined
#endif
#define UHT_STATICS Z_Construct_UFunction_UPlacementComponent_SelectBeltTool_Statics
struct UHT_STATICS
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Type_MetaData[] = {
		{ "Category", "Sim|Placement" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Enters belt-connect mode (click A, drag, release on B). */" },
#endif
		{ "ModuleRelativePath", "Public/Interaction/UPlacementComponent.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Enters belt-connect mode (click A, drag, release on B)." },
#endif
	};
#endif // WITH_METADATA

// ********** Begin Function SelectBeltTool constinit property declarations ************************
// ********** End Function SelectBeltTool constinit property declarations **************************
	static const UECodeGen_Private::FFunctionParams FuncParams;
};
const UECodeGen_Private::FFunctionParams UHT_STATICS::FuncParams = { { (FTypeConstructFunc*)Z_Construct_UClass_UPlacementComponent, nullptr, "SelectBeltTool", nullptr, 0, 0, RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x04020401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(UHT_STATICS::Type_MetaData), UHT_STATICS::Type_MetaData)},  };
UFunction* Z_Construct_UFunction_UPlacementComponent_SelectBeltTool(ETypeConstructPhase Phase)
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, UHT_STATICS::FuncParams);
	}
	return ReturnFunction;
}
#undef UHT_STATICS
DEFINE_FUNCTION(UPlacementComponent::execSelectBeltTool)
{
	P_FINISH;
	P_NATIVE_BEGIN;
	P_THIS->SelectBeltTool();
	P_NATIVE_END;
}
// ********** End Class UPlacementComponent Function SelectBeltTool ********************************

// ********** Begin Class UPlacementComponent Function SelectBuilding ******************************
#ifdef UHT_STATICS
#error UHT_STATICS already defined
#endif
#define UHT_STATICS Z_Construct_UFunction_UPlacementComponent_SelectBuilding_Statics
struct UHT_STATICS
{
	struct PlacementComponent_eventSelectBuilding_Parms
	{
		FGameplayTag BuildingTag;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Type_MetaData[] = {
		{ "Category", "Sim|Placement" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Selects a building type to place (click ground to drop). */" },
#endif
		{ "ModuleRelativePath", "Public/Interaction/UPlacementComponent.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Selects a building type to place (click ground to drop)." },
#endif
	};
#endif // WITH_METADATA

// ********** Begin Function SelectBuilding constinit property declarations ************************
	static const UECodeGen_Private::FStructPropertyParams NewProp_BuildingTag;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
// ********** End Function SelectBuilding constinit property declarations **************************
	static const UECodeGen_Private::FFunctionParams FuncParams;
};

// ********** Begin Function SelectBuilding Property Definitions ***********************************
const UECodeGen_Private::FStructPropertyParams UHT_STATICS::NewProp_BuildingTag = { "BuildingTag", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Struct, nullptr, nullptr, 1, STRUCT_OFFSET(PlacementComponent_eventSelectBuilding_Parms, BuildingTag), Z_Construct_UScriptStruct_FGameplayTag, METADATA_PARAMS(0, nullptr) }; // 63c9638e64e309ea70a1c1e4688171f6669f0b1b
const UECodeGen_Private::FPropertyParamsBase* const UHT_STATICS::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_BuildingTag,
};
static_assert(UE_ARRAY_COUNT(UHT_STATICS::PropPointers) < 2048);
// ********** End Function SelectBuilding Property Definitions *************************************
const UECodeGen_Private::FFunctionParams UHT_STATICS::FuncParams = { { (FTypeConstructFunc*)Z_Construct_UClass_UPlacementComponent, nullptr, "SelectBuilding", UHT_STATICS::PropPointers, UE_ARRAY_COUNT(UHT_STATICS::PropPointers), DataSizeOf<UHT_STATICS::PlacementComponent_eventSelectBuilding_Parms>(), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x04020401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(UHT_STATICS::Type_MetaData), UHT_STATICS::Type_MetaData)},  };
static_assert(sizeof(UHT_STATICS::PlacementComponent_eventSelectBuilding_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_UPlacementComponent_SelectBuilding(ETypeConstructPhase Phase)
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, UHT_STATICS::FuncParams);
	}
	return ReturnFunction;
}
#undef UHT_STATICS
DEFINE_FUNCTION(UPlacementComponent::execSelectBuilding)
{
	P_GET_STRUCT(FGameplayTag,Z_Param_BuildingTag);
	P_FINISH;
	P_NATIVE_BEGIN;
	P_THIS->SelectBuilding(Z_Param_BuildingTag);
	P_NATIVE_END;
}
// ********** End Class UPlacementComponent Function SelectBuilding ********************************

// ********** Begin Class UPlacementComponent Function SelectNone **********************************
#ifdef UHT_STATICS
#error UHT_STATICS already defined
#endif
#define UHT_STATICS Z_Construct_UFunction_UPlacementComponent_SelectNone_Statics
struct UHT_STATICS
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Type_MetaData[] = {
		{ "Category", "Sim|Placement" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "//~ Tool selection (called by the toolbar widget)\n" },
#endif
		{ "ModuleRelativePath", "Public/Interaction/UPlacementComponent.h" },
	};
#endif // WITH_METADATA

// ********** Begin Function SelectNone constinit property declarations ****************************
// ********** End Function SelectNone constinit property declarations ******************************
	static const UECodeGen_Private::FFunctionParams FuncParams;
};
const UECodeGen_Private::FFunctionParams UHT_STATICS::FuncParams = { { (FTypeConstructFunc*)Z_Construct_UClass_UPlacementComponent, nullptr, "SelectNone", nullptr, 0, 0, RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x04020401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(UHT_STATICS::Type_MetaData), UHT_STATICS::Type_MetaData)},  };
UFunction* Z_Construct_UFunction_UPlacementComponent_SelectNone(ETypeConstructPhase Phase)
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, UHT_STATICS::FuncParams);
	}
	return ReturnFunction;
}
#undef UHT_STATICS
DEFINE_FUNCTION(UPlacementComponent::execSelectNone)
{
	P_FINISH;
	P_NATIVE_BEGIN;
	P_THIS->SelectNone();
	P_NATIVE_END;
}
// ********** End Class UPlacementComponent Function SelectNone ************************************

// ********** Begin Class UPlacementComponent ******************************************************
#ifdef UHT_STATICS
#error UHT_STATICS already defined
#endif
#define UHT_STATICS Z_Construct_UClass_UPlacementComponent_Statics
struct UHT_STATICS
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Type_MetaData[] = {
		{ "BlueprintSpawnableComponent", "" },
		{ "ClassGroupNames", "Sim" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/**\n * Player interaction state machine. Lives on the PlayerController.\n *\n * Drives the whole \"select tool -> click to build\" loop. The presentation\n * layer (preview mesh, toolbar highlight) subscribes to OnToolChanged; the\n * sim layer sees only the final Place/Connect calls. This keeps input\n * handling, sim mutation, and visuals in three separate buckets \xe2\x80\x94 exactly\n * the architecture rule we've held to since the skeleton.\n *\n * Tool selection:\n *   SetTool(BuildingTag) -> PlaceBuilding mode (click ground to place that type)\n *   SetTool(Belt tag)    -> ConnectBelt mode  (click A, drag, release on B)\n *\n * Belt drag is captured in one place: mouse-down picks the source building,\n * mouse-up picks the destination. While dragging we expose the in-flight\n * source id so a line preview can be drawn.\n */" },
#endif
		{ "IncludePath", "Interaction/UPlacementComponent.h" },
		{ "ModuleRelativePath", "Public/Interaction/UPlacementComponent.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Player interaction state machine. Lives on the PlayerController.\n\nDrives the whole \"select tool -> click to build\" loop. The presentation\nlayer (preview mesh, toolbar highlight) subscribes to OnToolChanged; the\nsim layer sees only the final Place/Connect calls. This keeps input\nhandling, sim mutation, and visuals in three separate buckets \xe2\x80\x94 exactly\nthe architecture rule we've held to since the skeleton.\n\nTool selection:\n  SetTool(BuildingTag) -> PlaceBuilding mode (click ground to place that type)\n  SetTool(Belt tag)    -> ConnectBelt mode  (click A, drag, release on B)\n\nBelt drag is captured in one place: mouse-down picks the source building,\nmouse-up picks the destination. While dragging we expose the in-flight\nsource id so a line preview can be drawn." },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_OnToolChanged_MetaData[] = {
		{ "Category", "Sim|Placement" },
		{ "ModuleRelativePath", "Public/Interaction/UPlacementComponent.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_OnPlacementBuildingPlaced_MetaData[] = {
		{ "Category", "Sim|Placement" },
		{ "ModuleRelativePath", "Public/Interaction/UPlacementComponent.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_Sim_MetaData[] = {
		{ "ModuleRelativePath", "Public/Interaction/UPlacementComponent.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_Buildings_MetaData[] = {
		{ "ModuleRelativePath", "Public/Interaction/UPlacementComponent.h" },
	};
#endif // WITH_METADATA

// ********** Begin Class UPlacementComponent constinit property declarations **********************
	static const UECodeGen_Private::FMulticastDelegatePropertyParams NewProp_OnToolChanged;
	static const UECodeGen_Private::FMulticastDelegatePropertyParams NewProp_OnPlacementBuildingPlaced;
	static const UECodeGen_Private::FObjectPropertyParams NewProp_Sim;
	static const UECodeGen_Private::FObjectPropertyParams NewProp_Buildings;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
// ********** End Class UPlacementComponent constinit property declarations ************************
	static constexpr UE::CodeGen::FClassNativeFunction Funcs[] = {
		{ .NameUTF8 = UTF8TEXT("GetActiveTool"), .Pointer = &UPlacementComponent::execGetActiveTool },
		{ .NameUTF8 = UTF8TEXT("GetCursorGroundLocation"), .Pointer = &UPlacementComponent::execGetCursorGroundLocation },
		{ .NameUTF8 = UTF8TEXT("GetDragSourceId"), .Pointer = &UPlacementComponent::execGetDragSourceId },
		{ .NameUTF8 = UTF8TEXT("GetMode"), .Pointer = &UPlacementComponent::execGetMode },
		{ .NameUTF8 = UTF8TEXT("IsDragging"), .Pointer = &UPlacementComponent::execIsDragging },
		{ .NameUTF8 = UTF8TEXT("SelectBeltTool"), .Pointer = &UPlacementComponent::execSelectBeltTool },
		{ .NameUTF8 = UTF8TEXT("SelectBuilding"), .Pointer = &UPlacementComponent::execSelectBuilding },
		{ .NameUTF8 = UTF8TEXT("SelectNone"), .Pointer = &UPlacementComponent::execSelectNone },
	};
	static FTypeConstructFunc* DependentSingletons[];
	static constexpr FClassFunctionLinkInfo FuncInfo[] = {
		{ &Z_Construct_UFunction_UPlacementComponent_GetActiveTool, "GetActiveTool" }, // 47c7b18a9d500fcbcb0a79ec2f147eba14c85b83
		{ &Z_Construct_UFunction_UPlacementComponent_GetCursorGroundLocation, "GetCursorGroundLocation" }, // c27877a59b7a7b5c339c423e23e757c6fccfd9c4
		{ &Z_Construct_UFunction_UPlacementComponent_GetDragSourceId, "GetDragSourceId" }, // ceea0ba6f3c7ec4b6faccc1abf75c97cc305630f
		{ &Z_Construct_UFunction_UPlacementComponent_GetMode, "GetMode" }, // 57e822a0821980f372db5f14026255cfed9e17b1
		{ &Z_Construct_UFunction_UPlacementComponent_IsDragging, "IsDragging" }, // a80abf3809458421b993d5b19ccc1e63b7161fe8
		{ &Z_Construct_UFunction_UPlacementComponent_SelectBeltTool, "SelectBeltTool" }, // cec4172c8397c381ed3d7a37b10624d60e431141
		{ &Z_Construct_UFunction_UPlacementComponent_SelectBuilding, "SelectBuilding" }, // 46ed61678ed83f4db4afe5c3814a47537365efb4
		{ &Z_Construct_UFunction_UPlacementComponent_SelectNone, "SelectNone" }, // e1235cb426e548da7ce1f4ac79f22ba85a42a192
	};
	static_assert(UE_ARRAY_COUNT(FuncInfo) < 2048);
	static constexpr FCppClassTypeInfoStatic StaticCppClassTypeInfo = {
		TCppClassTypeTraits<UPlacementComponent>::IsAbstract,
	};
	static const UECodeGen_Private::FClassParams ClassParams;
}; // struct UHT_STATICS

// ********** Begin Class UPlacementComponent Property Definitions *********************************
const UECodeGen_Private::FMulticastDelegatePropertyParams UHT_STATICS::NewProp_OnToolChanged = { "OnToolChanged", nullptr, (EPropertyFlags)0x0010000010080000, UECodeGen_Private::EPropertyGenFlags::InlineMulticastDelegate, nullptr, nullptr, 1, STRUCT_OFFSET(UPlacementComponent, OnToolChanged), Z_Construct_UDelegateFunction_BuildSim_OnToolChanged__DelegateSignature, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_OnToolChanged_MetaData), NewProp_OnToolChanged_MetaData) }; // 59b0e370c3dce735b36be58fc0dd4405e071eac7
const UECodeGen_Private::FMulticastDelegatePropertyParams UHT_STATICS::NewProp_OnPlacementBuildingPlaced = { "OnPlacementBuildingPlaced", nullptr, (EPropertyFlags)0x0010000010080000, UECodeGen_Private::EPropertyGenFlags::InlineMulticastDelegate, nullptr, nullptr, 1, STRUCT_OFFSET(UPlacementComponent, OnPlacementBuildingPlaced), Z_Construct_UDelegateFunction_BuildSim_OnPlacementBuildingPlaced__DelegateSignature, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_OnPlacementBuildingPlaced_MetaData), NewProp_OnPlacementBuildingPlaced_MetaData) }; // 80db172f04874d42eb364d9fa59fc41adb00c1d9
const UECodeGen_Private::FObjectPropertyParams UHT_STATICS::NewProp_Sim = { "Sim", nullptr, (EPropertyFlags)0x0040000000002000, UECodeGen_Private::EPropertyGenFlags::Object, nullptr, nullptr, 1, STRUCT_OFFSET(UPlacementComponent, Sim), Z_Construct_UClass_USimRootSubsystem, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_Sim_MetaData), NewProp_Sim_MetaData) };
const UECodeGen_Private::FObjectPropertyParams UHT_STATICS::NewProp_Buildings = { "Buildings", nullptr, (EPropertyFlags)0x0040000000002000, UECodeGen_Private::EPropertyGenFlags::Object, nullptr, nullptr, 1, STRUCT_OFFSET(UPlacementComponent, Buildings), Z_Construct_UClass_UBuildingSubsystem, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_Buildings_MetaData), NewProp_Buildings_MetaData) };
const UECodeGen_Private::FPropertyParamsBase* const UHT_STATICS::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_OnToolChanged,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_OnPlacementBuildingPlaced,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_Sim,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_Buildings,
};
static_assert(UE_ARRAY_COUNT(UHT_STATICS::PropPointers) < 2048);
// ********** End Class UPlacementComponent Property Definitions ***********************************
FTypeConstructFunc* UHT_STATICS::DependentSingletons[] = {
	(FTypeConstructFunc*)Z_Construct_UClass_UActorComponent,
	(FTypeConstructFunc*)Z_Construct_UPackage__Script_BuildSim,
};
static_assert(UE_ARRAY_COUNT(UHT_STATICS::DependentSingletons) < 16);
const UECodeGen_Private::FClassParams UHT_STATICS::ClassParams = {
	&Z_Construct_UClass_UPlacementComponent,
	"Engine",
	&StaticCppClassTypeInfo,
	DependentSingletons,
	FuncInfo,
	UHT_STATICS::PropPointers,
	nullptr,
	UE_ARRAY_COUNT(DependentSingletons),
	UE_ARRAY_COUNT(FuncInfo),
	UE_ARRAY_COUNT(UHT_STATICS::PropPointers),
	0,
	0x00A000A4u,
	METADATA_PARAMS(UE_ARRAY_COUNT(UHT_STATICS::Type_MetaData), UHT_STATICS::Type_MetaData)
};
static void UPlacementComponent_StaticRegisterNativesUPlacementComponent()
{
	UClass* Class = UPlacementComponent::StaticClass();
	FNativeFunctionRegistrar::RegisterFunctions(Class, 		MakeConstArrayView(UHT_STATICS::Funcs));
}
FClassRegistrationInfo Z_Registration_Info_UClass_UPlacementComponent;
UClass* Z_Construct_UClass_UPlacementComponent(ETypeConstructPhase Phase)
{
	if (Phase == ETypeConstructPhase::Inner)
	{
		using TClass = UPlacementComponent;
		if (!Z_Registration_Info_UClass_UPlacementComponent.InnerSingleton)
		{
			GetPrivateStaticClassBody(
				TClass::StaticPackage(),
				TEXT("PlacementComponent"),
				Z_Registration_Info_UClass_UPlacementComponent.InnerSingleton,
				UPlacementComponent_StaticRegisterNativesUPlacementComponent,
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
		return Z_Registration_Info_UClass_UPlacementComponent.InnerSingleton;
	}
	if (!Z_Registration_Info_UClass_UPlacementComponent.OuterSingleton)
	{
		UECodeGen_Private::ConstructUClass(Z_Registration_Info_UClass_UPlacementComponent.OuterSingleton, UHT_STATICS::ClassParams);
	}
	return Z_Registration_Info_UClass_UPlacementComponent.OuterSingleton;
}
#undef UHT_STATICS
DEFINE_VTABLE_PTR_HELPER_CTOR_NS(, UPlacementComponent);
UPlacementComponent::~UPlacementComponent() {}
// ********** End Class UPlacementComponent ********************************************************

// ********** Begin Registration *******************************************************************
#ifdef UHT_STATICS
#error UHT_STATICS already defined
#endif
#define UHT_STATICS Z_CompiledInDeferFile_FID_two_Source_BuildSim_Public_Interaction_UPlacementComponent_h__Script_BuildSim_Statics
struct UHT_STATICS
{
	static constexpr FEnumRegisterCompiledInInfo EnumInfo[] = {
		{ Z_Construct_UEnum_BuildSim_EPlacementMode, TEXT("EPlacementMode"), &ZRIE_EPlacementMode, CONSTRUCT_RELOAD_VERSION_INFO(FEnumReloadVersionInfo, 2504643128U) },
	};
	static constexpr FClassRegisterCompiledInInfo ClassInfo[] = {
		{ Z_Construct_UClass_UPlacementComponent, TEXT("UPlacementComponent"), &Z_Registration_Info_UClass_UPlacementComponent, CONSTRUCT_RELOAD_VERSION_INFO(FClassReloadVersionInfo, sizeof(UPlacementComponent), 3495648205U) },
	};
}; // UHT_STATICS 
static FRegisterCompiledInInfo Z_CompiledInDeferFile_FID_two_Source_BuildSim_Public_Interaction_UPlacementComponent_h__Script_BuildSim_ceb5f625e54e27ce1d45a31e0c57b7b036669ed3{
	TEXT("/Script/BuildSim"),
	UHT_STATICS::ClassInfo, UE_ARRAY_COUNT(UHT_STATICS::ClassInfo),
	nullptr, 0,
	UHT_STATICS::EnumInfo, UE_ARRAY_COUNT(UHT_STATICS::EnumInfo),
	nullptr, 0,
};
#undef UHT_STATICS
// ********** End Registration *********************************************************************
#undef UHT_STRUCT_BASE

PRAGMA_ENABLE_DEPRECATION_WARNINGS
