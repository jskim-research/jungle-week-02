#pragma once

#include "Runtime/Core/Public/Math/Vector.h"
#include <cmath>

struct FEditorViewportCameraState
{
    FVector Position = FVector(0.0f, 0.0f, 0.0f);
    FVector Pivot = FVector(0.0f, 0.0f, 0.0f);

    float YawDegrees = 0.0f;
    float PitchDegrees = 0.0f;
    float RollDegrees = 0.0f;

    bool bUseOrbitPivot = false;

    static constexpr float Pi = 3.14159265358979323846f;

    static float DegToRad(float InDegrees) { return InDegrees * Pi / 180.0f; }

    FVector GetEye() const { return Position; }

    FVector GetWorldUp() const { return FVector(0.0f, 0.0f, 1.0f); }

    FVector GetForward() const
    {
        const float YawRad = DegToRad(YawDegrees);
        const float PitchRad = DegToRad(PitchDegrees);

        const float CY = std::cos(YawRad);
        const float SY = std::sin(YawRad);
        const float CP = std::cos(PitchRad);
        const float SP = std::sin(PitchRad);

        FVector Forward(CP * CY, CP * SY, SP);
        Forward.Normalize();
        return Forward;
    }

    FVector GetRight() const
    {
        FVector WorldUp = GetWorldUp();
        FVector Forward = GetForward();

        FVector Right = WorldUp.Cross(Forward);

        if (Right.LengthSquare() <= 0.000001f)
        {
            Right = FVector(0.0f, 1.0f, 0.0f);
        }

        Right.Normalize();
        return Right;
    }

    FVector GetUp() const
    {
        FVector Forward = GetForward();
        FVector Right = GetRight();

        FVector Up = Forward.Cross(Right);

        if (Up.LengthSquare() <= 0.000001f)
        {
            Up = GetWorldUp();
        }

        Up.Normalize();
        return Up;
    }

    FVector GetLookTarget(float InDistance = 1000.0f) const
    {
        if (bUseOrbitPivot)
        {
            return Pivot;
        }

        return GetEye() + GetForward() * InDistance;
    }

    void GetViewBasis(FVector &OutEye, FVector &OutForward, FVector &OutRight, FVector &OutUp) const
    {
        OutEye = GetEye();
        OutForward = GetForward();
        OutRight = GetRight();
        OutUp = GetUp();
    }

    void GetLookAtVectors(FVector &OutEye, FVector &OutAt, FVector &OutUp,
                          float InDistance = 1000.0f) const
    {
        OutEye = GetEye();
        OutAt = GetLookTarget(InDistance);
        OutUp = GetUp();
    }
};