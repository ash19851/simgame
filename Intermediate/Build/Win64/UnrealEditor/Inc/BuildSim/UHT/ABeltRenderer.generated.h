// Copyright Epic Games, Inc. All Rights Reserved.
/*===========================================================================
	Generated code exported from UnrealHeaderTool.
	DO NOT modify this manually! Edit the corresponding .h files instead!
===========================================================================*/

// IWYU pragma: private, include "Actor/ABeltRenderer.h"

#ifdef BUILDSIM_ABeltRenderer_generated_h
#error "ABeltRenderer.generated.h already included, missing '#pragma once' in ABeltRenderer.h"
#endif
#define BUILDSIM_ABeltRenderer_generated_h

#include "UObject/ObjectMacros.h"
#include "UObject/ReflectedTypeAccessors.h"
#include "UObject/ScriptMacros.h"

PRAGMA_DISABLE_DEPRECATION_WARNINGS

// ********** Begin Class ABeltRenderer ************************************************************
struct Z_Construct_UClass_ABeltRenderer_Statics;
BUILDSIM_API UClass* Z_Construct_UClass_ABeltRenderer(ETypeConstructPhase);

#define FID_two_Source_BuildSim_Public_Actor_ABeltRenderer_h_30_INCLASS_NO_PURE_DECLS \
private: \
	friend struct ::Z_Construct_UClass_ABeltRenderer_Statics; \
	friend BUILDSIM_API UClass* ::Z_Construct_UClass_ABeltRenderer(ETypeConstructPhase); \
public: \
	DECLARE_CLASS2(ABeltRenderer, AActor, COMPILED_IN_FLAGS(0 | CLASS_Config), CASTCLASS_None, TEXT("/Script/BuildSim"), Z_Construct_UClass_ABeltRenderer) \
	DECLARE_SERIALIZER(ABeltRenderer)


#define FID_two_Source_BuildSim_Public_Actor_ABeltRenderer_h_30_ENHANCED_CONSTRUCTORS \
	/** Deleted move- and copy-constructors, should never be used */ \
	ABeltRenderer(ABeltRenderer&&) = delete; \
	ABeltRenderer(const ABeltRenderer&) = delete; \
	DECLARE_VTABLE_PTR_HELPER_CTOR(NO_API, ABeltRenderer); \
	DEFINE_VTABLE_PTR_HELPER_CTOR_CALLER(ABeltRenderer); \
	DEFINE_DEFAULT_CONSTRUCTOR_CALL(ABeltRenderer) \
	NO_API virtual ~ABeltRenderer();


#define FID_two_Source_BuildSim_Public_Actor_ABeltRenderer_h_27_PROLOG
#define FID_two_Source_BuildSim_Public_Actor_ABeltRenderer_h_30_GENERATED_BODY \
PRAGMA_DISABLE_DEPRECATION_WARNINGS \
public: \
	FID_two_Source_BuildSim_Public_Actor_ABeltRenderer_h_30_INCLASS_NO_PURE_DECLS \
	FID_two_Source_BuildSim_Public_Actor_ABeltRenderer_h_30_ENHANCED_CONSTRUCTORS \
private: \
PRAGMA_ENABLE_DEPRECATION_WARNINGS


class ABeltRenderer;

// ********** End Class ABeltRenderer **************************************************************

#undef CURRENT_FILE_ID
#define CURRENT_FILE_ID FID_two_Source_BuildSim_Public_Actor_ABeltRenderer_h

PRAGMA_ENABLE_DEPRECATION_WARNINGS
