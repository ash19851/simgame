// Copyright Epic Games, Inc. All Rights Reserved.
/*===========================================================================
	Generated code exported from UnrealHeaderTool.
	DO NOT modify this manually! Edit the corresponding .h files instead!
===========================================================================*/

// IWYU pragma: private, include "Sim/Data/URecipeDataAsset.h"

#ifdef BUILDSIM_URecipeDataAsset_generated_h
#error "URecipeDataAsset.generated.h already included, missing '#pragma once' in URecipeDataAsset.h"
#endif
#define BUILDSIM_URecipeDataAsset_generated_h

#include "UObject/ObjectMacros.h"
#include "UObject/ReflectedTypeAccessors.h"
#include "UObject/ScriptMacros.h"

PRAGMA_DISABLE_DEPRECATION_WARNINGS

// ********** Begin ScriptStruct FRecipeOutput *****************************************************
struct Z_Construct_UScriptStruct_FRecipeOutput_Statics;
BUILDSIM_API UScriptStruct* Z_Construct_UScriptStruct_FRecipeOutput(ETypeConstructPhase);

#define FID_two_Source_BuildSim_Public_Sim_Data_URecipeDataAsset_h_13_GENERATED_BODY \
	friend struct ::Z_Construct_UScriptStruct_FRecipeOutput_Statics; \
	UE_NODEBUG static UScriptStruct* StaticStruct() { return Z_Construct_UScriptStruct_FRecipeOutput(ETypeConstructPhase::Inner); }


struct FRecipeOutput;
// ********** End ScriptStruct FRecipeOutput *******************************************************

// ********** Begin Class URecipeDataAsset *********************************************************
struct Z_Construct_UClass_URecipeDataAsset_Statics;
BUILDSIM_API UClass* Z_Construct_UClass_URecipeDataAsset(ETypeConstructPhase);

#define FID_two_Source_BuildSim_Public_Sim_Data_URecipeDataAsset_h_30_INCLASS_NO_PURE_DECLS \
private: \
	friend struct ::Z_Construct_UClass_URecipeDataAsset_Statics; \
	friend BUILDSIM_API UClass* ::Z_Construct_UClass_URecipeDataAsset(ETypeConstructPhase); \
public: \
	DECLARE_CLASS2(URecipeDataAsset, UPrimaryDataAsset, COMPILED_IN_FLAGS(0), CASTCLASS_None, TEXT("/Script/BuildSim"), Z_Construct_UClass_URecipeDataAsset) \
	DECLARE_SERIALIZER(URecipeDataAsset)


#define FID_two_Source_BuildSim_Public_Sim_Data_URecipeDataAsset_h_30_ENHANCED_CONSTRUCTORS \
	/** Deleted move- and copy-constructors, should never be used */ \
	URecipeDataAsset(URecipeDataAsset&&) = delete; \
	URecipeDataAsset(const URecipeDataAsset&) = delete; \
	DECLARE_VTABLE_PTR_HELPER_CTOR(NO_API, URecipeDataAsset); \
	DEFINE_VTABLE_PTR_HELPER_CTOR_CALLER(URecipeDataAsset); \
	DEFINE_DEFAULT_CONSTRUCTOR_CALL(URecipeDataAsset) \
	NO_API virtual ~URecipeDataAsset();


#define FID_two_Source_BuildSim_Public_Sim_Data_URecipeDataAsset_h_27_PROLOG
#define FID_two_Source_BuildSim_Public_Sim_Data_URecipeDataAsset_h_30_GENERATED_BODY \
PRAGMA_DISABLE_DEPRECATION_WARNINGS \
public: \
	FID_two_Source_BuildSim_Public_Sim_Data_URecipeDataAsset_h_30_INCLASS_NO_PURE_DECLS \
	FID_two_Source_BuildSim_Public_Sim_Data_URecipeDataAsset_h_30_ENHANCED_CONSTRUCTORS \
private: \
PRAGMA_ENABLE_DEPRECATION_WARNINGS


class URecipeDataAsset;

// ********** End Class URecipeDataAsset ***********************************************************

#undef CURRENT_FILE_ID
#define CURRENT_FILE_ID FID_two_Source_BuildSim_Public_Sim_Data_URecipeDataAsset_h

PRAGMA_ENABLE_DEPRECATION_WARNINGS
