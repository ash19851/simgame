// Copyright Epic Games, Inc. All Rights Reserved.
/*===========================================================================
	Generated code exported from UnrealHeaderTool.
	DO NOT modify this manually! Edit the corresponding .h files instead!
===========================================================================*/

// IWYU pragma: private, include "Sim/UBuildingSubsystem.h"

#ifdef BUILDSIM_UBuildingSubsystem_generated_h
#error "UBuildingSubsystem.generated.h already included, missing '#pragma once' in UBuildingSubsystem.h"
#endif
#define BUILDSIM_UBuildingSubsystem_generated_h

#include "UObject/ObjectMacros.h"
#include "UObject/ReflectedTypeAccessors.h"
#include "UObject/ScriptMacros.h"

PRAGMA_DISABLE_DEPRECATION_WARNINGS
struct FGameplayTag;

// ********** Begin Class UBuildingSubsystem *******************************************************
#define FID_two_Source_BuildSim_Public_Sim_UBuildingSubsystem_h_27_RPC_WRAPPERS_NO_PURE_DECLS \
	DECLARE_FUNCTION(execCount); \
	DECLARE_FUNCTION(execSetRecipe); \
	DECLARE_FUNCTION(execRemove); \
	DECLARE_FUNCTION(execPlace);


struct Z_Construct_UClass_UBuildingSubsystem_Statics;
BUILDSIM_API UClass* Z_Construct_UClass_UBuildingSubsystem(ETypeConstructPhase);

#define FID_two_Source_BuildSim_Public_Sim_UBuildingSubsystem_h_27_INCLASS_NO_PURE_DECLS \
private: \
	friend struct ::Z_Construct_UClass_UBuildingSubsystem_Statics; \
	friend BUILDSIM_API UClass* ::Z_Construct_UClass_UBuildingSubsystem(ETypeConstructPhase); \
public: \
	DECLARE_CLASS2(UBuildingSubsystem, UGameInstanceSubsystem, COMPILED_IN_FLAGS(0), CASTCLASS_None, TEXT("/Script/BuildSim"), Z_Construct_UClass_UBuildingSubsystem) \
	DECLARE_SERIALIZER(UBuildingSubsystem)


#define FID_two_Source_BuildSim_Public_Sim_UBuildingSubsystem_h_27_ENHANCED_CONSTRUCTORS \
	/** Standard constructor, called after all reflected properties have been initialized */ \
	NO_API UBuildingSubsystem(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get()); \
	/** Deleted move- and copy-constructors, should never be used */ \
	UBuildingSubsystem(UBuildingSubsystem&&) = delete; \
	UBuildingSubsystem(const UBuildingSubsystem&) = delete; \
	DECLARE_VTABLE_PTR_HELPER_CTOR(NO_API, UBuildingSubsystem); \
	DEFINE_VTABLE_PTR_HELPER_CTOR_CALLER(UBuildingSubsystem); \
	DEFINE_DEFAULT_OBJECT_INITIALIZER_CONSTRUCTOR_CALL(UBuildingSubsystem) \
	NO_API virtual ~UBuildingSubsystem();


#define FID_two_Source_BuildSim_Public_Sim_UBuildingSubsystem_h_24_PROLOG
#define FID_two_Source_BuildSim_Public_Sim_UBuildingSubsystem_h_27_GENERATED_BODY \
PRAGMA_DISABLE_DEPRECATION_WARNINGS \
public: \
	FID_two_Source_BuildSim_Public_Sim_UBuildingSubsystem_h_27_RPC_WRAPPERS_NO_PURE_DECLS \
	FID_two_Source_BuildSim_Public_Sim_UBuildingSubsystem_h_27_INCLASS_NO_PURE_DECLS \
	FID_two_Source_BuildSim_Public_Sim_UBuildingSubsystem_h_27_ENHANCED_CONSTRUCTORS \
private: \
PRAGMA_ENABLE_DEPRECATION_WARNINGS


class UBuildingSubsystem;

// ********** End Class UBuildingSubsystem *********************************************************

#undef CURRENT_FILE_ID
#define CURRENT_FILE_ID FID_two_Source_BuildSim_Public_Sim_UBuildingSubsystem_h

PRAGMA_ENABLE_DEPRECATION_WARNINGS
