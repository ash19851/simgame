// Copyright Epic Games, Inc. All Rights Reserved.
/*===========================================================================
	Generated code exported from UnrealHeaderTool.
	DO NOT modify this manually! Edit the corresponding .h files instead!
===========================================================================*/

// IWYU pragma: private, include "Sim/USimBindingComponent.h"

#ifdef BUILDSIM_USimBindingComponent_generated_h
#error "USimBindingComponent.generated.h already included, missing '#pragma once' in USimBindingComponent.h"
#endif
#define BUILDSIM_USimBindingComponent_generated_h

#include "UObject/ObjectMacros.h"
#include "UObject/ReflectedTypeAccessors.h"
#include "UObject/ScriptMacros.h"

PRAGMA_DISABLE_DEPRECATION_WARNINGS
class USimBindingComponent;

// ********** Begin Class USimBindingComponent *****************************************************
#define FID_two_Source_BuildSim_Public_Sim_USimBindingComponent_h_23_RPC_WRAPPERS_NO_PURE_DECLS \
	DECLARE_FUNCTION(execSyncFromSim);


struct Z_Construct_UClass_USimBindingComponent_Statics;
BUILDSIM_API UClass* Z_Construct_UClass_USimBindingComponent(ETypeConstructPhase);

#define FID_two_Source_BuildSim_Public_Sim_USimBindingComponent_h_23_INCLASS_NO_PURE_DECLS \
private: \
	friend struct ::Z_Construct_UClass_USimBindingComponent_Statics; \
	friend BUILDSIM_API UClass* ::Z_Construct_UClass_USimBindingComponent(ETypeConstructPhase); \
public: \
	DECLARE_CLASS2(USimBindingComponent, UActorComponent, COMPILED_IN_FLAGS(0 | CLASS_Config), CASTCLASS_None, TEXT("/Script/BuildSim"), Z_Construct_UClass_USimBindingComponent) \
	DECLARE_SERIALIZER(USimBindingComponent)


#define FID_two_Source_BuildSim_Public_Sim_USimBindingComponent_h_23_ENHANCED_CONSTRUCTORS \
	/** Deleted move- and copy-constructors, should never be used */ \
	USimBindingComponent(USimBindingComponent&&) = delete; \
	USimBindingComponent(const USimBindingComponent&) = delete; \
	DECLARE_VTABLE_PTR_HELPER_CTOR(NO_API, USimBindingComponent); \
	DEFINE_VTABLE_PTR_HELPER_CTOR_CALLER(USimBindingComponent); \
	DEFINE_DEFAULT_CONSTRUCTOR_CALL(USimBindingComponent) \
	NO_API virtual ~USimBindingComponent();


#define FID_two_Source_BuildSim_Public_Sim_USimBindingComponent_h_20_PROLOG
#define FID_two_Source_BuildSim_Public_Sim_USimBindingComponent_h_23_GENERATED_BODY \
PRAGMA_DISABLE_DEPRECATION_WARNINGS \
public: \
	FID_two_Source_BuildSim_Public_Sim_USimBindingComponent_h_23_RPC_WRAPPERS_NO_PURE_DECLS \
	FID_two_Source_BuildSim_Public_Sim_USimBindingComponent_h_23_INCLASS_NO_PURE_DECLS \
	FID_two_Source_BuildSim_Public_Sim_USimBindingComponent_h_23_ENHANCED_CONSTRUCTORS \
private: \
PRAGMA_ENABLE_DEPRECATION_WARNINGS


class USimBindingComponent;

// ********** End Class USimBindingComponent *******************************************************

#undef CURRENT_FILE_ID
#define CURRENT_FILE_ID FID_two_Source_BuildSim_Public_Sim_USimBindingComponent_h

PRAGMA_ENABLE_DEPRECATION_WARNINGS
