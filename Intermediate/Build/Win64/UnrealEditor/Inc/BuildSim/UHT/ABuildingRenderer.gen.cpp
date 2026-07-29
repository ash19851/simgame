// Copyright Epic Games, Inc. All Rights Reserved.
/*===========================================================================
	Generated code exported from UnrealHeaderTool.
	DO NOT modify this manually! Edit the corresponding .h files instead!
===========================================================================*/

#include "UObject/GeneratedCppIncludes.h"
#include "Actor/ABuildingRenderer.h"
#include "GameplayTagContainer.h"

PRAGMA_DISABLE_DEPRECATION_WARNINGS
static_assert(!UE_WITH_CONSTINIT_UOBJECT, "This generated code can only be compiled with !UE_WITH_CONSTINIT_UOBJECT");
void EmptyLinkFunctionForGeneratedCodeABuildingRenderer() {}

// ********** Begin Cross Module References ********************************************************
ENGINE_API UClass* Z_Construct_UClass_AActor(ETypeConstructPhase);
GAMEPLAYTAGS_API UScriptStruct* Z_Construct_UScriptStruct_FGameplayTag(ETypeConstructPhase);
ENGINE_API UClass* Z_Construct_UClass_UInstancedStaticMeshComponent(ETypeConstructPhase);
ENGINE_API UClass* Z_Construct_UClass_UStaticMesh(ETypeConstructPhase);
// ********** End Cross Module References **********************************************************

// ********** Begin Same Module References *********************************************************
UPackage* Z_Construct_UPackage__Script_BuildSim(ETypeConstructPhase);
BUILDSIM_API UClass* Z_Construct_UClass_ABuildingRenderer(ETypeConstructPhase);
BUILDSIM_API UClass* Z_Construct_UClass_ABuildingRenderer(ETypeConstructPhase);
BUILDSIM_API UClass* Z_Construct_UClass_UBuildingSubsystem(ETypeConstructPhase);
BUILDSIM_API UClass* Z_Construct_UClass_USimRootSubsystem(ETypeConstructPhase);
// ********** End Same Module References ***********************************************************
#define UHT_STRUCT_BASE(INIT) UE::CodeGen::ConstInit::TCompiledInObjectPtr<const FStructBaseChain>(UE::Private::AsStructBaseChain(INIT))

