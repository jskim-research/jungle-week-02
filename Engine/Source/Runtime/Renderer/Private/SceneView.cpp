#include "SceneView.h"
#include "ComputedView.h"

void FSceneView::SetComputedView(const FEditorComputedView &InComputedView)
{
    ViewMatrix = InComputedView.ViewMatrix;
    ProjectionMatrix = InComputedView.ProjectionMatrix;
    EyePosition = InComputedView.EyePosition;
    ViewWidth = InComputedView.ViewWidth;
    ViewHeight = InComputedView.ViewHeight;
}