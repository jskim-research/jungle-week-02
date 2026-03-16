#pragma once
#include "ComputedView.h"
#include "EditorViewportCameraTransform.h"
#include "EditorViewportViewState.h"
#include "Runtime/Core/Public/Math/Matrix.h"
#include "Runtime/Core/Public/Math/CameraMath.h"
class FViewportViewBuilder
{
  public:
    /**
     * Builds the final view information used for rendering an editor viewport.
     * This function computes View matrix, Projection matrix.
     *
     * \param InCameraState   Current camera transform.
     * \param InViewState     View configuration such as projection mode, FOV,
     *                        near/far planes, and orthographic settings.
     * \param InViewportWidth Width of the viewport in pixels.
     * \param InViewportHeight Height of the viewport in pixels.
     *
     * \return Fully computed view data used for rendering.
     */
    static FEditorComputedView Build(const FViewportCameraTransform &InCameraState,
                                     const FEditorViewportViewState   &InViewState,
                                     float InViewportWidth, float InViewportHeight);
};