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

    static constexpr float DegToRad(float InDegrees)
    {
        const float Pi = 3.14159265358979323846f;
        return InDegrees * Pi / 180.0f;
    }

    FVector GetEye() const { return Position; }

    FVector GetForward() const
    {
        const float YawRad = DegToRad(YawDegrees);
        const float PitchRad = DegToRad(PitchDegrees);

        const float CY = std::cos(YawRad);
        const float SY = std::sin(YawRad);
        const float CP = std::cos(PitchRad);
        const float SP = std::sin(PitchRad);

        FVector Forward;
        Forward.X = CP * CY;
        Forward.Y = CP * SY;
        Forward.Z = SP;
        Forward.Normalize();
        return Forward;
    }

    FVector GetRight() const
    {
        const float YawRad = DegToRad(YawDegrees);
        const float PitchRad = DegToRad(PitchDegrees);
        const float RollRad = DegToRad(RollDegrees);

        const float CY = std::cos(YawRad);
        const float SY = std::sin(YawRad);
        const float CP = std::cos(PitchRad);
        const float SP = std::sin(PitchRad);
        const float CR = std::cos(RollRad);
        const float SR = std::sin(RollRad);

        FVector Right;
        Right.X = CY * SP * SR - SY * CR;
        Right.Y = SY * SP * SR + CY * CR;
        Right.Z = -CP * SR;
        Right.Normalize();
        return Right;
    }

    FVector GetUp() const
    {
        const float YawRad = DegToRad(YawDegrees);
        const float PitchRad = DegToRad(PitchDegrees);
        const float RollRad = DegToRad(RollDegrees);

        const float CY = std::cos(YawRad);
        const float SY = std::sin(YawRad);
        const float CP = std::cos(PitchRad);
        const float SP = std::sin(PitchRad);
        const float CR = std::cos(RollRad);
        const float SR = std::sin(RollRad);

        FVector Up;
        Up.X = CY * SP * CR + SY * SR;
        Up.Y = SY * SP * CR - CY * SR;
        Up.Z = CP * CR;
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