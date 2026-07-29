// Copyright Epic Games, Inc. All Rights Reserved.
/*===========================================================================
	Generated code exported from UnrealHeaderTool.
	DO NOT modify this manually! Edit the corresponding .h files instead!
===========================================================================*/

// IWYU pragma: private, include "Actor/ABuildingActor.h"

#ifdef BUILDSIM_ABuildingActor_generated_h
#error "ABuildingActor.generated.h already included, missing '#pragma once' in ABuildingActor.h"
#endif
#define BUILDSIM_ABuildingActor_generated_h

#include "UObject/ObjectMacros.h"
#include "UObject/ReflectedTypeAccessors.h"
#include "UObject/ScriptMacros.h"

PRAGMA_DISABLE_DEPRECATION_WARNINGS

// ********** Begin Class ABuildingActor ***********************************************************
#define FID_two_Source_BuildSim_Public_Actor_ABuildingActor_h_21_RPC_WRAPPERS_NO_PURE_DECLS \
	DECLARE_FUNCTION(execBind);


struct Z_Construct_UClass_ABuildingActor_Statics;
BUILDSIM_API UClass* Z_Construct_UClass_ABuildingActor(ETypeConstructPhase);

#define FID_two_Source_BuildSim_Public_Actor_ABuildingActor_h_21_INCLASS_NO_PURE_DECLS \
private: \
	friend struct ::Z_Construct_UClass_ABuildingActor_Statics; \
	friend BUILDSIM_API UClass* ::Z_Construct_UClass_ABuildingActor(ETypeConstructPhase); \
public: \
	DECLARE_CLASS2(ABuildingActor, AActor, COMPILED_IN_FLAGS(0 | CLASS_Config), CASTCLASS_None, TEXT("/Script/BuildSim"), Z_Construct_UClass_ABuildingActor) \
	DECLARE_SERIALIZER(ABuildingActor)


#define FID_two_Source_BuildSim_Public_Actor_ABuildingActor_h_21_ENHANCED_CONSTRUCTORS \
	/** Deleted move- and copy-constructors, should never be used */ \
	ABuildingActor(ABuildingActor&&) = delete; \
	ABuildingActor(const ABuildingActor&) = delete; \
	DECLARE_VTABLE_PTR_HELPER_CTOR(NO_API, ABuildingActor); \
	DEFINE_VTABLE_PTR_HELPER_CTOR_CALLER(ABuildingActor); \
	DEFINE_DEFAULT_CONSTRUCTOR_CALL(ABuildingActor) \
	NO_API virtual ~ABuildingActor();


#define FID_two_Source_BuildSim_Public_Actor_ABuildingActor_h_18_PROLOG
#define FID_two_Source_BuildSim_Public_Actor_ABuildingActor_h_21_GENERATED_BODY \
PRAGMA_DISABLE_DEPRECATION_WARNINGS \
public: \
	FID_two_Source_BuildSim_Public_Actor_ABuildingActor_h_21_RPC_WRAPPERS_NO_PURE_DECLS \
	FID_two_Source_BuildSim_Public_Actor_ABuildingActor_h_21_INCLASS_NO_PURE_DECLS \
	FID_two_Source_BuildSim_Public_Actor_ABuildingActor_h_21_ENHANCED_CONSTRUCTORS \
private: \
PRAGMA_ENABLE_DEPRECATION_WARNINGS


class ABuildingActor;

// ********** End Class ABuildingActor *************************************************************

#undef CURRENT_FILE_ID
#define CURRENT_FILE_ID FID_two_Source_BuildSim_Public_Actor_ABuildingActor_h

PRAGMA_ENABLE_DEPRECATION_WARNINGS
