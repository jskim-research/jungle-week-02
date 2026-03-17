#include "EditorOverlayRenderer.h"
#include "D3D11DynamicRHI.h"
#include "D3D11SimpleMeshPassRenderer.h"
#include "EditorViewportClient.h"
#include "SceneView.h"
#include <cmath>

namespace
{
    constexpr float Pi = 3.14159265358979323846f;
    constexpr float FullAlpha = 1.0f;

    const FColor GridMinorLineColor(0.25f, 0.25f, 0.25f, FullAlpha);
    const FColor GridMajorLineColor(0.40f, 0.40f, 0.40f, FullAlpha);

    const FColor WorldXAxisColor(1.0f, 0.2f, 0.2f, FullAlpha);
    const FColor WorldYAxisColor(0.2f, 1.0f, 0.2f, FullAlpha);
    const FColor WorldZAxisColor(0.2f, 0.6f, 1.0f, FullAlpha);

    const FColor GizmoXAxisColor(1.0f, 0.15f, 0.15f, FullAlpha);
    const FColor GizmoYAxisColor(0.15f, 1.0f, 0.15f, FullAlpha);
    const FColor GizmoZAxisColor(0.25f, 0.55f, 1.0f, FullAlpha);
} // namespace

struct FDebugLineVertex
{
    FVector Position;
};

struct FDebugTriangleVertex
{
    FVector Position;
};

void FEditorOverlayRenderer::Initialize(FD3D11DynamicRHI             *InRHI,
                                        FD3D11SimpleMeshPassRenderer *InMeshRenderer)
{
    RHI = InRHI;
    MeshRenderer = InMeshRenderer;
}

void FEditorOverlayRenderer::Shutdown()
{
    MeshRenderer = nullptr;
    RHI = nullptr;
}

void FEditorOverlayRenderer::DrawGrid(const FSceneView &View, float HalfExtent, float Spacing)
{
    const int32 LineCount = static_cast<int32>((HalfExtent * 2.0f) / Spacing);

    for (int32 Index = 0; Index <= LineCount; ++Index)
    {
        const float   Coord = -HalfExtent + Index * Spacing;
        const bool    bMajorLine = (static_cast<int32>(std::fabs(Coord)) % 500) == 0;
        const FColor &LineColor = bMajorLine ? GridMajorLineColor : GridMinorLineColor;

        DrawLine(View, FVector(-HalfExtent, Coord, 0.0f), FVector(HalfExtent, Coord, 0.0f),
                 LineColor);

        DrawLine(View, FVector(Coord, -HalfExtent, 0.0f), FVector(Coord, HalfExtent, 0.0f),
                 LineColor);
    }
}

// TODO: 무한한 길이로 수정 (화면 바로 바깥까지)
void FEditorOverlayRenderer::DrawWorldAxes(const FSceneView &View, float AxisLength)
{
    // DrawLine(View, FVector(0.0f, 0.0f, 0.0f), FVector(AxisLength, 0.0f, 0.0f), WorldXAxisColor);
    DrawLine(View, FVector(0.0f, 0.0f, 0.0f), FVector(AxisLength, 0.0f, 0.0f), FColor(1,0, 0, 1));

    // DrawLine(View, FVector(0.0f, 0.0f, 0.0f), FVector(0.0f, AxisLength, 0.0f), WorldYAxisColor);
    DrawLine(View, FVector(0.0f, 0.0f, 0.0f), FVector(0.0f, AxisLength, 0.0f), FColor(1, 0, 0, 1));

    // DrawLine(View, FVector(0.0f, 0.0f, 0.0f), FVector(0.0f, 0.0f, AxisLength), WorldZAxisColor);
    DrawLine(View, FVector(0.0f, 0.0f, 0.0f), FVector(0.0f, 0.0f, AxisLength), FColor(1, 0, 0, 1));
}

