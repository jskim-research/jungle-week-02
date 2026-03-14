#pragma once

#include "HAL/Platform.h"
#include <vector>
#include "Engine/Source/Runtime/Core/Public/HAL/Platform.h"
#include "Engine/Source/Runtime/Renderer/Public/RendererModule.h"
#include "Scene.h"
#include <functional>

class SUIPanel;
class SUIText;
class SUISeparator;
class SUICombo;
class SUIButton;
class SUIEditableText;
class SUICheckbox;
class SUIHorizontalPanel;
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

	/** Performs shut down. */
	void Exit();

	/** Advances the main loop. */
	virtual void Tick();

	void   SethInstance(HINSTANCE hInInstance)
	{ 
		hInstance = hInInstance;
	}

private:
	 FRendererModule Renderer;
     HINSTANCE       hInstance;
	 // 테스트용 (실제론 UWorld 밑으로 가야함)
         FScene         *Scene;

	// 테스트용 UI (상태 관리가 필요. 나중에 객체로 수정)
    SUIPanel     *ControlPanel;

    SUIText      *HelloText;
    SUIText      *FPSText;
    SUISeparator *Separator;
    SUICombo     *PrimitiveCombo;
    SUIButton    *SpawnButton;
    SUIEditableText *SpawnNumEditText;
    SUIEditableText *SceneNameEditText;
    SUIButton       *NewSceneButton;
    SUIButton       *SaveSceneButton;
    SUIButton       *LoadSceneButton;
    SUICheckbox     *OrthogonalCheckbox;
    SUIEditableText *FOVEditText;
    SUIEditableText *CameraLocXEditText;
    SUIEditableText *CameraLocYEditText;
    SUIEditableText *CameraLocZEditText;
    SUIEditableText *CameraRotXEditText;
    SUIEditableText *CameraRotYEditText;
    SUIEditableText    *CameraRotZEditText;
    SUIHorizontalPanel *SpawnHorizontalPanel;
    SUIHorizontalPanel *CameraLocHorizontalPanel;
    SUIHorizontalPanel *CameraRotHorizontalPanel;
	
	SUIPanel *PropertyPanel;
    SUIEditableText *TranslationXEditText;
    SUIEditableText *TranslationYEditText;
    SUIEditableText *TranslationZEditText;
    SUIEditableText *RotationXEditText;
    SUIEditableText *RotationYEditText;
    SUIEditableText *RotationZEditText;
    SUIEditableText *ScaleXEditText;
    SUIEditableText *ScaleYEditText;
    SUIEditableText    *ScaleZEditText;
    SUIHorizontalPanel *TranslationHorizontalPanel;
    SUIHorizontalPanel *RotationHorizontalPanel;
    SUIHorizontalPanel *ScaleHorizontalPanel;

	SUIPanel *ConsolePanel;
    SUIText  *ConsoleDescText;
    SUIText  *ConsoleDescHelpText;
    SUIButton    *AddDebugTextButton;
    SUIButton    *AddDebugErrorButton;
    SUIButton    *ClearButton;
    SUIButton    *CopyButton;
    SUIButton    *OptionsButton;
    SUIEditableText *OptionsText;
    SUIText         *ConsoleBelowText;

    SUIHorizontalPanel *ConsolePanel_AboveButtons;

	std::function<void()> OnClicked;
  private:
    FGenericApplication *Application = nullptr;
    FEngine             *Engine = nullptr;
    bool                 bIsRunning = false;
};