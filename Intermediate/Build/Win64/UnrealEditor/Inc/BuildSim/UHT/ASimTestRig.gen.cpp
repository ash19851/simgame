// Copyright Epic Games, Inc. All Rights Reserved.
/*===========================================================================
	Generated code exported from UnrealHeaderTool.
	DO NOT modify this manually! Edit the corresponding .h files instead!
===========================================================================*/

#include "UObject/GeneratedCppIncludes.h"
#include "Actor/ASimTestRig.h"

PRAGMA_DISABLE_DEPRECATION_WARNINGS
static_assert(!UE_WITH_CONSTINIT_UOBJECT, "This generated code can only be compiled with !UE_WITH_CONSTINIT_UOBJECT");
void EmptyLinkFunctionForGeneratedCodeASimTestRig() {}

// ********** Begin Cross Module References ********************************************************
ENGINE_API UClass* Z_Construct_UClass_AActor(ETypeConstructPhase);
// ********** End Cross Module References **********************************************************

// ********** Begin Same Module References *********************************************************
UPackage* Z_Construct_UPackage__Script_BuildSim(ETypeConstructPhase);
BUILDSIM_API UClass* Z_Construct_UClass_ASimTestRig(ETypeConstructPhase);
BUILDSIM_API UClass* Z_Construct_UClass_USimRootSubsystem(ETypeConstructPhase);
BUILDSIM_API UClass* Z_Construct_UClass_ASimTestRig(ETypeConstructPhase);
// ********** End Same Module References ***********************************************************
#define UHT_STRUCT_BASE(INIT) UE::CodeGen::ConstInit::TCompiledInObjectPtr<const FStructBaseChain>(UE::Private::AsStructBaseChain(INIT))

// ********** Begin Class ASimTestRig Function RunFlowTest *****************************************
#ifdef UHT_STATICS
#error UHT_STATICS already defined
#endif
#define UHT_STATICS Z_Construct_UFunction_ASimTestRig_RunFlowTest_Statics
struct UHT_STATICS
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Type_MetaData[] = {
		{ "Category", "Sim|Test" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Builds a continuous-flow demo: Miner -> long belt chain -> Sink.\n\x09 *  Sink has effectively infinite buffer, so items keep flowing and never\n\x09 *  back up \xe2\x80\x94 useful for visually verifying belt motion. */" },
#endif
		{ "ModuleRelativePath", "Public/Actor/ASimTestRig.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Builds a continuous-flow demo: Miner -> long belt chain -> Sink.\nSink has effectively infinite buffer, so items keep flowing and never\nback up \xe2\x80\x94 useful for visually verifying belt motion." },
#endif
	};
#endif // WITH_METADATA

// ********** Begin Function RunFlowTest constinit property declarations ***************************
// ********** End Function RunFlowTest constinit property declarations *****************************
	static const UECodeGen_Private::FFunctionParams FuncParams;
};
const UECodeGen_Private::FFunctionParams UHT_STATICS::FuncParams = { { (FTypeConstructFunc*)Z_Construct_UClass_ASimTestRig, nullptr, "RunFlowTest", nullptr, 0, 0, RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x04020401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(UHT_STATICS::Type_MetaData), UHT_STATICS::Type_MetaData)},  };
UFunction* Z_Construct_UFunction_ASimTestRig_RunFlowTest(ETypeConstructPhase Phase)
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, UHT_STATICS::FuncParams);
	}
	return ReturnFunction;
}
#undef UHT_STATICS
DEFINE_FUNCTION(ASimTestRig::execRunFlowTest)
{
	P_FINISH;
	P_NATIVE_BEGIN;
	P_THIS->RunFlowTest();
	P_NATIVE_END;
}
// ********** End Class ASimTestRig Function RunFlowTest *******************************************