void FEditorOverlayRenderer::DrawTransformGizmo(const FSceneView  &View,
                                                const FGizmoState &GizmoState)
{
    if (!GizmoState.bVisible)
    {
        return;
    }

    switch (GizmoState.Mode)
    {
    case EGizmoMode::Translate:
        DrawTranslationGizmo(View, GizmoState);
        break;

    case EGizmoMode::Rotate:
        DrawRotationGizmo(View, GizmoState);
        break;

    case EGizmoMode::Scale:
        DrawScaleGizmo(View, GizmoState);
        break;

    default:
        break;
    }
}

void FEditorOverlayRenderer::DrawTranslationGizmo(const FSceneView  &View,
                                                  const FGizmoState &GizmoState)
{
    const FVector Origin = GizmoState.Origin;

    constexpr float ShaftLength = 90.0f;
    constexpr float ShaftRadius = 1.8f;
    constexpr float ConeHeight = 24.0f;
    constexpr float ConeRadius = 5.0f;

    const FVector XAxis(1.0f, 0.0f, 0.0f);
    const FVector YAxis(0.0f, 1.0f, 0.0f);
    const FVector ZAxis(0.0f, 0.0f, 1.0f);

    DrawCylinderAxis(View, Origin, XAxis, ShaftLength, ShaftRadius, GizmoXAxisColor);
    DrawConeAxis(View, Origin + XAxis * (ShaftLength + ConeHeight), XAxis, ConeHeight, ConeRadius,
                 GizmoXAxisColor);

    DrawCylinderAxis(View, Origin, YAxis, ShaftLength, ShaftRadius, GizmoYAxisColor);
    DrawConeAxis(View, Origin + YAxis * (ShaftLength + ConeHeight), YAxis, ConeHeight, ConeRadius,
                 GizmoYAxisColor);

    DrawCylinderAxis(View, Origin, ZAxis, ShaftLength, ShaftRadius, GizmoZAxisColor);
    DrawConeAxis(View, Origin + ZAxis * (ShaftLength + ConeHeight), ZAxis, ConeHeight, ConeRadius,
                 GizmoZAxisColor);
}

void FEditorOverlayRenderer::DrawRotationGizmo(const FSceneView  &View,
                                               const FGizmoState &GizmoState)
{
    const FVector Origin = GizmoState.Origin;

    constexpr float Radius = 72.0f;
    constexpr int32 Segments = 64;

    DrawRing(View, Origin, FVector(1.0f, 0.0f, 0.0f), Radius, Segments, GizmoXAxisColor);
    DrawRing(View, Origin, FVector(0.0f, 1.0f, 0.0f), Radius, Segments, GizmoYAxisColor);
    DrawRing(View, Origin, FVector(0.0f, 0.0f, 1.0f), Radius, Segments, GizmoZAxisColor);
}

void FEditorOverlayRenderer::DrawScaleGizmo(const FSceneView &View, const FGizmoState &GizmoState)
{
    const FVector Origin = GizmoState.Origin;

    constexpr float ShaftLength = 90.0f;
    constexpr float ShaftRadius = 1.8f;
    constexpr float HandleLength = 10.0f;
    constexpr float HandleRadius = 4.0f;

    DrawScaleHandle(View, Origin, FVector(1.0f, 0.0f, 0.0f), ShaftLength, ShaftRadius, HandleLength,
                    HandleRadius, GizmoXAxisColor);

    DrawScaleHandle(View, Origin, FVector(0.0f, 1.0f, 0.0f), ShaftLength, ShaftRadius, HandleLength,
                    HandleRadius, GizmoYAxisColor);

    DrawScaleHandle(View, Origin, FVector(0.0f, 0.0f, 1.0f), ShaftLength, ShaftRadius, HandleLength,
                    HandleRadius, GizmoZAxisColor);
}

