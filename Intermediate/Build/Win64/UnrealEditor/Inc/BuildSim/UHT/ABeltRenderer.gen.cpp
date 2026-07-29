// Copyright Epic Games, Inc. All Rights Reserved.
/*===========================================================================
	Generated code exported from UnrealHeaderTool.
	DO NOT modify this manually! Edit the corresponding .h files instead!
===========================================================================*/

#include "UObject/GeneratedCppIncludes.h"
#include "Actor/ABeltRenderer.h"

PRAGMA_DISABLE_DEPRECATION_WARNINGS
static_assert(!UE_WITH_CONSTINIT_UOBJECT, "This generated code can only be compiled with !UE_WITH_CONSTINIT_UOBJECT");
void EmptyLinkFunctionForGeneratedCodeABeltRenderer() {}

// ********** Begin Cross Module References ********************************************************
ENGINE_API UClass* Z_Construct_UClass_AActor(ETypeConstructPhase);
ENGINE_API UClass* Z_Construct_UClass_UInstancedStaticMeshComponent(ETypeConstructPhase);
ENGINE_API UClass* Z_Construct_UClass_UStaticMesh(ETypeConstructPhase);
// ********** End Cross Module References **********************************************************

// ********** Begin Same Module References *********************************************************
UPackage* Z_Construct_UPackage__Script_BuildSim(ETypeConstructPhase);
BUILDSIM_API UClass* Z_Construct_UClass_ABeltRenderer(ETypeConstructPhase);
BUILDSIM_API UClass* Z_Construct_UClass_ABeltRenderer(ETypeConstructPhase);
BUILDSIM_API UClass* Z_Construct_UClass_UBuildingSubsystem(ETypeConstructPhase);
BUILDSIM_API UClass* Z_Construct_UClass_ULogisticsSubsystem(ETypeConstructPhase);
BUILDSIM_API UClass* Z_Construct_UClass_USimRootSubsystem(ETypeConstructPhase);
// ********** End Same Module References ***********************************************************
#define UHT_STRUCT_BASE(INIT) UE::CodeGen::ConstInit::TCompiledInObjectPtr<const FStructBaseChain>(UE::Private::AsStructBaseChain(INIT))

