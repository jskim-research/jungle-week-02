#include "Camera/ViewportViewBuilder.h"
#include "Runtime/Core/Public/Math/CameraMath.h"
#include <cmath>

FEditorComputedView FViewportViewBuilder::Build(const FViewportCameraTransform &InCameraState,
                                                const FEditorViewportViewState &InViewState,
                                                float InViewportWidth, float InViewportHeight)
{
    FEditorComputedView Result;

    Result.ViewWidth = InViewportWidth;
    Result.ViewHeight = InViewportHeight;

    const float SafeWidth = (InViewportWidth > 0.0f) ? InViewportWidth : 1.0f;
    const float SafeHeight = (InViewportHeight > 0.0f) ? InViewportHeight : 1.0f;
    const float AspectRatio = SafeWidth / SafeHeight;

    FVector Eye;
    FVector Forward;
    FVector Right;
    FVector Up;
    FCameraMath::GetViewBasis(InCameraState, Eye, Forward, Right, Up);

    Result.EyePosition = Eye;

    Result.ViewMatrix =
        FMatrix(Right.X, Right.Y, Right.Z, -Right.Dot(Eye), Up.X, Up.Y, Up.Z, -Up.Dot(Eye),
                Forward.X, Forward.Y, Forward.Z, -Forward.Dot(Eye), 0.0f, 0.0f, 0.0f, 1.0f);

    if (InViewState.ProjectionMode == EEditorProjectionMode::Perspective)
    {
        const float HalfFovRad = FCameraMath::DegToRad(InViewState.VerticalFovDegrees) * 0.5f;
        const float TanHalfFov = std::tan(HalfFovRad);

        const float m00 = 1.0f / (AspectRatio * TanHalfFov);
        const float m11 = 1.0f / TanHalfFov;
        const float m22 = InViewState.FarPlane / (InViewState.FarPlane - InViewState.NearPlane);
        const float m23 = -(InViewState.FarPlane * InViewState.NearPlane) /
                          (InViewState.FarPlane - InViewState.NearPlane);
        const float m32 = 1.0f;

        Result.ProjectionMatrix = FMatrix(m00, 0.0f, 0.0f, 0.0f, 0.0f, m11, 0.0f, 0.0f, 0.0f, 0.0f,
                                          m22, m23, 0.0f, 0.0f, m32, 0.0f);
    }
    else
    {
        const float OrthoHeight = InViewState.OrthoWidth / AspectRatio;
        const float m00 = 2.0f / InViewState.OrthoWidth;
        const float m11 = 2.0f / OrthoHeight;
        const float m22 = 1.0f / (InViewState.FarPlane - InViewState.NearPlane);
        const float m23 = -InViewState.NearPlane / (InViewState.FarPlane - InViewState.NearPlane);

        Result.ProjectionMatrix = FMatrix(m00, 0.0f, 0.0f, 0.0f, 0.0f, m11, 0.0f, 0.0f, 0.0f, 0.0f,
                                          m22, m23, 0.0f, 0.0f, 0.0f, 1.0f);
    }

    Result.ViewMatrix = Result.ViewMatrix.GetTranspose();
    Result.ProjectionMatrix = Result.ProjectionMatrix.GetTranspose();
    Result.EyePosition = Eye;
    Result.ViewHeight = InViewportHeight;
    Result.ViewWidth = InViewportWidth;

    return Result;
}