// ********** Begin Class ASimTestRig Function RunTest *********************************************
#ifdef UHT_STATICS
#error UHT_STATICS already defined
#endif
#define UHT_STATICS Z_Construct_UFunction_ASimTestRig_RunTest_Statics
struct UHT_STATICS
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Type_MetaData[] = {
		{ "Category", "Sim|Test" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Builds a 3-node demo: Miner -> Belt -> Factory producing Ingots. */" },
#endif
		{ "ModuleRelativePath", "Public/Actor/ASimTestRig.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Builds a 3-node demo: Miner -> Belt -> Factory producing Ingots." },
#endif
	};
#endif // WITH_METADATA

// ********** Begin Function RunTest constinit property declarations *******************************
// ********** End Function RunTest constinit property declarations *********************************
	static const UECodeGen_Private::FFunctionParams FuncParams;
};
const UECodeGen_Private::FFunctionParams UHT_STATICS::FuncParams = { { (FTypeConstructFunc*)Z_Construct_UClass_ASimTestRig, nullptr, "RunTest", nullptr, 0, 0, RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x04020401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(UHT_STATICS::Type_MetaData), UHT_STATICS::Type_MetaData)},  };
UFunction* Z_Construct_UFunction_ASimTestRig_RunTest(ETypeConstructPhase Phase)
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, UHT_STATICS::FuncParams);
	}
	return ReturnFunction;
}
#undef UHT_STATICS
DEFINE_FUNCTION(ASimTestRig::execRunTest)
{
	P_FINISH;
	P_NATIVE_BEGIN;
	P_THIS->RunTest();
	P_NATIVE_END;
}
// ********** End Class ASimTestRig Function RunTest ***********************************************

// ********** Begin Class ASimTestRig **************************************************************
#ifdef UHT_STATICS
#error UHT_STATICS already defined
#endif
#define UHT_STATICS Z_Construct_UClass_ASimTestRig_Statics
struct UHT_STATICS
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Type_MetaData[] = {
#if !UE_BUILD_SHIPPING
		{ "Comment", "/**\n * Self-contained test harness. Place one in a level, press Play, then either\n *     - type `sim.test` in the console, or\n *     - call RunTest() from Blueprint\n * It builds a Miner -> Belt -> Factory line so you can watch production flow\n * and confirm the scheduler/subsystems are healthy.\n */" },
#endif
		{ "IncludePath", "Actor/ASimTestRig.h" },
		{ "ModuleRelativePath", "Public/Actor/ASimTestRig.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Self-contained test harness. Place one in a level, press Play, then either\n    - type `sim.test` in the console, or\n    - call RunTest() from Blueprint\nIt builds a Miner -> Belt -> Factory line so you can watch production flow\nand confirm the scheduler/subsystems are healthy." },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_Sim_MetaData[] = {
		{ "ModuleRelativePath", "Public/Actor/ASimTestRig.h" },
	};
#endif // WITH_METADATA

// ********** Begin Class ASimTestRig constinit property declarations ******************************
	static const UECodeGen_Private::FObjectPropertyParams NewProp_Sim;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
// ********** End Class ASimTestRig constinit property declarations ********************************
	static constexpr UE::CodeGen::FClassNativeFunction Funcs[] = {
		{ .NameUTF8 = UTF8TEXT("RunFlowTest"), .Pointer = &ASimTestRig::execRunFlowTest },
		{ .NameUTF8 = UTF8TEXT("RunTest"), .Pointer = &ASimTestRig::execRunTest },
	};
	static FTypeConstructFunc* DependentSingletons[];
	static constexpr FClassFunctionLinkInfo FuncInfo[] = {
		{ &Z_Construct_UFunction_ASimTestRig_RunFlowTest, "RunFlowTest" }, // 4054171032b2d7d8b3e2bfd3d49fe9d626ce00e2
		{ &Z_Construct_UFunction_ASimTestRig_RunTest, "RunTest" }, // 183ec869c1ae42eb743f3f07de1a0f2401ead32f
	};
	static_assert(UE_ARRAY_COUNT(FuncInfo) < 2048);
	static constexpr FCppClassTypeInfoStatic StaticCppClassTypeInfo = {
		TCppClassTypeTraits<ASimTestRig>::IsAbstract,
	};
	static const UECodeGen_Private::FClassParams ClassParams;
}; // struct UHT_STATICS

