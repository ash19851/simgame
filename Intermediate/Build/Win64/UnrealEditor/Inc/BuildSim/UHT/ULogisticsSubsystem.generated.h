// Copyright Epic Games, Inc. All Rights Reserved.
/*===========================================================================
	Generated code exported from UnrealHeaderTool.
	DO NOT modify this manually! Edit the corresponding .h files instead!
===========================================================================*/

// IWYU pragma: private, include "Sim/ULogisticsSubsystem.h"

#ifdef BUILDSIM_ULogisticsSubsystem_generated_h
#error "ULogisticsSubsystem.generated.h already included, missing '#pragma once' in ULogisticsSubsystem.h"
#endif
#define BUILDSIM_ULogisticsSubsystem_generated_h

#include "UObject/ObjectMacros.h"
#include "UObject/ReflectedTypeAccessors.h"
#include "UObject/ScriptMacros.h"

PRAGMA_DISABLE_DEPRECATION_WARNINGS

// ********** Begin Class ULogisticsSubsystem ******************************************************
#define FID_two_Source_BuildSim_Public_Sim_ULogisticsSubsystem_h_33_RPC_WRAPPERS_NO_PURE_DECLS \
	DECLARE_FUNCTION(execDisconnect); \
	DECLARE_FUNCTION(execConnect);


struct Z_Construct_UClass_ULogisticsSubsystem_Statics;
BUILDSIM_API UClass* Z_Construct_UClass_ULogisticsSubsystem(ETypeConstructPhase);

#define FID_two_Source_BuildSim_Public_Sim_ULogisticsSubsystem_h_33_INCLASS_NO_PURE_DECLS \
private: \
	friend struct ::Z_Construct_UClass_ULogisticsSubsystem_Statics; \
	friend BUILDSIM_API UClass* ::Z_Construct_UClass_ULogisticsSubsystem(ETypeConstructPhase); \
public: \
	DECLARE_CLASS2(ULogisticsSubsystem, UGameInstanceSubsystem, COMPILED_IN_FLAGS(0), CASTCLASS_None, TEXT("/Script/BuildSim"), Z_Construct_UClass_ULogisticsSubsystem) \
	DECLARE_SERIALIZER(ULogisticsSubsystem)


#define FID_two_Source_BuildSim_Public_Sim_ULogisticsSubsystem_h_33_ENHANCED_CONSTRUCTORS \
	/** Standard constructor, called after all reflected properties have been initialized */ \
	NO_API ULogisticsSubsystem(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get()); \
	/** Deleted move- and copy-constructors, should never be used */ \
	ULogisticsSubsystem(ULogisticsSubsystem&&) = delete; \
	ULogisticsSubsystem(const ULogisticsSubsystem&) = delete; \
	DECLARE_VTABLE_PTR_HELPER_CTOR(NO_API, ULogisticsSubsystem); \
	DEFINE_VTABLE_PTR_HELPER_CTOR_CALLER(ULogisticsSubsystem); \
	DEFINE_DEFAULT_OBJECT_INITIALIZER_CONSTRUCTOR_CALL(ULogisticsSubsystem) \
	NO_API virtual ~ULogisticsSubsystem();


#define FID_two_Source_BuildSim_Public_Sim_ULogisticsSubsystem_h_30_PROLOG
#define FID_two_Source_BuildSim_Public_Sim_ULogisticsSubsystem_h_33_GENERATED_BODY \
PRAGMA_DISABLE_DEPRECATION_WARNINGS \
public: \
	FID_two_Source_BuildSim_Public_Sim_ULogisticsSubsystem_h_33_RPC_WRAPPERS_NO_PURE_DECLS \
	FID_two_Source_BuildSim_Public_Sim_ULogisticsSubsystem_h_33_INCLASS_NO_PURE_DECLS \
	FID_two_Source_BuildSim_Public_Sim_ULogisticsSubsystem_h_33_ENHANCED_CONSTRUCTORS \
private: \
PRAGMA_ENABLE_DEPRECATION_WARNINGS


class ULogisticsSubsystem;

// ********** End Class ULogisticsSubsystem ********************************************************

#undef CURRENT_FILE_ID
#define CURRENT_FILE_ID FID_two_Source_BuildSim_Public_Sim_ULogisticsSubsystem_h

PRAGMA_ENABLE_DEPRECATION_WARNINGS