// ********** Begin Class ABuildingRenderer ********************************************************
#ifdef UHT_STATICS
#error UHT_STATICS already defined
#endif
#define UHT_STATICS Z_Construct_UClass_ABuildingRenderer_Statics
struct UHT_STATICS
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Type_MetaData[] = {
#if !UE_BUILD_SHIPPING
		{ "Comment", "/**\n * Renders all buildings as instanced meshes, one ISM per building type.\n *\n * Like ABeltRenderer but for buildings: each tick we mirror the building\n * instances from the sim into ISM transforms. Buildings don't move once\n * placed, so we only rebuild when the count changes \xe2\x80\x94 but for the skeleton\n * we just rebuild every tick (cheap at this scale).\n *\n * The mesh is color-coded per type using per-instance custom data so the\n * player can tell a miner from a factory from a splitter at a glance.\n */" },
#endif
		{ "IncludePath", "Actor/ABuildingRenderer.h" },
		{ "ModuleRelativePath", "Public/Actor/ABuildingRenderer.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Renders all buildings as instanced meshes, one ISM per building type.\n\nLike ABeltRenderer but for buildings: each tick we mirror the building\ninstances from the sim into ISM transforms. Buildings don't move once\nplaced, so we only rebuild when the count changes \xe2\x80\x94 but for the skeleton\nwe just rebuild every tick (cheap at this scale).\n\nThe mesh is color-coded per type using per-instance custom data so the\nplayer can tell a miner from a factory from a splitter at a glance." },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_Sim_MetaData[] = {
		{ "ModuleRelativePath", "Public/Actor/ABuildingRenderer.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_Buildings_MetaData[] = {
		{ "ModuleRelativePath", "Public/Actor/ABuildingRenderer.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_IsmByType_MetaData[] = {
		{ "EditInline", "true" },
		{ "ModuleRelativePath", "Public/Actor/ABuildingRenderer.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_MeshCube_MetaData[] = {
#if !UE_BUILD_SHIPPING
		{ "Comment", "// Per-type meshes so different building kinds are visually distinct by\n// shape (reliable across material setups, unlike material parameter names).\n" },
#endif
		{ "ModuleRelativePath", "Public/Actor/ABuildingRenderer.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Per-type meshes so different building kinds are visually distinct by\nshape (reliable across material setups, unlike material parameter names)." },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_MeshSphere_MetaData[] = {
		{ "ModuleRelativePath", "Public/Actor/ABuildingRenderer.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_MeshCylinder_MetaData[] = {
		{ "ModuleRelativePath", "Public/Actor/ABuildingRenderer.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_MeshCone_MetaData[] = {
		{ "ModuleRelativePath", "Public/Actor/ABuildingRenderer.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_LastSeenBuildingCount_MetaData[] = {
		{ "ModuleRelativePath", "Public/Actor/ABuildingRenderer.h" },
	};
#endif // WITH_METADATA

// ********** Begin Class ABuildingRenderer constinit property declarations ************************
	static const UECodeGen_Private::FObjectPropertyParams NewProp_Sim;
	static const UECodeGen_Private::FObjectPropertyParams NewProp_Buildings;
	static const UECodeGen_Private::FObjectPropertyParams NewProp_IsmByType_ValueProp;
	static const UECodeGen_Private::FStructPropertyParams NewProp_IsmByType_Key_KeyProp;
	static const UECodeGen_Private::FMapPropertyParams NewProp_IsmByType;
	static const UECodeGen_Private::FObjectPropertyParams NewProp_MeshCube;
	static const UECodeGen_Private::FObjectPropertyParams NewProp_MeshSphere;
	static const UECodeGen_Private::FObjectPropertyParams NewProp_MeshCylinder;
	static const UECodeGen_Private::FObjectPropertyParams NewProp_MeshCone;
	static const UECodeGen_Private::FIntPropertyParams NewProp_LastSeenBuildingCount;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
// ********** End Class ABuildingRenderer constinit property declarations **************************
	static FTypeConstructFunc* DependentSingletons[];
	static constexpr FCppClassTypeInfoStatic StaticCppClassTypeInfo = {
		TCppClassTypeTraits<ABuildingRenderer>::IsAbstract,
	};
	static const UECodeGen_Private::FClassParams ClassParams;
}; // struct UHT_STATICS

// ********** Begin Class ABuildingRenderer Property Definitions ***********************************
const UECodeGen_Private::FObjectPropertyParams UHT_STATICS::NewProp_Sim = { "Sim", nullptr, (EPropertyFlags)0x0040000000002000, UECodeGen_Private::EPropertyGenFlags::Object, nullptr, nullptr, 1, STRUCT_OFFSET(ABuildingRenderer, Sim), Z_Construct_UClass_USimRootSubsystem, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_Sim_MetaData), NewProp_Sim_MetaData) };
const UECodeGen_Private::FObjectPropertyParams UHT_STATICS::NewProp_Buildings = { "Buildings", nullptr, (EPropertyFlags)0x0040000000002000, UECodeGen_Private::EPropertyGenFlags::Object, nullptr, nullptr, 1, STRUCT_OFFSET(ABuildingRenderer, Buildings), Z_Construct_UClass_UBuildingSubsystem, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_Buildings_MetaData), NewProp_Buildings_MetaData) };
const UECodeGen_Private::FObjectPropertyParams UHT_STATICS::NewProp_IsmByType_ValueProp = { "IsmByType", nullptr, (EPropertyFlags)0x0000000000080008, UECodeGen_Private::EPropertyGenFlags::Object, nullptr, nullptr, 1, 1, Z_Construct_UClass_UInstancedStaticMeshComponent, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FStructPropertyParams UHT_STATICS::NewProp_IsmByType_Key_KeyProp = { "IsmByType_Key", nullptr, (EPropertyFlags)0x0000000000080008, UECodeGen_Private::EPropertyGenFlags::Struct, nullptr, nullptr, 1, 0, Z_Construct_UScriptStruct_FGameplayTag, METADATA_PARAMS(0, nullptr) }; // 63c9638e64e309ea70a1c1e4688171f6669f0b1b
const UECodeGen_Private::FMapPropertyParams UHT_STATICS::NewProp_IsmByType = { "IsmByType", nullptr, (EPropertyFlags)0x0040008000002008, UECodeGen_Private::EPropertyGenFlags::Map, nullptr, nullptr, 1, STRUCT_OFFSET(ABuildingRenderer, IsmByType), EMapPropertyFlags::None, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_IsmByType_MetaData), NewProp_IsmByType_MetaData) }; // 63c9638e64e309ea70a1c1e4688171f6669f0b1b
const UECodeGen_Private::FObjectPropertyParams UHT_STATICS::NewProp_MeshCube = { "MeshCube", nullptr, (EPropertyFlags)0x0040000000002000, UECodeGen_Private::EPropertyGenFlags::Object, nullptr, nullptr, 1, STRUCT_OFFSET(ABuildingRenderer, MeshCube), Z_Construct_UClass_UStaticMesh, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_MeshCube_MetaData), NewProp_MeshCube_MetaData) };
const UECodeGen_Private::FObjectPropertyParams UHT_STATICS::NewProp_MeshSphere = { "MeshSphere", nullptr, (EPropertyFlags)0x0040000000002000, UECodeGen_Private::EPropertyGenFlags::Object, nullptr, nullptr, 1, STRUCT_OFFSET(ABuildingRenderer, MeshSphere), Z_Construct_UClass_UStaticMesh, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_MeshSphere_MetaData), NewProp_MeshSphere_MetaData) };
const UECodeGen_Private::FObjectPropertyParams UHT_STATICS::NewProp_MeshCylinder = { "MeshCylinder", nullptr, (EPropertyFlags)0x0040000000002000, UECodeGen_Private::EPropertyGenFlags::Object, nullptr, nullptr, 1, STRUCT_OFFSET(ABuildingRenderer, MeshCylinder), Z_Construct_UClass_UStaticMesh, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_MeshCylinder_MetaData), NewProp_MeshCylinder_MetaData) };
const UECodeGen_Private::FObjectPropertyParams UHT_STATICS::NewProp_MeshCone = { "MeshCone", nullptr, (EPropertyFlags)0x0040000000002000, UECodeGen_Private::EPropertyGenFlags::Object, nullptr, nullptr, 1, STRUCT_OFFSET(ABuildingRenderer, MeshCone), Z_Construct_UClass_UStaticMesh, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_MeshCone_MetaData), NewProp_MeshCone_MetaData) };
const UECodeGen_Private::FIntPropertyParams UHT_STATICS::NewProp_LastSeenBuildingCount = { "LastSeenBuildingCount", nullptr, (EPropertyFlags)0x0040000000002000, UECodeGen_Private::EPropertyGenFlags::Int, nullptr, nullptr, 1, STRUCT_OFFSET(ABuildingRenderer, LastSeenBuildingCount), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_LastSeenBuildingCount_MetaData), NewProp_LastSeenBuildingCount_MetaData) };
const UECodeGen_Private::FPropertyParamsBase* const UHT_STATICS::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_Sim,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_Buildings,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_IsmByType_ValueProp,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_IsmByType_Key_KeyProp,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_IsmByType,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_MeshCube,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_MeshSphere,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_MeshCylinder,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_MeshCone,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_LastSeenBuildingCount,
};
static_assert(UE_ARRAY_COUNT(UHT_STATICS::PropPointers) < 2048);
// ********** End Class ABuildingRenderer Property Definitions *************************************
FTypeConstructFunc* UHT_STATICS::DependentSingletons[] = {
	(FTypeConstructFunc*)Z_Construct_UClass_AActor,
	(FTypeConstructFunc*)Z_Construct_UPackage__Script_BuildSim,
};
static_assert(UE_ARRAY_COUNT(UHT_STATICS::DependentSingletons) < 16);
const UECodeGen_Private::FClassParams UHT_STATICS::ClassParams = {
	&Z_Construct_UClass_ABuildingRenderer,
	"Engine",
	&StaticCppClassTypeInfo,
	DependentSingletons,
	nullptr,
	UHT_STATICS::PropPointers,
	nullptr,
	UE_ARRAY_COUNT(DependentSingletons),
	0,
	UE_ARRAY_COUNT(UHT_STATICS::PropPointers),
	0,
	0x008000A4u,
	METADATA_PARAMS(UE_ARRAY_COUNT(UHT_STATICS::Type_MetaData), UHT_STATICS::Type_MetaData)
};
FClassRegistrationInfo Z_Registration_Info_UClass_ABuildingRenderer;
UClass* Z_Construct_UClass_ABuildingRenderer(ETypeConstructPhase Phase)
{
	if (Phase == ETypeConstructPhase::Inner)
	{
		using TClass = ABuildingRenderer;
		if (!Z_Registration_Info_UClass_ABuildingRenderer.InnerSingleton)
		{
			GetPrivateStaticClassBody(
				TClass::StaticPackage(),
				TEXT("BuildingRenderer"),
				Z_Registration_Info_UClass_ABuildingRenderer.InnerSingleton,
				nullptr,
				DataSizeOf<TClass>(),
				alignof(TClass),
				TClass::StaticClassFlags,
				TClass::StaticClassCastFlags(),
				TClass::StaticConfigName(),
				(UClass::ClassConstructorType)InternalConstructor<TClass>,
				(UClass::ClassVTableHelperCtorCallerType)InternalVTableHelperCtorCaller<TClass>,
				UOBJECT_CPPCLASS_STATICFUNCTIONS_FORCLASS(TClass),
				&TClass::Super::StaticClass,
				&TClass::WithinClass::StaticClass
			);
		}
		return Z_Registration_Info_UClass_ABuildingRenderer.InnerSingleton;
	}
	if (!Z_Registration_Info_UClass_ABuildingRenderer.OuterSingleton)
	{
		UECodeGen_Private::ConstructUClass(Z_Registration_Info_UClass_ABuildingRenderer.OuterSingleton, UHT_STATICS::ClassParams);
	}
	return Z_Registration_Info_UClass_ABuildingRenderer.OuterSingleton;
}
#undef UHT_STATICS
DEFINE_VTABLE_PTR_HELPER_CTOR_NS(, ABuildingRenderer);
ABuildingRenderer::~ABuildingRenderer() {}
// ********** End Class ABuildingRenderer **********************************************************

