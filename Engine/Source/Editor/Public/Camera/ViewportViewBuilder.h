#pragma once
#include "ComputedView.h"
#include "EditorViewportCameraState.h"
#include "EditorViewportViewState.h"
class FViewportViewBuilder
{
  public:
    static FEditorComputedView Build(const FEditorViewportCameraState &InCameraState,
                                     const FEditorViewportViewState   &InViewState,
                                     float InViewportWidth, float InViewportHeight);
};