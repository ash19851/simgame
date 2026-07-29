#pragma once

#include "Modules/ModuleManager.h"

class FBuildSimModule : public IModuleInterface
{
public:
	virtual void StartupModule() override;
	virtual void ShutdownModule() override;
};
