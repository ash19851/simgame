// Copyright Epic Games, Inc. All Rights Reserved.
/*===========================================================================
	Generated code exported from UnrealHeaderTool.
	DO NOT modify this manually! Edit the corresponding .h files instead!
===========================================================================*/

// IWYU pragma: private, include "Sim/USimRootSubsystem.h"

#ifdef BUILDSIM_USimRootSubsystem_generated_h
#error "USimRootSubsystem.generated.h already included, missing '#pragma once' in USimRootSubsystem.h"
#endif
#define BUILDSIM_USimRootSubsystem_generated_h

#include "UObject/ObjectMacros.h"
#include "UObject/ReflectedTypeAccessors.h"
#include "UObject/ScriptMacros.h"

PRAGMA_DISABLE_DEPRECATION_WARNINGS
class UBuildingSubsystem;
class UEconomySubsystem;
class ULogisticsSubsystem;
class UObject;
class USimRootSubsystem;

// ********** Begin Class USimRootSubsystem ********************************************************
#define FID_two_Source_BuildSim_Public_Sim_USimRootSubsystem_h_31_RPC_WRAPPERS_NO_PURE_DECLS \
	DECLARE_FUNCTION(execGetSimTime); \
	DECLARE_FUNCTION(execGetSpeed); \
	DECLARE_FUNCTION(execIsPaused); \
	DECLARE_FUNCTION(execSetSpeed); \
	DECLARE_FUNCTION(execSetPaused); \
	DECLARE_FUNCTION(execAdvanceBy); \
	DECLARE_FUNCTION(execStepOnce); \
	DECLARE_FUNCTION(execGet); \
	DECLARE_FUNCTION(execGetLogistics); \
	DECLARE_FUNCTION(execGetEconomy); \
	DECLARE_FUNCTION(execGetBuildings);


struct Z_Construct_UClass_USimRootSubsystem_Statics;
BUILDSIM_API UClass* Z_Construct_UClass_USimRootSubsystem(ETypeConstructPhase);

#define FID_two_Source_BuildSim_Public_Sim_USimRootSubsystem_h_31_INCLASS_NO_PURE_DECLS \
private: \
	friend struct ::Z_Construct_UClass_USimRootSubsystem_Statics; \
	friend BUILDSIM_API UClass* ::Z_Construct_UClass_USimRootSubsystem(ETypeConstructPhase); \
public: \
	DECLARE_CLASS2(USimRootSubsystem, UGameInstanceSubsystem, COMPILED_IN_FLAGS(0), CASTCLASS_None, TEXT("/Script/BuildSim"), Z_Construct_UClass_USimRootSubsystem) \
	DECLARE_SERIALIZER(USimRootSubsystem)


#define FID_two_Source_BuildSim_Public_Sim_USimRootSubsystem_h_31_ENHANCED_CONSTRUCTORS \
	/** Standard constructor, called after all reflected properties have been initialized */ \
	NO_API USimRootSubsystem(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get()); \
	/** Deleted move- and copy-constructors, should never be used */ \
	USimRootSubsystem(USimRootSubsystem&&) = delete; \
	USimRootSubsystem(const USimRootSubsystem&) = delete; \
	DECLARE_VTABLE_PTR_HELPER_CTOR(NO_API, USimRootSubsystem); \
	DEFINE_VTABLE_PTR_HELPER_CTOR_CALLER(USimRootSubsystem); \
	DEFINE_DEFAULT_OBJECT_INITIALIZER_CONSTRUCTOR_CALL(USimRootSubsystem) \
	NO_API virtual ~USimRootSubsystem();


#define FID_two_Source_BuildSim_Public_Sim_USimRootSubsystem_h_28_PROLOG
#define FID_two_Source_BuildSim_Public_Sim_USimRootSubsystem_h_31_GENERATED_BODY \
PRAGMA_DISABLE_DEPRECATION_WARNINGS \
public: \
	FID_two_Source_BuildSim_Public_Sim_USimRootSubsystem_h_31_RPC_WRAPPERS_NO_PURE_DECLS \
	FID_two_Source_BuildSim_Public_Sim_USimRootSubsystem_h_31_INCLASS_NO_PURE_DECLS \
	FID_two_Source_BuildSim_Public_Sim_USimRootSubsystem_h_31_ENHANCED_CONSTRUCTORS \
private: \
PRAGMA_ENABLE_DEPRECATION_WARNINGS


class USimRootSubsystem;

// ********** End Class USimRootSubsystem **********************************************************

#undef CURRENT_FILE_ID
#define CURRENT_FILE_ID FID_two_Source_BuildSim_Public_Sim_USimRootSubsystem_h

PRAGMA_ENABLE_DEPRECATION_WARNINGS
