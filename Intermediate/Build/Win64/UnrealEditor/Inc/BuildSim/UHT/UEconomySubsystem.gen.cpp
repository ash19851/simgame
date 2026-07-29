// Copyright Epic Games, Inc. All Rights Reserved.
/*===========================================================================
	Generated code exported from UnrealHeaderTool.
	DO NOT modify this manually! Edit the corresponding .h files instead!
===========================================================================*/

#include "UObject/GeneratedCppIncludes.h"
#include "Sim/UEconomySubsystem.h"
#include "Engine/GameInstance.h"

PRAGMA_DISABLE_DEPRECATION_WARNINGS
static_assert(!UE_WITH_CONSTINIT_UOBJECT, "This generated code can only be compiled with !UE_WITH_CONSTINIT_UOBJECT");
void EmptyLinkFunctionForGeneratedCodeUEconomySubsystem() {}

// ********** Begin Cross Module References ********************************************************
ENGINE_API UClass* Z_Construct_UClass_UGameInstanceSubsystem(ETypeConstructPhase);
// ********** End Cross Module References **********************************************************

// ********** Begin Same Module References *********************************************************
UPackage* Z_Construct_UPackage__Script_BuildSim(ETypeConstructPhase);
BUILDSIM_API UClass* Z_Construct_UClass_UEconomySubsystem(ETypeConstructPhase);
BUILDSIM_API UClass* Z_Construct_UClass_UBuildingSubsystem(ETypeConstructPhase);
BUILDSIM_API UClass* Z_Construct_UClass_UEconomySubsystem(ETypeConstructPhase);
BUILDSIM_API UClass* Z_Construct_UClass_ULogisticsSubsystem(ETypeConstructPhase);
// ********** End Same Module References ***********************************************************
#define UHT_STRUCT_BASE(INIT) UE::CodeGen::ConstInit::TCompiledInObjectPtr<const FStructBaseChain>(UE::Private::AsStructBaseChain(INIT))

