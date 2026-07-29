// Copyright Epic Games, Inc. All Rights Reserved.
/*===========================================================================
	Generated code exported from UnrealHeaderTool.
	DO NOT modify this manually! Edit the corresponding .h files instead!
===========================================================================*/

#include "UObject/GeneratedCppIncludes.h"
#include "Sim/USimBindingComponent.h"

PRAGMA_DISABLE_DEPRECATION_WARNINGS
static_assert(!UE_WITH_CONSTINIT_UOBJECT, "This generated code can only be compiled with !UE_WITH_CONSTINIT_UOBJECT");
void EmptyLinkFunctionForGeneratedCodeUSimBindingComponent() {}

// ********** Begin Cross Module References ********************************************************
ENGINE_API UClass* Z_Construct_UClass_UActorComponent(ETypeConstructPhase);
// ********** End Cross Module References **********************************************************

// ********** Begin Same Module References *********************************************************
UPackage* Z_Construct_UPackage__Script_BuildSim(ETypeConstructPhase);
BUILDSIM_API UFunction* Z_Construct_UDelegateFunction_BuildSim_OnBindingUpdated__DelegateSignature(ETypeConstructPhase);
BUILDSIM_API UClass* Z_Construct_UClass_USimBindingComponent(ETypeConstructPhase);
BUILDSIM_API UClass* Z_Construct_UClass_USimBindingComponent(ETypeConstructPhase);
BUILDSIM_API UClass* Z_Construct_UClass_USimRootSubsystem(ETypeConstructPhase);
// ********** End Same Module References ***********************************************************
#define UHT_STRUCT_BASE(INIT) UE::CodeGen::ConstInit::TCompiledInObjectPtr<const FStructBaseChain>(UE::Private::AsStructBaseChain(INIT))

// ********** Begin Delegate FOnBindingUpdated *****************************************************
#ifdef UHT_STATICS
#error UHT_STATICS already defined
#endif
#define UHT_STATICS Z_Construct_UDelegateFunction_BuildSim_OnBindingUpdated__DelegateSignature_Statics
struct UHT_STATICS
{
	struct _Script_BuildSim_eventOnBindingUpdated_Parms
	{
		USimBindingComponent* Component;
		int32 Id;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Type_MetaData[] = {
		{ "ModuleRelativePath", "Public/Sim/USimBindingComponent.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_Component_MetaData[] = {
		{ "EditInline", "true" },
	};
#endif // WITH_METADATA

// ********** Begin Delegate FOnBindingUpdated constinit property declarations *********************
	static const UECodeGen_Private::FObjectPropertyParams NewProp_Component;
	static const UECodeGen_Private::FIntPropertyParams NewProp_Id;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
// ********** End Delegate FOnBindingUpdated constinit property declarations ***********************
	static const UECodeGen_Private::FDelegateFunctionParams FuncParams;
};

// ********** Begin Delegate FOnBindingUpdated Property Definitions ********************************
const UECodeGen_Private::FObjectPropertyParams UHT_STATICS::NewProp_Component = { "Component", nullptr, (EPropertyFlags)0x0010000000080080, UECodeGen_Private::EPropertyGenFlags::Object, nullptr, nullptr, 1, STRUCT_OFFSET(_Script_BuildSim_eventOnBindingUpdated_Parms, Component), Z_Construct_UClass_USimBindingComponent, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_Component_MetaData), NewProp_Component_MetaData) };
const UECodeGen_Private::FIntPropertyParams UHT_STATICS::NewProp_Id = { "Id", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Int, nullptr, nullptr, 1, STRUCT_OFFSET(_Script_BuildSim_eventOnBindingUpdated_Parms, Id), METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FPropertyParamsBase* const UHT_STATICS::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_Component,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_Id,
};
static_assert(UE_ARRAY_COUNT(UHT_STATICS::PropPointers) < 2048);
// ********** End Delegate FOnBindingUpdated Property Definitions **********************************
const UECodeGen_Private::FDelegateFunctionParams UHT_STATICS::FuncParams = { { (FTypeConstructFunc*)Z_Construct_UPackage__Script_BuildSim, nullptr, "OnBindingUpdated__DelegateSignature", UHT_STATICS::PropPointers, UE_ARRAY_COUNT(UHT_STATICS::PropPointers), DataSizeOf<UHT_STATICS::_Script_BuildSim_eventOnBindingUpdated_Parms>(), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x00130000, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(UHT_STATICS::Type_MetaData), UHT_STATICS::Type_MetaData)},  };
static_assert(sizeof(UHT_STATICS::_Script_BuildSim_eventOnBindingUpdated_Parms) < MAX_uint16);
UFunction* Z_Construct_UDelegateFunction_BuildSim_OnBindingUpdated__DelegateSignature(ETypeConstructPhase Phase)
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUDelegateFunction(&ReturnFunction, UHT_STATICS::FuncParams);
	}
	return ReturnFunction;
}
#undef UHT_STATICS
// ********** End Delegate FOnBindingUpdated *******************************************************

