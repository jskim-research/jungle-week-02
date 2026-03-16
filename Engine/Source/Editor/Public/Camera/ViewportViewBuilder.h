#pragma once
#include "ComputedView.h"
#include "EditorViewportCameraTransform.h"
#include "EditorViewportViewState.h"
#include "Runtime/Core/Public/Math/Matrix.h"
#include "Runtime/Core/Public/Math/CameraMath.h"
class FViewportViewBuilder
{
  public:
    static FEditorComputedView Build(const FViewportCameraTransform &InCameraState,
                                     const FEditorViewportViewState   &InViewState,
                                     float InViewportWidth, float InViewportHeight);
};