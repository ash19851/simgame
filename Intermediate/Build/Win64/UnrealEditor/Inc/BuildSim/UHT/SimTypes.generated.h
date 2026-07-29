// Copyright Epic Games, Inc. All Rights Reserved.
/*===========================================================================
	Generated code exported from UnrealHeaderTool.
	DO NOT modify this manually! Edit the corresponding .h files instead!
===========================================================================*/

// IWYU pragma: private, include "Sim/SimTypes.h"

#ifdef BUILDSIM_SimTypes_generated_h
#error "SimTypes.generated.h already included, missing '#pragma once' in SimTypes.h"
#endif
#define BUILDSIM_SimTypes_generated_h

#include "UObject/ObjectMacros.h"
#include "UObject/ReflectedTypeAccessors.h"
#include "Templates/IsUEnumClass.h"
#include "UObject/ScriptMacros.h"

PRAGMA_DISABLE_DEPRECATION_WARNINGS

// ********** Begin ScriptStruct FItemStack ********************************************************
struct Z_Construct_UScriptStruct_FItemStack_Statics;
BUILDSIM_API UScriptStruct* Z_Construct_UScriptStruct_FItemStack(ETypeConstructPhase);

#define FID_two_Source_BuildSim_Public_Sim_SimTypes_h_38_GENERATED_BODY \
	friend struct ::Z_Construct_UScriptStruct_FItemStack_Statics; \
	UE_NODEBUG static UScriptStruct* StaticStruct() { return Z_Construct_UScriptStruct_FItemStack(ETypeConstructPhase::Inner); }


struct FItemStack;
// ********** End ScriptStruct FItemStack **********************************************************

// ********** Begin ScriptStruct FLink *************************************************************
struct Z_Construct_UScriptStruct_FLink_Statics;
BUILDSIM_API UScriptStruct* Z_Construct_UScriptStruct_FLink(ETypeConstructPhase);

#define FID_two_Source_BuildSim_Public_Sim_SimTypes_h_51_GENERATED_BODY \
	friend struct ::Z_Construct_UScriptStruct_FLink_Statics; \
	UE_NODEBUG static UScriptStruct* StaticStruct() { return Z_Construct_UScriptStruct_FLink(ETypeConstructPhase::Inner); }


struct FLink;
// ********** End ScriptStruct FLink ***************************************************************

// ********** Begin ScriptStruct FBuildingSaveData *************************************************
struct Z_Construct_UScriptStruct_FBuildingSaveData_Statics;
BUILDSIM_API UScriptStruct* Z_Construct_UScriptStruct_FBuildingSaveData(ETypeConstructPhase);

#define FID_two_Source_BuildSim_Public_Sim_SimTypes_h_64_GENERATED_BODY \
	friend struct ::Z_Construct_UScriptStruct_FBuildingSaveData_Statics; \
	UE_NODEBUG static UScriptStruct* StaticStruct() { return Z_Construct_UScriptStruct_FBuildingSaveData(ETypeConstructPhase::Inner); }


struct FBuildingSaveData;
// ********** End ScriptStruct FBuildingSaveData ***************************************************

// ********** Begin ScriptStruct FBeltItemSave *****************************************************
struct Z_Construct_UScriptStruct_FBeltItemSave_Statics;
BUILDSIM_API UScriptStruct* Z_Construct_UScriptStruct_FBeltItemSave(ETypeConstructPhase);

#define FID_two_Source_BuildSim_Public_Sim_SimTypes_h_143_GENERATED_BODY \
	friend struct ::Z_Construct_UScriptStruct_FBeltItemSave_Statics; \
	UE_NODEBUG static UScriptStruct* StaticStruct() { return Z_Construct_UScriptStruct_FBeltItemSave(ETypeConstructPhase::Inner); }


struct FBeltItemSave;
// ********** End ScriptStruct FBeltItemSave *******************************************************

// ********** Begin ScriptStruct FBeltSaveData *****************************************************
struct Z_Construct_UScriptStruct_FBeltSaveData_Statics;
BUILDSIM_API UScriptStruct* Z_Construct_UScriptStruct_FBeltSaveData(ETypeConstructPhase);

#define FID_two_Source_BuildSim_Public_Sim_SimTypes_h_171_GENERATED_BODY \
	friend struct ::Z_Construct_UScriptStruct_FBeltSaveData_Statics; \
	UE_NODEBUG static UScriptStruct* StaticStruct() { return Z_Construct_UScriptStruct_FBeltSaveData(ETypeConstructPhase::Inner); }


struct FBeltSaveData;
// ********** End ScriptStruct FBeltSaveData *******************************************************

#undef CURRENT_FILE_ID
#define CURRENT_FILE_ID FID_two_Source_BuildSim_Public_Sim_SimTypes_h

// ********** Begin Enum ESplitterMode *************************************************************
#define FOREACH_ENUM_ESPLITTERMODE(op) \
	op(ESplitterMode::Splitter) \
	op(ESplitterMode::Merger) 

enum class ESplitterMode : uint8;
template<> struct TIsUEnumClass<ESplitterMode> { enum { Value = true }; };
template<> UE_NODEBUG BUILDSIM_NON_ATTRIBUTED_API UEnum* StaticEnum<ESplitterMode>();
// ********** End Enum ESplitterMode ***************************************************************

// ********** Begin Enum ESplitterStrategy *********************************************************
#define FOREACH_ENUM_ESPLITTERSTRATEGY(op) \
	op(ESplitterStrategy::RoundRobin) \
	op(ESplitterStrategy::Priority) \
	op(ESplitterStrategy::Filter) 

enum class ESplitterStrategy : uint8;
template<> struct TIsUEnumClass<ESplitterStrategy> { enum { Value = true }; };
template<> UE_NODEBUG BUILDSIM_NON_ATTRIBUTED_API UEnum* StaticEnum<ESplitterStrategy>();
// ********** End Enum ESplitterStrategy ***********************************************************

PRAGMA_ENABLE_DEPRECATION_WARNINGS
