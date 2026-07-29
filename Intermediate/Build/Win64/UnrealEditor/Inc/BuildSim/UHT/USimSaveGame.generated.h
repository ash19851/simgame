// Copyright Epic Games, Inc. All Rights Reserved.
/*===========================================================================
	Generated code exported from UnrealHeaderTool.
	DO NOT modify this manually! Edit the corresponding .h files instead!
===========================================================================*/

// IWYU pragma: private, include "Sim/USimSaveGame.h"

#ifdef BUILDSIM_USimSaveGame_generated_h
#error "USimSaveGame.generated.h already included, missing '#pragma once' in USimSaveGame.h"
#endif
#define BUILDSIM_USimSaveGame_generated_h

#include "UObject/ObjectMacros.h"
#include "UObject/ReflectedTypeAccessors.h"
#include "UObject/ScriptMacros.h"

PRAGMA_DISABLE_DEPRECATION_WARNINGS

// ********** Begin Class USimSaveGame *************************************************************
struct Z_Construct_UClass_USimSaveGame_Statics;
BUILDSIM_API UClass* Z_Construct_UClass_USimSaveGame(ETypeConstructPhase);

#define FID_two_Source_BuildSim_Public_Sim_USimSaveGame_h_16_INCLASS_NO_PURE_DECLS \
private: \
	friend struct ::Z_Construct_UClass_USimSaveGame_Statics; \
	friend BUILDSIM_API UClass* ::Z_Construct_UClass_USimSaveGame(ETypeConstructPhase); \
public: \
	DECLARE_CLASS2(USimSaveGame, USaveGame, COMPILED_IN_FLAGS(0), CASTCLASS_None, TEXT("/Script/BuildSim"), Z_Construct_UClass_USimSaveGame) \
	DECLARE_SERIALIZER(USimSaveGame)


#define FID_two_Source_BuildSim_Public_Sim_USimSaveGame_h_16_ENHANCED_CONSTRUCTORS \
	/** Deleted move- and copy-constructors, should never be used */ \
	USimSaveGame(USimSaveGame&&) = delete; \
	USimSaveGame(const USimSaveGame&) = delete; \
	DECLARE_VTABLE_PTR_HELPER_CTOR(NO_API, USimSaveGame); \
	DEFINE_VTABLE_PTR_HELPER_CTOR_CALLER(USimSaveGame); \
	DEFINE_DEFAULT_CONSTRUCTOR_CALL(USimSaveGame) \
	NO_API virtual ~USimSaveGame();


#define FID_two_Source_BuildSim_Public_Sim_USimSaveGame_h_13_PROLOG
#define FID_two_Source_BuildSim_Public_Sim_USimSaveGame_h_16_GENERATED_BODY \
PRAGMA_DISABLE_DEPRECATION_WARNINGS \
public: \
	FID_two_Source_BuildSim_Public_Sim_USimSaveGame_h_16_INCLASS_NO_PURE_DECLS \
	FID_two_Source_BuildSim_Public_Sim_USimSaveGame_h_16_ENHANCED_CONSTRUCTORS \
private: \
PRAGMA_ENABLE_DEPRECATION_WARNINGS


class USimSaveGame;

// ********** End Class USimSaveGame ***************************************************************

#undef CURRENT_FILE_ID
#define CURRENT_FILE_ID FID_two_Source_BuildSim_Public_Sim_USimSaveGame_h

PRAGMA_ENABLE_DEPRECATION_WARNINGS