// ********** Begin Class USimBindingComponent Function SyncFromSim ********************************
#ifdef UHT_STATICS
#error UHT_STATICS already defined
#endif
#define UHT_STATICS Z_Construct_UFunction_USimBindingComponent_SyncFromSim_Statics
struct UHT_STATICS
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Type_MetaData[] = {
		{ "Category", "Sim" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Pulls current state from the sim. Call from the owning Actor's Tick. */" },
#endif
		{ "ModuleRelativePath", "Public/Sim/USimBindingComponent.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Pulls current state from the sim. Call from the owning Actor's Tick." },
#endif
	};
#endif // WITH_METADATA

// ********** Begin Function SyncFromSim constinit property declarations ***************************
// ********** End Function SyncFromSim constinit property declarations *****************************
	static const UECodeGen_Private::FFunctionParams FuncParams;
};
const UECodeGen_Private::FFunctionParams UHT_STATICS::FuncParams = { { (FTypeConstructFunc*)Z_Construct_UClass_USimBindingComponent, nullptr, "SyncFromSim", nullptr, 0, 0, RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x04020401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(UHT_STATICS::Type_MetaData), UHT_STATICS::Type_MetaData)},  };
UFunction* Z_Construct_UFunction_USimBindingComponent_SyncFromSim(ETypeConstructPhase Phase)
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, UHT_STATICS::FuncParams);
	}
	return ReturnFunction;
}
#undef UHT_STATICS
DEFINE_FUNCTION(USimBindingComponent::execSyncFromSim)
{
	P_FINISH;
	P_NATIVE_BEGIN;
	P_THIS->SyncFromSim();
	P_NATIVE_END;
}
// ********** End Class USimBindingComponent Function SyncFromSim **********************************

