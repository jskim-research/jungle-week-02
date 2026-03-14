#pragma once
#include "Runtime/Core/Public/Math/Vector.h"
#include <cmath>

struct FEditorViewportCameraState
{
    FVector Position = FVector(0.0f, 0.0f, 0.0f);
    FVector Pivot = FVector(0.f, 0.f, 0.f);

    float YawDegrees = 0.0f;
    float PitchDegrees = 0.0f;
    float RollDegrees = 0.0f;

    bool bUseOrbitPivot = false;

    void GetViewBasis(FVector &OutEye, FVector &OutForward, FVector &OutRight, FVector &OutUp) const
        {
            OutEye = Position;

            const float SY = std::sin(DegToRad(YawDegrees));
            const float CY = std::cos(DegToRad(YawDegrees));
            const float SP = std::sin(DegToRad(PitchDegrees));
            const float CP = std::cos(DegToRad(PitchDegrees));
            const float SR = std::sin(DegToRad(RollDegrees));
            const float CR = std::cos(DegToRad(RollDegrees));

            OutForward = FVector(CP * CY, CP * SY, SP);
            OutRight = FVector(CY * SP * SR - SY * CR, SY * SP * SR + CY * CR, -CP * SR);
            OutUp = FVector(CY * SP * CR + SY * SR, SY * SP * CR - CY * SR, CP * CR);
        }

  public:
    static constexpr float DegToRad(float Degrees)
    {
        const float Pi = 3.14159265358979323846f;
        return Degrees * Pi / 180.0f;
    }

    FVector GetEye() const { return Position; }

    FVector GetForward() const
    {
        const float SY = std::sin(DegToRad(YawDegrees));
        const float CY = std::cos(DegToRad(YawDegrees));
        const float SP = std::sin(DegToRad(PitchDegrees));
        const float CP = std::cos(DegToRad(PitchDegrees));
        const float SR = std::sin(DegToRad(RollDegrees));
        const float CR = std::cos(DegToRad(RollDegrees));
        FVector Right(CY * SP * SR - SY * CR, SY * SP * SR + CY * CR, -CP * SR);
        Right.Normalize(); //return 없이 값만 수정함.
        return Right;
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

    FVector GetLookTarget(float Distance = 1000.0f) const
    {
        return GetEye() + GetForward() * Distance;
    }

    FVector GetPivotTarget() const { return Pivot; }

    void GetLookAtVectors(FVector &OutEye, FVector &OutAt, FVector &OutUp,
                          float Distance = 1000.0f) const
    {
        OutEye = GetEye();
        OutAt = GetLookTarget(Distance);
        OutUp = GetUp();
    }
};