// ********** Begin Registration *******************************************************************
#ifdef UHT_STATICS
#error UHT_STATICS already defined
#endif
#define UHT_STATICS Z_CompiledInDeferFile_FID_two_Source_BuildSim_Public_Actor_ABuildingRenderer_h__Script_BuildSim_Statics
struct UHT_STATICS
{
	static constexpr FClassRegisterCompiledInInfo ClassInfo[] = {
		{ Z_Construct_UClass_ABuildingRenderer, TEXT("ABuildingRenderer"), &Z_Registration_Info_UClass_ABuildingRenderer, CONSTRUCT_RELOAD_VERSION_INFO(FClassReloadVersionInfo, sizeof(ABuildingRenderer), 1107461976U) },
	};
}; // UHT_STATICS 
static FRegisterCompiledInInfo Z_CompiledInDeferFile_FID_two_Source_BuildSim_Public_Actor_ABuildingRenderer_h__Script_BuildSim_d730640974e46cc0fb44f6e28c60ce2dd0960c68{
	TEXT("/Script/BuildSim"),
	UHT_STATICS::ClassInfo, UE_ARRAY_COUNT(UHT_STATICS::ClassInfo),
	nullptr, 0,
	nullptr, 0,
	nullptr, 0,
};
#undef UHT_STATICS
// ********** End Registration *********************************************************************
#undef UHT_STRUCT_BASE

PRAGMA_ENABLE_DEPRECATION_WARNINGS
