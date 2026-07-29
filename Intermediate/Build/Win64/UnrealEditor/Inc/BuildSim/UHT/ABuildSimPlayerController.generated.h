// Copyright Epic Games, Inc. All Rights Reserved.
/*===========================================================================
	Generated code exported from UnrealHeaderTool.
	DO NOT modify this manually! Edit the corresponding .h files instead!
===========================================================================*/

// IWYU pragma: private, include "Interaction/ABuildSimPlayerController.h"

#ifdef BUILDSIM_ABuildSimPlayerController_generated_h
#error "ABuildSimPlayerController.generated.h already included, missing '#pragma once' in ABuildSimPlayerController.h"
#endif
#define BUILDSIM_ABuildSimPlayerController_generated_h

#include "UObject/ObjectMacros.h"
#include "UObject/ReflectedTypeAccessors.h"
#include "UObject/ScriptMacros.h"

PRAGMA_DISABLE_DEPRECATION_WARNINGS
class UPlacementComponent;

// ********** Begin Class ABuildSimPlayerController ************************************************
#define FID_two_Source_BuildSim_Public_Interaction_ABuildSimPlayerController_h_19_RPC_WRAPPERS_NO_PURE_DECLS \
	DECLARE_FUNCTION(execGetPlacement);


struct Z_Construct_UClass_ABuildSimPlayerController_Statics;
BUILDSIM_API UClass* Z_Construct_UClass_ABuildSimPlayerController(ETypeConstructPhase);

#define FID_two_Source_BuildSim_Public_Interaction_ABuildSimPlayerController_h_19_INCLASS_NO_PURE_DECLS \
private: \
	friend struct ::Z_Construct_UClass_ABuildSimPlayerController_Statics; \
	friend BUILDSIM_API UClass* ::Z_Construct_UClass_ABuildSimPlayerController(ETypeConstructPhase); \
public: \
	DECLARE_CLASS2(ABuildSimPlayerController, APlayerController, COMPILED_IN_FLAGS(0 | CLASS_Config), CASTCLASS_None, TEXT("/Script/BuildSim"), Z_Construct_UClass_ABuildSimPlayerController) \
	DECLARE_SERIALIZER(ABuildSimPlayerController)


#define FID_two_Source_BuildSim_Public_Interaction_ABuildSimPlayerController_h_19_ENHANCED_CONSTRUCTORS \
	/** Deleted move- and copy-constructors, should never be used */ \
	ABuildSimPlayerController(ABuildSimPlayerController&&) = delete; \
	ABuildSimPlayerController(const ABuildSimPlayerController&) = delete; \
	DECLARE_VTABLE_PTR_HELPER_CTOR(NO_API, ABuildSimPlayerController); \
	DEFINE_VTABLE_PTR_HELPER_CTOR_CALLER(ABuildSimPlayerController); \
	DEFINE_DEFAULT_CONSTRUCTOR_CALL(ABuildSimPlayerController) \
	NO_API virtual ~ABuildSimPlayerController();


#define FID_two_Source_BuildSim_Public_Interaction_ABuildSimPlayerController_h_16_PROLOG
#define FID_two_Source_BuildSim_Public_Interaction_ABuildSimPlayerController_h_19_GENERATED_BODY \
PRAGMA_DISABLE_DEPRECATION_WARNINGS \
public: \
	FID_two_Source_BuildSim_Public_Interaction_ABuildSimPlayerController_h_19_RPC_WRAPPERS_NO_PURE_DECLS \
	FID_two_Source_BuildSim_Public_Interaction_ABuildSimPlayerController_h_19_INCLASS_NO_PURE_DECLS \
	FID_two_Source_BuildSim_Public_Interaction_ABuildSimPlayerController_h_19_ENHANCED_CONSTRUCTORS \
private: \
PRAGMA_ENABLE_DEPRECATION_WARNINGS


class ABuildSimPlayerController;

// ********** End Class ABuildSimPlayerController **************************************************

#undef CURRENT_FILE_ID
#define CURRENT_FILE_ID FID_two_Source_BuildSim_Public_Interaction_ABuildSimPlayerController_h

PRAGMA_ENABLE_DEPRECATION_WARNINGS
