// Copyright Epic Games, Inc. All Rights Reserved.
/*===========================================================================
	Generated code exported from UnrealHeaderTool.
	DO NOT modify this manually! Edit the corresponding .h files instead!
===========================================================================*/

// IWYU pragma: private, include "Sim/UEconomySubsystem.h"

#ifdef BUILDSIM_UEconomySubsystem_generated_h
#error "UEconomySubsystem.generated.h already included, missing '#pragma once' in UEconomySubsystem.h"
#endif
#define BUILDSIM_UEconomySubsystem_generated_h

#include "UObject/ObjectMacros.h"
#include "UObject/ReflectedTypeAccessors.h"
#include "UObject/ScriptMacros.h"

PRAGMA_DISABLE_DEPRECATION_WARNINGS

// ********** Begin Class UEconomySubsystem ********************************************************
struct Z_Construct_UClass_UEconomySubsystem_Statics;
BUILDSIM_API UClass* Z_Construct_UClass_UEconomySubsystem(ETypeConstructPhase);

#define FID_two_Source_BuildSim_Public_Sim_UEconomySubsystem_h_25_INCLASS_NO_PURE_DECLS \
private: \
	friend struct ::Z_Construct_UClass_UEconomySubsystem_Statics; \
	friend BUILDSIM_API UClass* ::Z_Construct_UClass_UEconomySubsystem(ETypeConstructPhase); \
public: \
	DECLARE_CLASS2(UEconomySubsystem, UGameInstanceSubsystem, COMPILED_IN_FLAGS(0), CASTCLASS_None, TEXT("/Script/BuildSim"), Z_Construct_UClass_UEconomySubsystem) \
	DECLARE_SERIALIZER(UEconomySubsystem)


#define FID_two_Source_BuildSim_Public_Sim_UEconomySubsystem_h_25_ENHANCED_CONSTRUCTORS \
	/** Standard constructor, called after all reflected properties have been initialized */ \
	NO_API UEconomySubsystem(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get()); \
	/** Deleted move- and copy-constructors, should never be used */ \
	UEconomySubsystem(UEconomySubsystem&&) = delete; \
	UEconomySubsystem(const UEconomySubsystem&) = delete; \
	DECLARE_VTABLE_PTR_HELPER_CTOR(NO_API, UEconomySubsystem); \
	DEFINE_VTABLE_PTR_HELPER_CTOR_CALLER(UEconomySubsystem); \
	DEFINE_DEFAULT_OBJECT_INITIALIZER_CONSTRUCTOR_CALL(UEconomySubsystem) \
	NO_API virtual ~UEconomySubsystem();


#define FID_two_Source_BuildSim_Public_Sim_UEconomySubsystem_h_22_PROLOG
#define FID_two_Source_BuildSim_Public_Sim_UEconomySubsystem_h_25_GENERATED_BODY \
PRAGMA_DISABLE_DEPRECATION_WARNINGS \
public: \
	FID_two_Source_BuildSim_Public_Sim_UEconomySubsystem_h_25_INCLASS_NO_PURE_DECLS \
	FID_two_Source_BuildSim_Public_Sim_UEconomySubsystem_h_25_ENHANCED_CONSTRUCTORS \
private: \
PRAGMA_ENABLE_DEPRECATION_WARNINGS


class UEconomySubsystem;

// ********** End Class UEconomySubsystem **********************************************************

#undef CURRENT_FILE_ID
#define CURRENT_FILE_ID FID_two_Source_BuildSim_Public_Sim_UEconomySubsystem_h

PRAGMA_ENABLE_DEPRECATION_WARNINGS
