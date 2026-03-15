#pragma once

#include "Engine/Source/Runtime/Core/Public/Containers/Array.h"
#include "Engine/Source/Runtime/Core/Public/Containers/UnrealString.h"
#include "Engine/Source/Runtime/Core/Public/Logging/LogOutputDevice.h"
#include "Engine/Source/Runtime/Slate/Public/UIPanel.h"
#include "Runtime/Core/Public/HAL/Platform.h"

class SUIButton;

struct FLogEntry
{
    ELogVerbosity Verbosity;
    FString       Message;
};

class SOutputLog : public SUIPanel, public FLogOutputDevice
{
  public:
    explicit SOutputLog(FString name);
    virtual ~SOutputLog() override = default;

    // FLogOutputDevice
    void Log(ELogVerbosity Verbosity, const char *Message) override;

    // SUIPanel
    void Render() override;

    void Clear();

  private:
    TArray<FLogEntry> LogEntries;
    bool              bScrollToBottom = false;
    int32             size;
};
