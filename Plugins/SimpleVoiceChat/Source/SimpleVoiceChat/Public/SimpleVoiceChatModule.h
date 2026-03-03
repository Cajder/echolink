#pragma once

#include "Modules/ModuleManager.h"

class FSimpleVoiceChatModule : public IModuleInterface
{
public:
    virtual void StartupModule() override;
    virtual void ShutdownModule() override;
};
