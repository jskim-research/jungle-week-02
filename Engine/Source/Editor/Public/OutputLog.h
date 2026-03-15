#pragma once

#include "Containers/Array.h"
#include "Containers/UnrealString.h"
#include "Logging/LogOutputDevice.h"
#include "UIPanel.h"
#include "HAL/Platform.h"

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
