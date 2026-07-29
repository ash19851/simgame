// Copyright Epic Games, Inc. All Rights Reserved.
/*===========================================================================
	Generated code exported from UnrealHeaderTool.
	DO NOT modify this manually! Edit the corresponding .h files instead!
===========================================================================*/

#include "UObject/GeneratedCppIncludes.h"
#include "Sim/ULogisticsSubsystem.h"
#include "Engine/GameInstance.h"
#include "Sim/SimTypes.h"

PRAGMA_DISABLE_DEPRECATION_WARNINGS
static_assert(!UE_WITH_CONSTINIT_UOBJECT, "This generated code can only be compiled with !UE_WITH_CONSTINIT_UOBJECT");
void EmptyLinkFunctionForGeneratedCodeULogisticsSubsystem() {}

// ********** Begin Cross Module References ********************************************************
ENGINE_API UClass* Z_Construct_UClass_UGameInstanceSubsystem(ETypeConstructPhase);
// ********** End Cross Module References **********************************************************

// ********** Begin Same Module References *********************************************************
UPackage* Z_Construct_UPackage__Script_BuildSim(ETypeConstructPhase);
BUILDSIM_API UScriptStruct* Z_Construct_UScriptStruct_FLink(ETypeConstructPhase);
BUILDSIM_API UClass* Z_Construct_UClass_ULogisticsSubsystem(ETypeConstructPhase);
BUILDSIM_API UClass* Z_Construct_UClass_UBuildingSubsystem(ETypeConstructPhase);
BUILDSIM_API UClass* Z_Construct_UClass_ULogisticsSubsystem(ETypeConstructPhase);
// ********** End Same Module References ***********************************************************
#define UHT_STRUCT_BASE(INIT) UE::CodeGen::ConstInit::TCompiledInObjectPtr<const FStructBaseChain>(UE::Private::AsStructBaseChain(INIT))

