// Copyright Epic Games, Inc. All Rights Reserved.
/*===========================================================================
	Generated code exported from UnrealHeaderTool.
	DO NOT modify this manually! Edit the corresponding .h files instead!
===========================================================================*/

// IWYU pragma: private, include "Actor/ABuildingRenderer.h"

#ifdef BUILDSIM_ABuildingRenderer_generated_h
#error "ABuildingRenderer.generated.h already included, missing '#pragma once' in ABuildingRenderer.h"
#endif
#define BUILDSIM_ABuildingRenderer_generated_h

#include "UObject/ObjectMacros.h"
#include "UObject/ReflectedTypeAccessors.h"
#include "UObject/ScriptMacros.h"

PRAGMA_DISABLE_DEPRECATION_WARNINGS

// ********** Begin Class ABuildingRenderer ********************************************************
struct Z_Construct_UClass_ABuildingRenderer_Statics;
BUILDSIM_API UClass* Z_Construct_UClass_ABuildingRenderer(ETypeConstructPhase);

#define FID_two_Source_BuildSim_Public_Actor_ABuildingRenderer_h_26_INCLASS_NO_PURE_DECLS \
private: \
	friend struct ::Z_Construct_UClass_ABuildingRenderer_Statics; \
	friend BUILDSIM_API UClass* ::Z_Construct_UClass_ABuildingRenderer(ETypeConstructPhase); \
public: \
	DECLARE_CLASS2(ABuildingRenderer, AActor, COMPILED_IN_FLAGS(0 | CLASS_Config), CASTCLASS_None, TEXT("/Script/BuildSim"), Z_Construct_UClass_ABuildingRenderer) \
	DECLARE_SERIALIZER(ABuildingRenderer)


#define FID_two_Source_BuildSim_Public_Actor_ABuildingRenderer_h_26_ENHANCED_CONSTRUCTORS \
	/** Deleted move- and copy-constructors, should never be used */ \
	ABuildingRenderer(ABuildingRenderer&&) = delete; \
	ABuildingRenderer(const ABuildingRenderer&) = delete; \
	DECLARE_VTABLE_PTR_HELPER_CTOR(NO_API, ABuildingRenderer); \
	DEFINE_VTABLE_PTR_HELPER_CTOR_CALLER(ABuildingRenderer); \
	DEFINE_DEFAULT_CONSTRUCTOR_CALL(ABuildingRenderer) \
	NO_API virtual ~ABuildingRenderer();


#define FID_two_Source_BuildSim_Public_Actor_ABuildingRenderer_h_23_PROLOG
#define FID_two_Source_BuildSim_Public_Actor_ABuildingRenderer_h_26_GENERATED_BODY \
PRAGMA_DISABLE_DEPRECATION_WARNINGS \
public: \
	FID_two_Source_BuildSim_Public_Actor_ABuildingRenderer_h_26_INCLASS_NO_PURE_DECLS \
	FID_two_Source_BuildSim_Public_Actor_ABuildingRenderer_h_26_ENHANCED_CONSTRUCTORS \
private: \
PRAGMA_ENABLE_DEPRECATION_WARNINGS


class ABuildingRenderer;

// ********** End Class ABuildingRenderer **********************************************************

#undef CURRENT_FILE_ID
#define CURRENT_FILE_ID FID_two_Source_BuildSim_Public_Actor_ABuildingRenderer_h

PRAGMA_ENABLE_DEPRECATION_WARNINGS
