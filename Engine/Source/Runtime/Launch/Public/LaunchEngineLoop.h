#pragma once
#include <windows.h>
#include <vector>
#include "Engine/Source/Runtime/Core/Public/HAL/Platform.h"
#include "Engine/Source/Runtime/Renderer/Public/RendererModule.h"

class FEngineLoop
{
public:
	/** Default constructor **/
	FEngineLoop();

	virtual ~FEngineLoop() {}

public:

	/**
	* Pre-Initialize the main loop - parse command line, sets up GIsEditor, etc.
	* 
	* @param CmdLine The command line.
	* @return The error level; 0 if successful, > 0 if there were errors.
	**/
	int32 PreInit(const TCHAR* CmdLine);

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

	bool IsExit() const { return bIsExit; }
	void   SethInstance(HINSTANCE hInInstance)
	{ 
		hInstance = hInInstance;
	}

private:
     bool bIsExit;
	 FRendererModule Renderer;
     HINSTANCE       hInstance;
};