// ********** Begin Class ULogisticsSubsystem Function Connect *************************************
#ifdef UHT_STATICS
#error UHT_STATICS already defined
#endif
#define UHT_STATICS Z_Construct_UFunction_ULogisticsSubsystem_Connect_Statics
struct UHT_STATICS
{
	struct LogisticsSubsystem_eventConnect_Parms
	{
		int32 From;
		int32 To;
		bool ReturnValue;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Type_MetaData[] = {
		{ "Category", "Sim" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/**\n\x09 * Creates a belt edge from A to B. A belt's geometry (length/speed) is\n\x09 * derived from the distance between buildings and the belt def's speed.\n\x09 */" },
#endif
		{ "ModuleRelativePath", "Public/Sim/ULogisticsSubsystem.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Creates a belt edge from A to B. A belt's geometry (length/speed) is\nderived from the distance between buildings and the belt def's speed." },
#endif
	};
#endif // WITH_METADATA

// ********** Begin Function Connect constinit property declarations *******************************
	static const UECodeGen_Private::FIntPropertyParams NewProp_From;
	static const UECodeGen_Private::FIntPropertyParams NewProp_To;
	static void NewProp_ReturnValue_SetBit(void* Obj)
	{
		((LogisticsSubsystem_eventConnect_Parms*)Obj)->ReturnValue = 1;
	}
	static const UECodeGen_Private::FBoolPropertyParams NewProp_ReturnValue;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
// ********** End Function Connect constinit property declarations *********************************
	static const UECodeGen_Private::FFunctionParams FuncParams;
};

// ********** Begin Function Connect Property Definitions ******************************************
const UECodeGen_Private::FIntPropertyParams UHT_STATICS::NewProp_From = { "From", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Int, nullptr, nullptr, 1, STRUCT_OFFSET(LogisticsSubsystem_eventConnect_Parms, From), METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FIntPropertyParams UHT_STATICS::NewProp_To = { "To", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Int, nullptr, nullptr, 1, STRUCT_OFFSET(LogisticsSubsystem_eventConnect_Parms, To), METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FBoolPropertyParams UHT_STATICS::NewProp_ReturnValue = { "ReturnValue", nullptr, (EPropertyFlags)0x0010000000000580, UECodeGen_Private::EPropertyGenFlags::Bool | UECodeGen_Private::EPropertyGenFlags::NativeBool, nullptr, nullptr, 1, sizeof(bool), sizeof(LogisticsSubsystem_eventConnect_Parms), &UHT_STATICS::NewProp_ReturnValue_SetBit, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FPropertyParamsBase* const UHT_STATICS::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_From,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_To,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_ReturnValue,
};
static_assert(UE_ARRAY_COUNT(UHT_STATICS::PropPointers) < 2048);
// ********** End Function Connect Property Definitions ********************************************
const UECodeGen_Private::FFunctionParams UHT_STATICS::FuncParams = { { (FTypeConstructFunc*)Z_Construct_UClass_ULogisticsSubsystem, nullptr, "Connect", UHT_STATICS::PropPointers, UE_ARRAY_COUNT(UHT_STATICS::PropPointers), DataSizeOf<UHT_STATICS::LogisticsSubsystem_eventConnect_Parms>(), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x04020401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(UHT_STATICS::Type_MetaData), UHT_STATICS::Type_MetaData)},  };
static_assert(sizeof(UHT_STATICS::LogisticsSubsystem_eventConnect_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_ULogisticsSubsystem_Connect(ETypeConstructPhase Phase)
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, UHT_STATICS::FuncParams);
	}
	return ReturnFunction;
}
#undef UHT_STATICS
DEFINE_FUNCTION(ULogisticsSubsystem::execConnect)
{
	P_GET_PROPERTY(FIntProperty,Z_Param_From);
	P_GET_PROPERTY(FIntProperty,Z_Param_To);
	P_FINISH;
	P_NATIVE_BEGIN;
	*(bool*)Z_Param__Result=P_THIS->Connect(Z_Param_From,Z_Param_To);
	P_NATIVE_END;
}
// ********** End Class ULogisticsSubsystem Function Connect ***************************************

// ********** Begin Class ULogisticsSubsystem Function Disconnect **********************************
#ifdef UHT_STATICS
#error UHT_STATICS already defined
#endif
#define UHT_STATICS Z_Construct_UFunction_ULogisticsSubsystem_Disconnect_Statics
struct UHT_STATICS
{
	struct LogisticsSubsystem_eventDisconnect_Parms
	{
		int32 From;
		int32 To;
		bool ReturnValue;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Type_MetaData[] = {
		{ "Category", "Sim" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Removes a belt edge and drops its items. */" },
#endif
		{ "ModuleRelativePath", "Public/Sim/ULogisticsSubsystem.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Removes a belt edge and drops its items." },
#endif
	};
#endif // WITH_METADATA

// ********** Begin Function Disconnect constinit property declarations ****************************
	static const UECodeGen_Private::FIntPropertyParams NewProp_From;
	static const UECodeGen_Private::FIntPropertyParams NewProp_To;
	static void NewProp_ReturnValue_SetBit(void* Obj)
	{
		((LogisticsSubsystem_eventDisconnect_Parms*)Obj)->ReturnValue = 1;
	}
	static const UECodeGen_Private::FBoolPropertyParams NewProp_ReturnValue;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
// ********** End Function Disconnect constinit property declarations ******************************
	static const UECodeGen_Private::FFunctionParams FuncParams;
};

// ********** Begin Function Disconnect Property Definitions ***************************************
const UECodeGen_Private::FIntPropertyParams UHT_STATICS::NewProp_From = { "From", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Int, nullptr, nullptr, 1, STRUCT_OFFSET(LogisticsSubsystem_eventDisconnect_Parms, From), METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FIntPropertyParams UHT_STATICS::NewProp_To = { "To", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Int, nullptr, nullptr, 1, STRUCT_OFFSET(LogisticsSubsystem_eventDisconnect_Parms, To), METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FBoolPropertyParams UHT_STATICS::NewProp_ReturnValue = { "ReturnValue", nullptr, (EPropertyFlags)0x0010000000000580, UECodeGen_Private::EPropertyGenFlags::Bool | UECodeGen_Private::EPropertyGenFlags::NativeBool, nullptr, nullptr, 1, sizeof(bool), sizeof(LogisticsSubsystem_eventDisconnect_Parms), &UHT_STATICS::NewProp_ReturnValue_SetBit, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FPropertyParamsBase* const UHT_STATICS::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_From,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_To,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_ReturnValue,
};
static_assert(UE_ARRAY_COUNT(UHT_STATICS::PropPointers) < 2048);
// ********** End Function Disconnect Property Definitions *****************************************
const UECodeGen_Private::FFunctionParams UHT_STATICS::FuncParams = { { (FTypeConstructFunc*)Z_Construct_UClass_ULogisticsSubsystem, nullptr, "Disconnect", UHT_STATICS::PropPointers, UE_ARRAY_COUNT(UHT_STATICS::PropPointers), DataSizeOf<UHT_STATICS::LogisticsSubsystem_eventDisconnect_Parms>(), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x04020401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(UHT_STATICS::Type_MetaData), UHT_STATICS::Type_MetaData)},  };
static_assert(sizeof(UHT_STATICS::LogisticsSubsystem_eventDisconnect_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_ULogisticsSubsystem_Disconnect(ETypeConstructPhase Phase)
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, UHT_STATICS::FuncParams);
	}
	return ReturnFunction;
}
#undef UHT_STATICS
DEFINE_FUNCTION(ULogisticsSubsystem::execDisconnect)
{
	P_GET_PROPERTY(FIntProperty,Z_Param_From);
	P_GET_PROPERTY(FIntProperty,Z_Param_To);
	P_FINISH;
	P_NATIVE_BEGIN;
	*(bool*)Z_Param__Result=P_THIS->Disconnect(Z_Param_From,Z_Param_To);
	P_NATIVE_END;
}
// ********** End Class ULogisticsSubsystem Function Disconnect ************************************

// ********** Begin Class ULogisticsSubsystem ******************************************************
#ifdef UHT_STATICS
#error UHT_STATICS already defined
#endif
#define UHT_STATICS Z_Construct_UClass_ULogisticsSubsystem_Statics
struct UHT_STATICS
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Type_MetaData[] = {
#if !UE_BUILD_SHIPPING
		{ "Comment", "/**\n * Continuous-position belt logistics.\n *\n * A belt is a directed edge from one building's output to another's input, but\n * unlike the old \"saturated\" abstraction, items now have a real position on\n * the belt and travel continuously. This produces:\n *   - visible flow (once a renderer is added)\n *   - emergent backpressure (downstream full -> belt stacks up)\n *   - the substrate for splitters/mergers/priority (Phase C)\n *\n * Per-tick algorithm (per belt):\n *   1. Advance every item by Speed*Dt, capped by the item ahead (gap = ItemSize).\n *   2. If the head item reaches the End, try to discharge it into the To\n *      building's buffer. If the buffer is full, leave it at End (head-of-line\n *      block) \xe2\x80\x94 items behind it will then stop one gap away on the next tick.\n *\n * Insertion: when the EconomySubsystem produces items in a building that has\n * outgoing belts, it calls PushItems() to load them onto the belt's tail.\n */" },
#endif
		{ "IncludePath", "Sim/ULogisticsSubsystem.h" },
		{ "ModuleRelativePath", "Public/Sim/ULogisticsSubsystem.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Continuous-position belt logistics.\n\nA belt is a directed edge from one building's output to another's input, but\nunlike the old \"saturated\" abstraction, items now have a real position on\nthe belt and travel continuously. This produces:\n  - visible flow (once a renderer is added)\n  - emergent backpressure (downstream full -> belt stacks up)\n  - the substrate for splitters/mergers/priority (Phase C)\n\nPer-tick algorithm (per belt):\n  1. Advance every item by Speed*Dt, capped by the item ahead (gap = ItemSize).\n  2. If the head item reaches the End, try to discharge it into the To\n     building's buffer. If the buffer is full, leave it at End (head-of-line\n     block) \xe2\x80\x94 items behind it will then stop one gap away on the next tick.\n\nInsertion: when the EconomySubsystem produces items in a building that has\noutgoing belts, it calls PushItems() to load them onto the belt's tail." },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_Buildings_MetaData[] = {
		{ "ModuleRelativePath", "Public/Sim/ULogisticsSubsystem.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_Links_MetaData[] = {
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Edge list (kept for compatibility / save / debug). */" },
#endif
		{ "ModuleRelativePath", "Public/Sim/ULogisticsSubsystem.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Edge list (kept for compatibility / save / debug)." },
#endif
	};
#endif // WITH_METADATA

// ********** Begin Class ULogisticsSubsystem constinit property declarations **********************
	static const UECodeGen_Private::FObjectPropertyParams NewProp_Buildings;
	static const UECodeGen_Private::FStructPropertyParams NewProp_Links_Inner;
	static const UECodeGen_Private::FArrayPropertyParams NewProp_Links;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
// ********** End Class ULogisticsSubsystem constinit property declarations ************************
	static constexpr UE::CodeGen::FClassNativeFunction Funcs[] = {
		{ .NameUTF8 = UTF8TEXT("Connect"), .Pointer = &ULogisticsSubsystem::execConnect },
		{ .NameUTF8 = UTF8TEXT("Disconnect"), .Pointer = &ULogisticsSubsystem::execDisconnect },
	};
	static FTypeConstructFunc* DependentSingletons[];
	static constexpr FClassFunctionLinkInfo FuncInfo[] = {
		{ &Z_Construct_UFunction_ULogisticsSubsystem_Connect, "Connect" }, // d7a3a647aecd8038c836244deab7e21fdd2c8377
		{ &Z_Construct_UFunction_ULogisticsSubsystem_Disconnect, "Disconnect" }, // 5b27d50e5e40bce6afb0680e75ba8b4afc4fe250
	};
	static_assert(UE_ARRAY_COUNT(FuncInfo) < 2048);
	static constexpr FCppClassTypeInfoStatic StaticCppClassTypeInfo = {
		TCppClassTypeTraits<ULogisticsSubsystem>::IsAbstract,
	};
	static const UECodeGen_Private::FClassParams ClassParams;
}; // struct UHT_STATICS

// ********** Begin Class ULogisticsSubsystem Property Definitions *********************************
const UECodeGen_Private::FObjectPropertyParams UHT_STATICS::NewProp_Buildings = { "Buildings", nullptr, (EPropertyFlags)0x0020080000002000, UECodeGen_Private::EPropertyGenFlags::Object, nullptr, nullptr, 1, STRUCT_OFFSET(ULogisticsSubsystem, Buildings), Z_Construct_UClass_UBuildingSubsystem, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_Buildings_MetaData), NewProp_Buildings_MetaData) };
const UECodeGen_Private::FStructPropertyParams UHT_STATICS::NewProp_Links_Inner = { "Links", nullptr, (EPropertyFlags)0x0000000000000000, UECodeGen_Private::EPropertyGenFlags::Struct, nullptr, nullptr, 1, 0, Z_Construct_UScriptStruct_FLink, METADATA_PARAMS(0, nullptr) }; // 2652bfe12a224b5870b5f37fb04313e1b3ce2722
const UECodeGen_Private::FArrayPropertyParams UHT_STATICS::NewProp_Links = { "Links", nullptr, (EPropertyFlags)0x0040000000000000, UECodeGen_Private::EPropertyGenFlags::Array, nullptr, nullptr, 1, STRUCT_OFFSET(ULogisticsSubsystem, Links), EArrayPropertyFlags::None, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_Links_MetaData), NewProp_Links_MetaData) }; // 2652bfe12a224b5870b5f37fb04313e1b3ce2722
const UECodeGen_Private::FPropertyParamsBase* const UHT_STATICS::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_Buildings,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_Links_Inner,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_Links,
};
static_assert(UE_ARRAY_COUNT(UHT_STATICS::PropPointers) < 2048);
// ********** End Class ULogisticsSubsystem Property Definitions ***********************************
FTypeConstructFunc* UHT_STATICS::DependentSingletons[] = {
	(FTypeConstructFunc*)Z_Construct_UClass_UGameInstanceSubsystem,
	(FTypeConstructFunc*)Z_Construct_UPackage__Script_BuildSim,
};
static_assert(UE_ARRAY_COUNT(UHT_STATICS::DependentSingletons) < 16);
const UECodeGen_Private::FClassParams UHT_STATICS::ClassParams = {
	&Z_Construct_UClass_ULogisticsSubsystem,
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
static void ULogisticsSubsystem_StaticRegisterNativesULogisticsSubsystem()
{
	UClass* Class = ULogisticsSubsystem::StaticClass();
	FNativeFunctionRegistrar::RegisterFunctions(Class, 		MakeConstArrayView(UHT_STATICS::Funcs));
}
FClassRegistrationInfo Z_Registration_Info_UClass_ULogisticsSubsystem;
UClass* Z_Construct_UClass_ULogisticsSubsystem(ETypeConstructPhase Phase)
{
	if (Phase == ETypeConstructPhase::Inner)
	{
		using TClass = ULogisticsSubsystem;
		if (!Z_Registration_Info_UClass_ULogisticsSubsystem.InnerSingleton)
		{
			GetPrivateStaticClassBody(
				TClass::StaticPackage(),
				TEXT("LogisticsSubsystem"),
				Z_Registration_Info_UClass_ULogisticsSubsystem.InnerSingleton,
				ULogisticsSubsystem_StaticRegisterNativesULogisticsSubsystem,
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
		return Z_Registration_Info_UClass_ULogisticsSubsystem.InnerSingleton;
	}
	if (!Z_Registration_Info_UClass_ULogisticsSubsystem.OuterSingleton)
	{
		UECodeGen_Private::ConstructUClass(Z_Registration_Info_UClass_ULogisticsSubsystem.OuterSingleton, UHT_STATICS::ClassParams);
	}
	return Z_Registration_Info_UClass_ULogisticsSubsystem.OuterSingleton;
}
#undef UHT_STATICS
ULogisticsSubsystem::ULogisticsSubsystem(const FObjectInitializer& ObjectInitializer) : Super(ObjectInitializer) {}
DEFINE_VTABLE_PTR_HELPER_CTOR_NS(, ULogisticsSubsystem);
ULogisticsSubsystem::~ULogisticsSubsystem() {}
// ********** End Class ULogisticsSubsystem ********************************************************

// ********** Begin Registration *******************************************************************
#ifdef UHT_STATICS
#error UHT_STATICS already defined
#endif
#define UHT_STATICS Z_CompiledInDeferFile_FID_two_Source_BuildSim_Public_Sim_ULogisticsSubsystem_h__Script_BuildSim_Statics
struct UHT_STATICS
{
	static constexpr FClassRegisterCompiledInInfo ClassInfo[] = {
		{ Z_Construct_UClass_ULogisticsSubsystem, TEXT("ULogisticsSubsystem"), &Z_Registration_Info_UClass_ULogisticsSubsystem, CONSTRUCT_RELOAD_VERSION_INFO(FClassReloadVersionInfo, sizeof(ULogisticsSubsystem), 3194801359U) },
	};
}; // UHT_STATICS 
static FRegisterCompiledInInfo Z_CompiledInDeferFile_FID_two_Source_BuildSim_Public_Sim_ULogisticsSubsystem_h__Script_BuildSim_c03e6fe2d330a5d5c5b85d4b6adf6942e95c047c{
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
