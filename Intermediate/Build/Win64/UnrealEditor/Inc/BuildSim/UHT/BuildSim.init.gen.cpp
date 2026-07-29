// Copyright Epic Games, Inc. All Rights Reserved.
/*===========================================================================
	Generated code exported from UnrealHeaderTool.
	DO NOT modify this manually! Edit the corresponding .h files instead!
===========================================================================*/

#include "UObject/GeneratedCppIncludes.h"
PRAGMA_DISABLE_DEPRECATION_WARNINGS
void EmptyLinkFunctionForGeneratedCodeBuildSim_init() {}
static_assert(!UE_WITH_CONSTINIT_UOBJECT, "This generated code can only be compiled with !UE_WITH_CONSTINIT_OBJECT");
	BUILDSIM_API UFunction* Z_Construct_UDelegateFunction_BuildSim_OnBindingUpdated__DelegateSignature(ETypeConstructPhase);
	BUILDSIM_API UFunction* Z_Construct_UDelegateFunction_BuildSim_OnBuildingPlaced__DelegateSignature(ETypeConstructPhase);
	BUILDSIM_API UFunction* Z_Construct_UDelegateFunction_BuildSim_OnBuildingRemoved__DelegateSignature(ETypeConstructPhase);
	BUILDSIM_API UFunction* Z_Construct_UDelegateFunction_BuildSim_OnPlacementBuildingPlaced__DelegateSignature(ETypeConstructPhase);
	BUILDSIM_API UFunction* Z_Construct_UDelegateFunction_BuildSim_OnSimPausedChanged__DelegateSignature(ETypeConstructPhase);
	BUILDSIM_API UFunction* Z_Construct_UDelegateFunction_BuildSim_OnSimSpeedChanged__DelegateSignature(ETypeConstructPhase);
	BUILDSIM_API UFunction* Z_Construct_UDelegateFunction_BuildSim_OnSimTicked__DelegateSignature(ETypeConstructPhase);
	BUILDSIM_API UFunction* Z_Construct_UDelegateFunction_BuildSim_OnToolChanged__DelegateSignature(ETypeConstructPhase);
	static FPackageRegistrationInfo Z_Registration_Info_UPackage__Script_BuildSim;
	FORCENOINLINE UPackage* Z_Construct_UPackage__Script_BuildSim(ETypeConstructPhase)
	{
		if (!Z_Registration_Info_UPackage__Script_BuildSim.OuterSingleton)
		{
		static FTypeConstructFunc* SingletonFuncArray[] = {
			(FTypeConstructFunc*)Z_Construct_UDelegateFunction_BuildSim_OnBindingUpdated__DelegateSignature,
			(FTypeConstructFunc*)Z_Construct_UDelegateFunction_BuildSim_OnBuildingPlaced__DelegateSignature,
			(FTypeConstructFunc*)Z_Construct_UDelegateFunction_BuildSim_OnBuildingRemoved__DelegateSignature,
			(FTypeConstructFunc*)Z_Construct_UDelegateFunction_BuildSim_OnPlacementBuildingPlaced__DelegateSignature,
			(FTypeConstructFunc*)Z_Construct_UDelegateFunction_BuildSim_OnSimPausedChanged__DelegateSignature,
			(FTypeConstructFunc*)Z_Construct_UDelegateFunction_BuildSim_OnSimSpeedChanged__DelegateSignature,
			(FTypeConstructFunc*)Z_Construct_UDelegateFunction_BuildSim_OnSimTicked__DelegateSignature,
			(FTypeConstructFunc*)Z_Construct_UDelegateFunction_BuildSim_OnToolChanged__DelegateSignature,
		};
		static const UECodeGen_Private::FPackageParams PackageParams = {
			"/Script/BuildSim",
			SingletonFuncArray,
			UE_ARRAY_COUNT(SingletonFuncArray),
			PKG_CompiledIn | 0x00000000,
			0xE5C09E87,
			0xB3495947,
			METADATA_PARAMS(0, nullptr)
		};
		UECodeGen_Private::ConstructUPackage(Z_Registration_Info_UPackage__Script_BuildSim.OuterSingleton, PackageParams);
	}
	return Z_Registration_Info_UPackage__Script_BuildSim.OuterSingleton;
}
static FRegisterCompiledInInfo Z_CompiledInDeferPackage_UPackage__Script_BuildSim(Z_Construct_UPackage__Script_BuildSim, TEXT("/Script/BuildSim"), Z_Registration_Info_UPackage__Script_BuildSim, CONSTRUCT_RELOAD_VERSION_INFO(FPackageReloadVersionInfo, 0xE5C09E87, 0xB3495947));
PRAGMA_ENABLE_DEPRECATION_WARNINGS