// ********** Begin Class ASimTestRig Property Definitions *****************************************
const UECodeGen_Private::FObjectPropertyParams UHT_STATICS::NewProp_Sim = { "Sim", nullptr, (EPropertyFlags)0x0020080000002000, UECodeGen_Private::EPropertyGenFlags::Object, nullptr, nullptr, 1, STRUCT_OFFSET(ASimTestRig, Sim), Z_Construct_UClass_USimRootSubsystem, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_Sim_MetaData), NewProp_Sim_MetaData) };
const UECodeGen_Private::FPropertyParamsBase* const UHT_STATICS::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_Sim,
};
static_assert(UE_ARRAY_COUNT(UHT_STATICS::PropPointers) < 2048);
// ********** End Class ASimTestRig Property Definitions *******************************************
FTypeConstructFunc* UHT_STATICS::DependentSingletons[] = {
	(FTypeConstructFunc*)Z_Construct_UClass_AActor,
	(FTypeConstructFunc*)Z_Construct_UPackage__Script_BuildSim,
};
static_assert(UE_ARRAY_COUNT(UHT_STATICS::DependentSingletons) < 16);
const UECodeGen_Private::FClassParams UHT_STATICS::ClassParams = {
	&Z_Construct_UClass_ASimTestRig,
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
	0x008000A4u,
	METADATA_PARAMS(UE_ARRAY_COUNT(UHT_STATICS::Type_MetaData), UHT_STATICS::Type_MetaData)
};
static void ASimTestRig_StaticRegisterNativesASimTestRig()
{
	UClass* Class = ASimTestRig::StaticClass();
	FNativeFunctionRegistrar::RegisterFunctions(Class, 		MakeConstArrayView(UHT_STATICS::Funcs));
}
FClassRegistrationInfo Z_Registration_Info_UClass_ASimTestRig;
UClass* Z_Construct_UClass_ASimTestRig(ETypeConstructPhase Phase)
{
	if (Phase == ETypeConstructPhase::Inner)
	{
		using TClass = ASimTestRig;
		if (!Z_Registration_Info_UClass_ASimTestRig.InnerSingleton)
		{
			GetPrivateStaticClassBody(
				TClass::StaticPackage(),
				TEXT("SimTestRig"),
				Z_Registration_Info_UClass_ASimTestRig.InnerSingleton,
				ASimTestRig_StaticRegisterNativesASimTestRig,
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
		return Z_Registration_Info_UClass_ASimTestRig.InnerSingleton;
	}
	if (!Z_Registration_Info_UClass_ASimTestRig.OuterSingleton)
	{
		UECodeGen_Private::ConstructUClass(Z_Registration_Info_UClass_ASimTestRig.OuterSingleton, UHT_STATICS::ClassParams);
	}
	return Z_Registration_Info_UClass_ASimTestRig.OuterSingleton;
}
#undef UHT_STATICS
DEFINE_VTABLE_PTR_HELPER_CTOR_NS(, ASimTestRig);
ASimTestRig::~ASimTestRig() {}
// ********** End Class ASimTestRig ****************************************************************

// ********** Begin Registration *******************************************************************
#ifdef UHT_STATICS
#error UHT_STATICS already defined
#endif
#define UHT_STATICS Z_CompiledInDeferFile_FID_two_Source_BuildSim_Public_Actor_ASimTestRig_h__Script_BuildSim_Statics
struct UHT_STATICS
{
	static constexpr FClassRegisterCompiledInInfo ClassInfo[] = {
		{ Z_Construct_UClass_ASimTestRig, TEXT("ASimTestRig"), &Z_Registration_Info_UClass_ASimTestRig, CONSTRUCT_RELOAD_VERSION_INFO(FClassReloadVersionInfo, sizeof(ASimTestRig), 797025826U) },
	};
}; // UHT_STATICS 
static FRegisterCompiledInInfo Z_CompiledInDeferFile_FID_two_Source_BuildSim_Public_Actor_ASimTestRig_h__Script_BuildSim_99318477fe2be7b75b2c9f6112d1c5d22c2067d1{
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