// ********** Begin Class UEconomySubsystem ********************************************************
#ifdef UHT_STATICS
#error UHT_STATICS already defined
#endif
#define UHT_STATICS Z_Construct_UClass_UEconomySubsystem_Statics
struct UHT_STATICS
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Type_MetaData[] = {
#if !UE_BUILD_SHIPPING
		{ "Comment", "/**\n * Drives the production half of the economy: miners auto-harvest, factories\n * consume inputs and produce outputs over recipe time.\n *\n * Buffer model: every building holds a single combined buffer keyed by item\n * tag. Miners push into it; recipes pull from it; the logistics subsystem\n * moves items between buildings. Keeping buffers on the building (instead of\n * on the belt) keeps per-tick cost O(buildings), not O(items).\n */" },
#endif
		{ "IncludePath", "Sim/UEconomySubsystem.h" },
		{ "ModuleRelativePath", "Public/Sim/UEconomySubsystem.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Drives the production half of the economy: miners auto-harvest, factories\nconsume inputs and produce outputs over recipe time.\n\nBuffer model: every building holds a single combined buffer keyed by item\ntag. Miners push into it; recipes pull from it; the logistics subsystem\nmoves items between buildings. Keeping buffers on the building (instead of\non the belt) keeps per-tick cost O(buildings), not O(items)." },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_Buildings_MetaData[] = {
		{ "ModuleRelativePath", "Public/Sim/UEconomySubsystem.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_Logistics_MetaData[] = {
		{ "ModuleRelativePath", "Public/Sim/UEconomySubsystem.h" },
	};
#endif // WITH_METADATA

// ********** Begin Class UEconomySubsystem constinit property declarations ************************
	static const UECodeGen_Private::FObjectPropertyParams NewProp_Buildings;
	static const UECodeGen_Private::FObjectPropertyParams NewProp_Logistics;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
// ********** End Class UEconomySubsystem constinit property declarations **************************
	static FTypeConstructFunc* DependentSingletons[];
	static constexpr FCppClassTypeInfoStatic StaticCppClassTypeInfo = {
		TCppClassTypeTraits<UEconomySubsystem>::IsAbstract,
	};
	static const UECodeGen_Private::FClassParams ClassParams;
}; // struct UHT_STATICS

// ********** Begin Class UEconomySubsystem Property Definitions ***********************************
const UECodeGen_Private::FObjectPropertyParams UHT_STATICS::NewProp_Buildings = { "Buildings", nullptr, (EPropertyFlags)0x0020080000002000, UECodeGen_Private::EPropertyGenFlags::Object, nullptr, nullptr, 1, STRUCT_OFFSET(UEconomySubsystem, Buildings), Z_Construct_UClass_UBuildingSubsystem, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_Buildings_MetaData), NewProp_Buildings_MetaData) };
const UECodeGen_Private::FObjectPropertyParams UHT_STATICS::NewProp_Logistics = { "Logistics", nullptr, (EPropertyFlags)0x0020080000002000, UECodeGen_Private::EPropertyGenFlags::Object, nullptr, nullptr, 1, STRUCT_OFFSET(UEconomySubsystem, Logistics), Z_Construct_UClass_ULogisticsSubsystem, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_Logistics_MetaData), NewProp_Logistics_MetaData) };
const UECodeGen_Private::FPropertyParamsBase* const UHT_STATICS::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_Buildings,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_Logistics,
};
static_assert(UE_ARRAY_COUNT(UHT_STATICS::PropPointers) < 2048);
// ********** End Class UEconomySubsystem Property Definitions *************************************
FTypeConstructFunc* UHT_STATICS::DependentSingletons[] = {
	(FTypeConstructFunc*)Z_Construct_UClass_UGameInstanceSubsystem,
	(FTypeConstructFunc*)Z_Construct_UPackage__Script_BuildSim,
};
static_assert(UE_ARRAY_COUNT(UHT_STATICS::DependentSingletons) < 16);
const UECodeGen_Private::FClassParams UHT_STATICS::ClassParams = {
	&Z_Construct_UClass_UEconomySubsystem,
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
	0x000000A0u,
	METADATA_PARAMS(UE_ARRAY_COUNT(UHT_STATICS::Type_MetaData), UHT_STATICS::Type_MetaData)
};
FClassRegistrationInfo Z_Registration_Info_UClass_UEconomySubsystem;
UClass* Z_Construct_UClass_UEconomySubsystem(ETypeConstructPhase Phase)
{
	if (Phase == ETypeConstructPhase::Inner)
	{
		using TClass = UEconomySubsystem;
		if (!Z_Registration_Info_UClass_UEconomySubsystem.InnerSingleton)
		{
			GetPrivateStaticClassBody(
				TClass::StaticPackage(),
				TEXT("EconomySubsystem"),
				Z_Registration_Info_UClass_UEconomySubsystem.InnerSingleton,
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
		return Z_Registration_Info_UClass_UEconomySubsystem.InnerSingleton;
	}
	if (!Z_Registration_Info_UClass_UEconomySubsystem.OuterSingleton)
	{
		UECodeGen_Private::ConstructUClass(Z_Registration_Info_UClass_UEconomySubsystem.OuterSingleton, UHT_STATICS::ClassParams);
	}
	return Z_Registration_Info_UClass_UEconomySubsystem.OuterSingleton;
}
#undef UHT_STATICS
UEconomySubsystem::UEconomySubsystem(const FObjectInitializer& ObjectInitializer) : Super(ObjectInitializer) {}
DEFINE_VTABLE_PTR_HELPER_CTOR_NS(, UEconomySubsystem);
UEconomySubsystem::~UEconomySubsystem() {}
// ********** End Class UEconomySubsystem **********************************************************

// ********** Begin Registration *******************************************************************
#ifdef UHT_STATICS
#error UHT_STATICS already defined
#endif
#define UHT_STATICS Z_CompiledInDeferFile_FID_two_Source_BuildSim_Public_Sim_UEconomySubsystem_h__Script_BuildSim_Statics
struct UHT_STATICS
{
	static constexpr FClassRegisterCompiledInInfo ClassInfo[] = {
		{ Z_Construct_UClass_UEconomySubsystem, TEXT("UEconomySubsystem"), &Z_Registration_Info_UClass_UEconomySubsystem, CONSTRUCT_RELOAD_VERSION_INFO(FClassReloadVersionInfo, sizeof(UEconomySubsystem), 4199409649U) },
	};
}; // UHT_STATICS 
static FRegisterCompiledInInfo Z_CompiledInDeferFile_FID_two_Source_BuildSim_Public_Sim_UEconomySubsystem_h__Script_BuildSim_b9220642c4e7c317e72c8f9c295a5527bd2c3cdd{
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
