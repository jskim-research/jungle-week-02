#pragma once

#include "HAL/Platform.h"
#include <vector>
#include <windows.h>

class FEngine;
class FGenericApplication;

class FEngineLoop
{
  public:
    FEngineLoop();
    virtual ~FEngineLoop() {}

  public:
    /**
     * Pre-Initialize the main loop - parse command line, sets up GIsEditor, etc.
     *
     * @param CmdLine The command line.
     * @return The error level; 0 if successful, > 0 if there were errors.
     **/
    int32 PreInit(const TCHAR *CmdLine);

    /**
     * Initialize the main loop (the rest of the initialization).
     *
     * @return The error level; 0 if successful, > 0 if there were errors.
     */
    virtual int32 Init();

    /** Performs shut down. */
    void Exit();

    /** Advances the main loop. */
    virtual void Tick();

  private:
    FGenericApplication *Application = nullptr;
    FEngine             *Engine = nullptr;
    bool                 bIsRunning = false;
};