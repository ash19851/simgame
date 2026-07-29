// Copyright Epic Games, Inc. All Rights Reserved.
/*===========================================================================
	Generated code exported from UnrealHeaderTool.
	DO NOT modify this manually! Edit the corresponding .h files instead!
===========================================================================*/

// IWYU pragma: private, include "Interaction/UPlacementComponent.h"

#ifdef BUILDSIM_UPlacementComponent_generated_h
#error "UPlacementComponent.generated.h already included, missing '#pragma once' in UPlacementComponent.h"
#endif
#define BUILDSIM_UPlacementComponent_generated_h

#include "UObject/ObjectMacros.h"
#include "UObject/ReflectedTypeAccessors.h"
#include "Templates/IsUEnumClass.h"
#include "UObject/ScriptMacros.h"

PRAGMA_DISABLE_DEPRECATION_WARNINGS
enum class EPlacementMode : uint8;
struct FGameplayTag;

// ********** Begin Class UPlacementComponent ******************************************************
#define FID_two_Source_BuildSim_Public_Interaction_UPlacementComponent_h_45_RPC_WRAPPERS_NO_PURE_DECLS \
	DECLARE_FUNCTION(execGetCursorGroundLocation); \
	DECLARE_FUNCTION(execIsDragging); \
	DECLARE_FUNCTION(execGetDragSourceId); \
	DECLARE_FUNCTION(execGetActiveTool); \
	DECLARE_FUNCTION(execGetMode); \
	DECLARE_FUNCTION(execSelectBeltTool); \
	DECLARE_FUNCTION(execSelectBuilding); \
	DECLARE_FUNCTION(execSelectNone);


struct Z_Construct_UClass_UPlacementComponent_Statics;
BUILDSIM_API UClass* Z_Construct_UClass_UPlacementComponent(ETypeConstructPhase);

#define FID_two_Source_BuildSim_Public_Interaction_UPlacementComponent_h_45_INCLASS_NO_PURE_DECLS \
private: \
	friend struct ::Z_Construct_UClass_UPlacementComponent_Statics; \
	friend BUILDSIM_API UClass* ::Z_Construct_UClass_UPlacementComponent(ETypeConstructPhase); \
public: \
	DECLARE_CLASS2(UPlacementComponent, UActorComponent, COMPILED_IN_FLAGS(0 | CLASS_Config), CASTCLASS_None, TEXT("/Script/BuildSim"), Z_Construct_UClass_UPlacementComponent) \
	DECLARE_SERIALIZER(UPlacementComponent)


#define FID_two_Source_BuildSim_Public_Interaction_UPlacementComponent_h_45_ENHANCED_CONSTRUCTORS \
	/** Deleted move- and copy-constructors, should never be used */ \
	UPlacementComponent(UPlacementComponent&&) = delete; \
	UPlacementComponent(const UPlacementComponent&) = delete; \
	DECLARE_VTABLE_PTR_HELPER_CTOR(NO_API, UPlacementComponent); \
	DEFINE_VTABLE_PTR_HELPER_CTOR_CALLER(UPlacementComponent); \
	DEFINE_DEFAULT_CONSTRUCTOR_CALL(UPlacementComponent) \
	NO_API virtual ~UPlacementComponent();


#define FID_two_Source_BuildSim_Public_Interaction_UPlacementComponent_h_42_PROLOG
#define FID_two_Source_BuildSim_Public_Interaction_UPlacementComponent_h_45_GENERATED_BODY \
PRAGMA_DISABLE_DEPRECATION_WARNINGS \
public: \
	FID_two_Source_BuildSim_Public_Interaction_UPlacementComponent_h_45_RPC_WRAPPERS_NO_PURE_DECLS \
	FID_two_Source_BuildSim_Public_Interaction_UPlacementComponent_h_45_INCLASS_NO_PURE_DECLS \
	FID_two_Source_BuildSim_Public_Interaction_UPlacementComponent_h_45_ENHANCED_CONSTRUCTORS \
private: \
PRAGMA_ENABLE_DEPRECATION_WARNINGS


class UPlacementComponent;

// ********** End Class UPlacementComponent ********************************************************

#undef CURRENT_FILE_ID
#define CURRENT_FILE_ID FID_two_Source_BuildSim_Public_Interaction_UPlacementComponent_h

// ********** Begin Enum EPlacementMode ************************************************************
#define FOREACH_ENUM_EPLACEMENTMODE(op) \
	op(EPlacementMode::None) \
	op(EPlacementMode::PlaceBuilding) \
	op(EPlacementMode::ConnectBelt) 

enum class EPlacementMode : uint8;
template<> struct TIsUEnumClass<EPlacementMode> { enum { Value = true }; };
template<> UE_NODEBUG BUILDSIM_NON_ATTRIBUTED_API UEnum* StaticEnum<EPlacementMode>();
// ********** End Enum EPlacementMode **************************************************************

PRAGMA_ENABLE_DEPRECATION_WARNINGS