// ********** Begin Class USimBindingComponent *****************************************************
#ifdef UHT_STATICS
#error UHT_STATICS already defined
#endif
#define UHT_STATICS Z_Construct_UClass_USimBindingComponent_Statics
struct UHT_STATICS
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Type_MetaData[] = {
		{ "BlueprintSpawnableComponent", "" },
		{ "ClassGroupNames", "Sim" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/**\n * Bridge between a sim building and its visual Actor.\n *\n * The Actor does NOT own gameplay state. On BeginPlay it registers its int32\n * with the sim and then just renders whatever the sim says. On each sim tick\n * the binding pulls fresh state and drives visuals (location, mesh, optional\n * progress). This is the only legitimate path from sim -> Actor.\n */" },
#endif
		{ "IncludePath", "Sim/USimBindingComponent.h" },
		{ "ModuleRelativePath", "Public/Sim/USimBindingComponent.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Bridge between a sim building and its visual Actor.\n\nThe Actor does NOT own gameplay state. On BeginPlay it registers its int32\nwith the sim and then just renders whatever the sim says. On each sim tick\nthe binding pulls fresh state and drives visuals (location, mesh, optional\nprogress). This is the only legitimate path from sim -> Actor." },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_BoundId_MetaData[] = {
		{ "Category", "Sim" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** The building this Actor represents. Set before the sim starts ticking. */" },
#endif
		{ "ExposeOnSpawn", "TRUE" },
		{ "ModuleRelativePath", "Public/Sim/USimBindingComponent.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "The building this Actor represents. Set before the sim starts ticking." },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_OnUpdated_MetaData[] = {
		{ "Category", "Sim" },
		{ "ModuleRelativePath", "Public/Sim/USimBindingComponent.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_Sim_MetaData[] = {
		{ "ModuleRelativePath", "Public/Sim/USimBindingComponent.h" },
	};
#endif // WITH_METADATA

// ********** Begin Class USimBindingComponent constinit property declarations *********************
	static const UECodeGen_Private::FIntPropertyParams NewProp_BoundId;
	static const UECodeGen_Private::FMulticastDelegatePropertyParams NewProp_OnUpdated;
	static const UECodeGen_Private::FObjectPropertyParams NewProp_Sim;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
// ********** End Class USimBindingComponent constinit property declarations ***********************
	static constexpr UE::CodeGen::FClassNativeFunction Funcs[] = {
		{ .NameUTF8 = UTF8TEXT("SyncFromSim"), .Pointer = &USimBindingComponent::execSyncFromSim },
	};
	static FTypeConstructFunc* DependentSingletons[];
	static constexpr FClassFunctionLinkInfo FuncInfo[] = {
		{ &Z_Construct_UFunction_USimBindingComponent_SyncFromSim, "SyncFromSim" }, // 8cade314655cd6c49b22d91f49265c064451f00f
	};
	static_assert(UE_ARRAY_COUNT(FuncInfo) < 2048);
	static constexpr FCppClassTypeInfoStatic StaticCppClassTypeInfo = {
		TCppClassTypeTraits<USimBindingComponent>::IsAbstract,
	};
	static const UECodeGen_Private::FClassParams ClassParams;
}; // struct UHT_STATICS

// ********** Begin Class USimBindingComponent Property Definitions ********************************
const UECodeGen_Private::FIntPropertyParams UHT_STATICS::NewProp_BoundId = { "BoundId", nullptr, (EPropertyFlags)0x0011000000000005, UECodeGen_Private::EPropertyGenFlags::Int, nullptr, nullptr, 1, STRUCT_OFFSET(USimBindingComponent, BoundId), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_BoundId_MetaData), NewProp_BoundId_MetaData) };
const UECodeGen_Private::FMulticastDelegatePropertyParams UHT_STATICS::NewProp_OnUpdated = { "OnUpdated", nullptr, (EPropertyFlags)0x0010000010080000, UECodeGen_Private::EPropertyGenFlags::InlineMulticastDelegate, nullptr, nullptr, 1, STRUCT_OFFSET(USimBindingComponent, OnUpdated), Z_Construct_UDelegateFunction_BuildSim_OnBindingUpdated__DelegateSignature, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_OnUpdated_MetaData), NewProp_OnUpdated_MetaData) }; // 4c020bd7e27e334176de3e4a0ac8f7bb968c14d8
const UECodeGen_Private::FObjectPropertyParams UHT_STATICS::NewProp_Sim = { "Sim", nullptr, (EPropertyFlags)0x0020080000002000, UECodeGen_Private::EPropertyGenFlags::Object, nullptr, nullptr, 1, STRUCT_OFFSET(USimBindingComponent, Sim), Z_Construct_UClass_USimRootSubsystem, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_Sim_MetaData), NewProp_Sim_MetaData) };
const UECodeGen_Private::FPropertyParamsBase* const UHT_STATICS::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_BoundId,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_OnUpdated,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_Sim,
};
static_assert(UE_ARRAY_COUNT(UHT_STATICS::PropPointers) < 2048);
// ********** End Class USimBindingComponent Property Definitions **********************************
FTypeConstructFunc* UHT_STATICS::DependentSingletons[] = {
	(FTypeConstructFunc*)Z_Construct_UClass_UActorComponent,
	(FTypeConstructFunc*)Z_Construct_UPackage__Script_BuildSim,
};
static_assert(UE_ARRAY_COUNT(UHT_STATICS::DependentSingletons) < 16);
const UECodeGen_Private::FClassParams UHT_STATICS::ClassParams = {
	&Z_Construct_UClass_USimBindingComponent,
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
static void USimBindingComponent_StaticRegisterNativesUSimBindingComponent()
{
	UClass* Class = USimBindingComponent::StaticClass();
	FNativeFunctionRegistrar::RegisterFunctions(Class, 		MakeConstArrayView(UHT_STATICS::Funcs));
}
FClassRegistrationInfo Z_Registration_Info_UClass_USimBindingComponent;
UClass* Z_Construct_UClass_USimBindingComponent(ETypeConstructPhase Phase)
{
	if (Phase == ETypeConstructPhase::Inner)
	{
		using TClass = USimBindingComponent;
		if (!Z_Registration_Info_UClass_USimBindingComponent.InnerSingleton)
		{
			GetPrivateStaticClassBody(
				TClass::StaticPackage(),
				TEXT("SimBindingComponent"),
				Z_Registration_Info_UClass_USimBindingComponent.InnerSingleton,
				USimBindingComponent_StaticRegisterNativesUSimBindingComponent,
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
		return Z_Registration_Info_UClass_USimBindingComponent.InnerSingleton;
	}
	if (!Z_Registration_Info_UClass_USimBindingComponent.OuterSingleton)
	{
		UECodeGen_Private::ConstructUClass(Z_Registration_Info_UClass_USimBindingComponent.OuterSingleton, UHT_STATICS::ClassParams);
	}
	return Z_Registration_Info_UClass_USimBindingComponent.OuterSingleton;
}
#undef UHT_STATICS
DEFINE_VTABLE_PTR_HELPER_CTOR_NS(, USimBindingComponent);
USimBindingComponent::~USimBindingComponent() {}
// ********** End Class USimBindingComponent *******************************************************

// ********** Begin Registration *******************************************************************
#ifdef UHT_STATICS
#error UHT_STATICS already defined
#endif
#define UHT_STATICS Z_CompiledInDeferFile_FID_two_Source_BuildSim_Public_Sim_USimBindingComponent_h__Script_BuildSim_Statics
struct UHT_STATICS
{
	static constexpr FClassRegisterCompiledInInfo ClassInfo[] = {
		{ Z_Construct_UClass_USimBindingComponent, TEXT("USimBindingComponent"), &Z_Registration_Info_UClass_USimBindingComponent, CONSTRUCT_RELOAD_VERSION_INFO(FClassReloadVersionInfo, sizeof(USimBindingComponent), 3684770103U) },
	};
}; // UHT_STATICS 
static FRegisterCompiledInInfo Z_CompiledInDeferFile_FID_two_Source_BuildSim_Public_Sim_USimBindingComponent_h__Script_BuildSim_b19490b4b9288d212d053b9adfdbd5be7c304291{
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
