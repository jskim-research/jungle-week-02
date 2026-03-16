#pragma once

#include "EditorViewportTypes.h"
#include "HAL/Platform.h"
#include "Math/Vector.h"
#include "Math/Vector4.h"
#include <d3d11.h>

class FD3D11DynamicRHI;
class FD3D11SimpleMeshPassRenderer;
class FSceneView;
struct FGizmoState;

struct FColor
{
    float R, G, B, A;

    FColor(float InR = 0.0f, float InG = 0.0f, float InB = 0.0f, float InA = 1.0f)
        : R(InR), G(InG), B(InB), A(InA)
    {
    }
};

class FEditorOverlayRenderer
{
  public:
    void Initialize(FD3D11DynamicRHI *InRHI, FD3D11SimpleMeshPassRenderer *InMeshRenderer);
    void Shutdown();

    void DrawGrid(const FSceneView &View, float HalfExtent, float Spacing);
    void DrawWorldAxes(const FSceneView &View, float AxisLength);

    void DrawTransformGizmo(const FSceneView &View, const FGizmoState &GizmoState);

  private:
    void DrawTranslationGizmo(const FSceneView &View, const FGizmoState &GizmoState);
    void DrawRotationGizmo(const FSceneView &View, const FGizmoState &GizmoState);
    void DrawScaleGizmo(const FSceneView &View, const FGizmoState &GizmoState);

    void DrawCylinderAxis(const FSceneView &View, const FVector &Origin, const FVector &Direction,
                          float Length, float Radius, const FColor &Color);

    void DrawConeAxis(const FSceneView &View, const FVector &Apex, const FVector &Direction,
                      float Height, float Radius, const FColor &Color);

    void DrawRing(const FSceneView &View, const FVector &Center, const FVector &Normal,
                  float Radius, int32 Segments, const FColor &Color);

    void DrawScaleHandle(const FSceneView &View, const FVector &Origin, const FVector &Direction,
                         float ShaftLength, float ShaftRadius, float HandleLength,
                         float HandleRadius, const FColor &Color);

  private:
    void DrawLine(const FSceneView &View, const FVector &Start, const FVector &End,
                  const FColor &Color);

    void DrawTriangle(const FSceneView &View, const FVector &A, const FVector &B, const FVector &C,
                      const FColor &Color);

    void BuildPerpendicularBasis(const FVector &Direction, FVector &OutTangent,
                                 FVector &OutBitangent) const;

  private:
    FD3D11DynamicRHI             *RHI = nullptr;
    FD3D11SimpleMeshPassRenderer *MeshRenderer = nullptr;
};