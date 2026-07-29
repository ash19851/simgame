// Copyright Epic Games, Inc. All Rights Reserved.
/*===========================================================================
	Generated code exported from UnrealHeaderTool.
	DO NOT modify this manually! Edit the corresponding .h files instead!
===========================================================================*/

// IWYU pragma: private, include "Actor/ASimTestRig.h"

#ifdef BUILDSIM_ASimTestRig_generated_h
#error "ASimTestRig.generated.h already included, missing '#pragma once' in ASimTestRig.h"
#endif
#define BUILDSIM_ASimTestRig_generated_h

#include "UObject/ObjectMacros.h"
#include "UObject/ReflectedTypeAccessors.h"
#include "UObject/ScriptMacros.h"

PRAGMA_DISABLE_DEPRECATION_WARNINGS

// ********** Begin Class ASimTestRig **************************************************************
#define FID_two_Source_BuildSim_Public_Actor_ASimTestRig_h_19_RPC_WRAPPERS_NO_PURE_DECLS \
	DECLARE_FUNCTION(execRunFlowTest); \
	DECLARE_FUNCTION(execRunTest);


struct Z_Construct_UClass_ASimTestRig_Statics;
BUILDSIM_API UClass* Z_Construct_UClass_ASimTestRig(ETypeConstructPhase);

#define FID_two_Source_BuildSim_Public_Actor_ASimTestRig_h_19_INCLASS_NO_PURE_DECLS \
private: \
	friend struct ::Z_Construct_UClass_ASimTestRig_Statics; \
	friend BUILDSIM_API UClass* ::Z_Construct_UClass_ASimTestRig(ETypeConstructPhase); \
public: \
	DECLARE_CLASS2(ASimTestRig, AActor, COMPILED_IN_FLAGS(0 | CLASS_Config), CASTCLASS_None, TEXT("/Script/BuildSim"), Z_Construct_UClass_ASimTestRig) \
	DECLARE_SERIALIZER(ASimTestRig)


#define FID_two_Source_BuildSim_Public_Actor_ASimTestRig_h_19_ENHANCED_CONSTRUCTORS \
	/** Deleted move- and copy-constructors, should never be used */ \
	ASimTestRig(ASimTestRig&&) = delete; \
	ASimTestRig(const ASimTestRig&) = delete; \
	DECLARE_VTABLE_PTR_HELPER_CTOR(NO_API, ASimTestRig); \
	DEFINE_VTABLE_PTR_HELPER_CTOR_CALLER(ASimTestRig); \
	DEFINE_DEFAULT_CONSTRUCTOR_CALL(ASimTestRig) \
	NO_API virtual ~ASimTestRig();


#define FID_two_Source_BuildSim_Public_Actor_ASimTestRig_h_16_PROLOG
#define FID_two_Source_BuildSim_Public_Actor_ASimTestRig_h_19_GENERATED_BODY \
PRAGMA_DISABLE_DEPRECATION_WARNINGS \
public: \
	FID_two_Source_BuildSim_Public_Actor_ASimTestRig_h_19_RPC_WRAPPERS_NO_PURE_DECLS \
	FID_two_Source_BuildSim_Public_Actor_ASimTestRig_h_19_INCLASS_NO_PURE_DECLS \
	FID_two_Source_BuildSim_Public_Actor_ASimTestRig_h_19_ENHANCED_CONSTRUCTORS \
private: \
PRAGMA_ENABLE_DEPRECATION_WARNINGS


class ASimTestRig;

// ********** End Class ASimTestRig ****************************************************************

#undef CURRENT_FILE_ID
#define CURRENT_FILE_ID FID_two_Source_BuildSim_Public_Actor_ASimTestRig_h

PRAGMA_ENABLE_DEPRECATION_WARNINGS