// ********** Begin Class ABeltRenderer ************************************************************
#ifdef UHT_STATICS
#error UHT_STATICS already defined
#endif
#define UHT_STATICS Z_Construct_UClass_ABeltRenderer_Statics
struct UHT_STATICS
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Type_MetaData[] = {
#if !UE_BUILD_SHIPPING
		{ "Comment", "/**\n * Renders every item on every belt as an instanced mesh.\n *\n * Strategy: one InstancedStaticMeshComponent per item tag. Each frame we walk\n * the logistics subsystem, map every belt item into world space using the\n * belt's From/To building positions, and rebuild the instance transforms.\n *\n * Because all items of a given type share a single ISM, we render tens of\n * thousands of items in essentially one draw call per type \xe2\x80\x94 this is the only\n * sane way to visualize belt flow at factory scale.\n *\n * The mesh defaults to a small cube; for a real game you'd swap to an item-\n * specific mesh per tag. This actor is presentation-only \xe2\x80\x94 it never writes\n * back into the simulation.\n */" },
#endif
		{ "IncludePath", "Actor/ABeltRenderer.h" },
		{ "ModuleRelativePath", "Public/Actor/ABeltRenderer.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Renders every item on every belt as an instanced mesh.\n\nStrategy: one InstancedStaticMeshComponent per item tag. Each frame we walk\nthe logistics subsystem, map every belt item into world space using the\nbelt's From/To building positions, and rebuild the instance transforms.\n\nBecause all items of a given type share a single ISM, we render tens of\nthousands of items in essentially one draw call per type \xe2\x80\x94 this is the only\nsane way to visualize belt flow at factory scale.\n\nThe mesh defaults to a small cube; for a real game you'd swap to an item-\nspecific mesh per tag. This actor is presentation-only \xe2\x80\x94 it never writes\nback into the simulation." },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_Sim_MetaData[] = {
		{ "ModuleRelativePath", "Public/Actor/ABeltRenderer.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_Buildings_MetaData[] = {
		{ "ModuleRelativePath", "Public/Actor/ABeltRenderer.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_Logistics_MetaData[] = {
		{ "ModuleRelativePath", "Public/Actor/ABeltRenderer.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_IsmsByItem_MetaData[] = {
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** ISMs keyed by the item tag's represented FGameplayTag's runtime name. */" },
#endif
		{ "EditInline", "true" },
		{ "ModuleRelativePath", "Public/Actor/ABeltRenderer.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "ISMs keyed by the item tag's represented FGameplayTag's runtime name." },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_DefaultMesh_MetaData[] = {
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Shared cube mesh used for every item type in this skeleton. */" },
#endif
		{ "ModuleRelativePath", "Public/Actor/ABeltRenderer.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Shared cube mesh used for every item type in this skeleton." },
#endif
	};
#endif // WITH_METADATA

// ********** Begin Class ABeltRenderer constinit property declarations ****************************
	static const UECodeGen_Private::FObjectPropertyParams NewProp_Sim;
	static const UECodeGen_Private::FObjectPropertyParams NewProp_Buildings;
	static const UECodeGen_Private::FObjectPropertyParams NewProp_Logistics;
	static const UECodeGen_Private::FObjectPropertyParams NewProp_IsmsByItem_ValueProp;
	static const UECodeGen_Private::FNamePropertyParams NewProp_IsmsByItem_Key_KeyProp;
	static const UECodeGen_Private::FMapPropertyParams NewProp_IsmsByItem;
	static const UECodeGen_Private::FObjectPropertyParams NewProp_DefaultMesh;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
// ********** End Class ABeltRenderer constinit property declarations ******************************
	static FTypeConstructFunc* DependentSingletons[];
	static constexpr FCppClassTypeInfoStatic StaticCppClassTypeInfo = {
		TCppClassTypeTraits<ABeltRenderer>::IsAbstract,
	};
	static const UECodeGen_Private::FClassParams ClassParams;
}; // struct UHT_STATICS

// ********** Begin Class ABeltRenderer Property Definitions ***************************************
const UECodeGen_Private::FObjectPropertyParams UHT_STATICS::NewProp_Sim = { "Sim", nullptr, (EPropertyFlags)0x0040000000002000, UECodeGen_Private::EPropertyGenFlags::Object, nullptr, nullptr, 1, STRUCT_OFFSET(ABeltRenderer, Sim), Z_Construct_UClass_USimRootSubsystem, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_Sim_MetaData), NewProp_Sim_MetaData) };
const UECodeGen_Private::FObjectPropertyParams UHT_STATICS::NewProp_Buildings = { "Buildings", nullptr, (EPropertyFlags)0x0040000000002000, UECodeGen_Private::EPropertyGenFlags::Object, nullptr, nullptr, 1, STRUCT_OFFSET(ABeltRenderer, Buildings), Z_Construct_UClass_UBuildingSubsystem, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_Buildings_MetaData), NewProp_Buildings_MetaData) };
const UECodeGen_Private::FObjectPropertyParams UHT_STATICS::NewProp_Logistics = { "Logistics", nullptr, (EPropertyFlags)0x0040000000002000, UECodeGen_Private::EPropertyGenFlags::Object, nullptr, nullptr, 1, STRUCT_OFFSET(ABeltRenderer, Logistics), Z_Construct_UClass_ULogisticsSubsystem, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_Logistics_MetaData), NewProp_Logistics_MetaData) };
const UECodeGen_Private::FObjectPropertyParams UHT_STATICS::NewProp_IsmsByItem_ValueProp = { "IsmsByItem", nullptr, (EPropertyFlags)0x0000000000080008, UECodeGen_Private::EPropertyGenFlags::Object, nullptr, nullptr, 1, 1, Z_Construct_UClass_UInstancedStaticMeshComponent, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FNamePropertyParams UHT_STATICS::NewProp_IsmsByItem_Key_KeyProp = { "IsmsByItem_Key", nullptr, (EPropertyFlags)0x0000000000080008, UECodeGen_Private::EPropertyGenFlags::Name, nullptr, nullptr, 1, 0, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FMapPropertyParams UHT_STATICS::NewProp_IsmsByItem = { "IsmsByItem", nullptr, (EPropertyFlags)0x0040008000002008, UECodeGen_Private::EPropertyGenFlags::Map, nullptr, nullptr, 1, STRUCT_OFFSET(ABeltRenderer, IsmsByItem), EMapPropertyFlags::None, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_IsmsByItem_MetaData), NewProp_IsmsByItem_MetaData) };
const UECodeGen_Private::FObjectPropertyParams UHT_STATICS::NewProp_DefaultMesh = { "DefaultMesh", nullptr, (EPropertyFlags)0x0040000000002000, UECodeGen_Private::EPropertyGenFlags::Object, nullptr, nullptr, 1, STRUCT_OFFSET(ABeltRenderer, DefaultMesh), Z_Construct_UClass_UStaticMesh, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_DefaultMesh_MetaData), NewProp_DefaultMesh_MetaData) };
const UECodeGen_Private::FPropertyParamsBase* const UHT_STATICS::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_Sim,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_Buildings,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_Logistics,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_IsmsByItem_ValueProp,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_IsmsByItem_Key_KeyProp,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_IsmsByItem,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_DefaultMesh,
};
static_assert(UE_ARRAY_COUNT(UHT_STATICS::PropPointers) < 2048);
// ********** End Class ABeltRenderer Property Definitions *****************************************
FTypeConstructFunc* UHT_STATICS::DependentSingletons[] = {
	(FTypeConstructFunc*)Z_Construct_UClass_AActor,
	(FTypeConstructFunc*)Z_Construct_UPackage__Script_BuildSim,
};
static_assert(UE_ARRAY_COUNT(UHT_STATICS::DependentSingletons) < 16);
const UECodeGen_Private::FClassParams UHT_STATICS::ClassParams = {
	&Z_Construct_UClass_ABeltRenderer,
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
FClassRegistrationInfo Z_Registration_Info_UClass_ABeltRenderer;
UClass* Z_Construct_UClass_ABeltRenderer(ETypeConstructPhase Phase)
{
	if (Phase == ETypeConstructPhase::Inner)
	{
		using TClass = ABeltRenderer;
		if (!Z_Registration_Info_UClass_ABeltRenderer.InnerSingleton)
		{
			GetPrivateStaticClassBody(
				TClass::StaticPackage(),
				TEXT("BeltRenderer"),
				Z_Registration_Info_UClass_ABeltRenderer.InnerSingleton,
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
		return Z_Registration_Info_UClass_ABeltRenderer.InnerSingleton;
	}
	if (!Z_Registration_Info_UClass_ABeltRenderer.OuterSingleton)
	{
		UECodeGen_Private::ConstructUClass(Z_Registration_Info_UClass_ABeltRenderer.OuterSingleton, UHT_STATICS::ClassParams);
	}
	return Z_Registration_Info_UClass_ABeltRenderer.OuterSingleton;
}
#undef UHT_STATICS
DEFINE_VTABLE_PTR_HELPER_CTOR_NS(, ABeltRenderer);
ABeltRenderer::~ABeltRenderer() {}
// ********** End Class ABeltRenderer **************************************************************

// ********** Begin Registration *******************************************************************
#ifdef UHT_STATICS
#error UHT_STATICS already defined
#endif
#define UHT_STATICS Z_CompiledInDeferFile_FID_two_Source_BuildSim_Public_Actor_ABeltRenderer_h__Script_BuildSim_Statics
struct UHT_STATICS
{
	static constexpr FClassRegisterCompiledInInfo ClassInfo[] = {
		{ Z_Construct_UClass_ABeltRenderer, TEXT("ABeltRenderer"), &Z_Registration_Info_UClass_ABeltRenderer, CONSTRUCT_RELOAD_VERSION_INFO(FClassReloadVersionInfo, sizeof(ABeltRenderer), 1163045862U) },
	};
}; // UHT_STATICS 
static FRegisterCompiledInInfo Z_CompiledInDeferFile_FID_two_Source_BuildSim_Public_Actor_ABeltRenderer_h__Script_BuildSim_bcd5fdd7a3b72dbe097125cf1a4bf7db1bd6c334{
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