void FEditorOverlayRenderer::DrawCylinderAxis(const FSceneView &View, const FVector &Origin,
                                              const FVector &Direction, float Length, float Radius,
                                              const FColor &Color)
{
    constexpr int32 Segments = 16;

    FVector Dir = Direction;
    Dir.Normalize();

    FVector Tangent, Bitangent;
    BuildPerpendicularBasis(Dir, Tangent, Bitangent);

    const FVector BaseCenter = Origin;
    const FVector TopCenter = Origin + Dir * Length;

    for (int32 Index = 0; Index < Segments; ++Index)
    {
        const float T0 = (2.0f * Pi * static_cast<float>(Index)) / static_cast<float>(Segments);
        const float T1 = (2.0f * Pi * static_cast<float>(Index + 1)) / static_cast<float>(Segments);

        const FVector Radial0 = Tangent * std::cos(T0) + Bitangent * std::sin(T0);
        const FVector Radial1 = Tangent * std::cos(T1) + Bitangent * std::sin(T1);

        const FVector P0 = BaseCenter + Radial0 * Radius;
        const FVector P1 = BaseCenter + Radial1 * Radius;
        const FVector P2 = TopCenter + Radial0 * Radius;
        const FVector P3 = TopCenter + Radial1 * Radius;

        DrawTriangle(View, P0, P2, P1, Color);
        DrawTriangle(View, P1, P2, P3, Color);
    }
}

void FEditorOverlayRenderer::DrawConeAxis(const FSceneView &View, const FVector &Apex,
                                          const FVector &Direction, float Height, float Radius,
                                          const FColor &Color)
{
    constexpr int32 Segments = 16;

    FVector Dir = Direction;
    Dir.Normalize();

    FVector Tangent, Bitangent;
    BuildPerpendicularBasis(Dir, Tangent, Bitangent);

    const FVector BaseCenter = Apex - Dir * Height;

    for (int32 Index = 0; Index < Segments; ++Index)
    {
        const float T0 = (2.0f * Pi * static_cast<float>(Index)) / static_cast<float>(Segments);
        const float T1 = (2.0f * Pi * static_cast<float>(Index + 1)) / static_cast<float>(Segments);

        const FVector Radial0 = Tangent * std::cos(T0) + Bitangent * std::sin(T0);
        const FVector Radial1 = Tangent * std::cos(T1) + Bitangent * std::sin(T1);

        const FVector P0 = BaseCenter + Radial0 * Radius;
        const FVector P1 = BaseCenter + Radial1 * Radius;

        DrawTriangle(View, Apex, P0, P1, Color);
    }
}

void FEditorOverlayRenderer::DrawRing(const FSceneView &View, const FVector &Center,
                                      const FVector &Normal, float Radius, int32 Segments,
                                      const FColor &Color)
{
    FVector Tangent, Bitangent;
    BuildPerpendicularBasis(Normal, Tangent, Bitangent);

    for (int32 Index = 0; Index < Segments; ++Index)
    {
        const float T0 = (2.0f * Pi * static_cast<float>(Index)) / static_cast<float>(Segments);
        const float T1 = (2.0f * Pi * static_cast<float>(Index + 1)) / static_cast<float>(Segments);

        const FVector P0 = Center + (Tangent * std::cos(T0) + Bitangent * std::sin(T0)) * Radius;
        const FVector P1 = Center + (Tangent * std::cos(T1) + Bitangent * std::sin(T1)) * Radius;

        DrawLine(View, P0, P1, Color);
    }
}

void FEditorOverlayRenderer::DrawScaleHandle(const FSceneView &View, const FVector &Origin,
                                             const FVector &Direction, float ShaftLength,
                                             float ShaftRadius, float HandleLength,
                                             float HandleRadius, const FColor &Color)
{
    FVector Dir = Direction;
    Dir.Normalize();

    DrawCylinderAxis(View, Origin, Dir, ShaftLength, ShaftRadius, Color);

    const FVector HandleOrigin = Origin + Dir * ShaftLength;
    DrawCylinderAxis(View, HandleOrigin, Dir, HandleLength, HandleRadius, Color);
}

