// Copyright Epic Games, Inc. All Rights Reserved.
/*===========================================================================
	Generated code exported from UnrealHeaderTool.
	DO NOT modify this manually! Edit the corresponding .h files instead!
===========================================================================*/

// IWYU pragma: private, include "Sim/USimContentRegistry.h"

#ifdef BUILDSIM_USimContentRegistry_generated_h
#error "USimContentRegistry.generated.h already included, missing '#pragma once' in USimContentRegistry.h"
#endif
#define BUILDSIM_USimContentRegistry_generated_h

#include "UObject/ObjectMacros.h"
#include "UObject/ReflectedTypeAccessors.h"
#include "UObject/ScriptMacros.h"

PRAGMA_DISABLE_DEPRECATION_WARNINGS
class UBuildingDataAsset;
class URecipeDataAsset;

// ********** Begin Class USimContentRegistry ******************************************************
#define FID_two_Source_BuildSim_Public_Sim_USimContentRegistry_h_31_RPC_WRAPPERS_NO_PURE_DECLS \
	DECLARE_FUNCTION(execRegisterRecipe); \
	DECLARE_FUNCTION(execRegisterBuilding);


struct Z_Construct_UClass_USimContentRegistry_Statics;
BUILDSIM_API UClass* Z_Construct_UClass_USimContentRegistry(ETypeConstructPhase);

#define FID_two_Source_BuildSim_Public_Sim_USimContentRegistry_h_31_INCLASS_NO_PURE_DECLS \
private: \
	friend struct ::Z_Construct_UClass_USimContentRegistry_Statics; \
	friend BUILDSIM_API UClass* ::Z_Construct_UClass_USimContentRegistry(ETypeConstructPhase); \
public: \
	DECLARE_CLASS2(USimContentRegistry, UObject, COMPILED_IN_FLAGS(0), CASTCLASS_None, TEXT("/Script/BuildSim"), Z_Construct_UClass_USimContentRegistry) \
	DECLARE_SERIALIZER(USimContentRegistry)


#define FID_two_Source_BuildSim_Public_Sim_USimContentRegistry_h_31_ENHANCED_CONSTRUCTORS \
	/** Standard constructor, called after all reflected properties have been initialized */ \
	NO_API USimContentRegistry(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get()); \
	/** Deleted move- and copy-constructors, should never be used */ \
	USimContentRegistry(USimContentRegistry&&) = delete; \
	USimContentRegistry(const USimContentRegistry&) = delete; \
	DECLARE_VTABLE_PTR_HELPER_CTOR(NO_API, USimContentRegistry); \
	DEFINE_VTABLE_PTR_HELPER_CTOR_CALLER(USimContentRegistry); \
	DEFINE_DEFAULT_OBJECT_INITIALIZER_CONSTRUCTOR_CALL(USimContentRegistry) \
	NO_API virtual ~USimContentRegistry();


#define FID_two_Source_BuildSim_Public_Sim_USimContentRegistry_h_28_PROLOG
#define FID_two_Source_BuildSim_Public_Sim_USimContentRegistry_h_31_GENERATED_BODY \
PRAGMA_DISABLE_DEPRECATION_WARNINGS \
public: \
	FID_two_Source_BuildSim_Public_Sim_USimContentRegistry_h_31_RPC_WRAPPERS_NO_PURE_DECLS \
	FID_two_Source_BuildSim_Public_Sim_USimContentRegistry_h_31_INCLASS_NO_PURE_DECLS \
	FID_two_Source_BuildSim_Public_Sim_USimContentRegistry_h_31_ENHANCED_CONSTRUCTORS \
private: \
PRAGMA_ENABLE_DEPRECATION_WARNINGS


class USimContentRegistry;

// ********** End Class USimContentRegistry ********************************************************

#undef CURRENT_FILE_ID
#define CURRENT_FILE_ID FID_two_Source_BuildSim_Public_Sim_USimContentRegistry_h

PRAGMA_ENABLE_DEPRECATION_WARNINGS