void FEditorOverlayRenderer::DrawLine(const FSceneView &View, const FVector &Start,
                                      const FVector &End, const FColor &Color)
{
    FDebugLineVertex Vertices[2];
    Vertices[0].Position = Start;
    Vertices[1].Position = End;

    D3D11_BUFFER_DESC Desc = {};
    Desc.Usage = D3D11_USAGE_DEFAULT;
    Desc.ByteWidth = sizeof(Vertices);
    Desc.BindFlags = D3D11_BIND_VERTEX_BUFFER;

    D3D11_SUBRESOURCE_DATA Data = {};
    Data.pSysMem = Vertices;

    ID3D11Buffer *LineBuffer = nullptr;
    if (FAILED(RHI->GetDevice()->CreateBuffer(&Desc, &Data, &LineBuffer)))
    {
        return;
    }

    ID3D11DeviceContext *DeviceContext = RHI->GetDeviceContext();

    UINT Stride = sizeof(FDebugLineVertex);
    UINT Offset = 0;
    DeviceContext->IASetVertexBuffers(0, 1, &LineBuffer, &Stride, &Offset);
    DeviceContext->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_LINELIST);

    MeshRenderer->PrepareShader();

    FMatrix World;
    World.SetIdentity();
    
    MeshRenderer->UpdateConstant(World.GetTranspose(), View.GetCameraMatrix().GetTranspose(),
                                 View.GetProjectionMatrix().GetTranspose(),
                                 FVector4(Color.R, Color.G, Color.B, Color.A), true);

    DeviceContext->Draw(2, 0);

    LineBuffer->Release();
}

void FEditorOverlayRenderer::DrawTriangle(const FSceneView &View, const FVector &A,
                                          const FVector &B, const FVector &C, const FColor &Color)
{
    FDebugTriangleVertex Vertices[3];
    Vertices[0].Position = A;
    Vertices[1].Position = B;
    Vertices[2].Position = C;

    D3D11_BUFFER_DESC Desc = {};
    Desc.Usage = D3D11_USAGE_DEFAULT;
    Desc.ByteWidth = sizeof(Vertices);
    Desc.BindFlags = D3D11_BIND_VERTEX_BUFFER;

    D3D11_SUBRESOURCE_DATA Data = {};
    Data.pSysMem = Vertices;

    ID3D11Buffer *TriangleBuffer = nullptr;
    if (FAILED(RHI->GetDevice()->CreateBuffer(&Desc, &Data, &TriangleBuffer)))
    {
        return;
    }

    ID3D11DeviceContext *DeviceContext = RHI->GetDeviceContext();

    UINT Stride = sizeof(FDebugTriangleVertex);
    UINT Offset = 0;
    DeviceContext->IASetVertexBuffers(0, 1, &TriangleBuffer, &Stride, &Offset);
    DeviceContext->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);

    MeshRenderer->PrepareShader();

    FMatrix World;
    World.SetIdentity();

    MeshRenderer->UpdateConstant(World.GetTranspose(), View.GetCameraMatrix().GetTranspose(),
                                 View.GetProjectionMatrix().GetTranspose(),
                                 FVector4(Color.R, Color.G, Color.B, Color.A), true);

    DeviceContext->Draw(3, 0);

    TriangleBuffer->Release();
}

void FEditorOverlayRenderer::BuildPerpendicularBasis(const FVector &Direction, FVector &OutTangent,
                                                     FVector &OutBitangent) const
{
    FVector Dir = Direction;
    Dir.Normalize();

    FVector Up = (std::fabs(Dir.Z) < 0.99f) ? FVector(0.0f, 0.0f, 1.0f) : FVector(0.0f, 1.0f, 0.0f);

    OutTangent = Dir.Cross(Up);
    OutTangent.Normalize();

    OutBitangent = Dir.Cross(OutTangent);
    OutBitangent.Normalize();
}