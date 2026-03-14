#pragma once
#include "Engine/Source/Runtime/Core/Public/Math/FVector.h" //TODO: path 등록 후 수정 필요
#include <cmath>

struct FEditorCameraTransformState
{
    FVector Position = FVector(0.0f, 0.0f, 0.0f);
    FVector Pivot = FVector(0.f, 0.f, 0.f);

    float YawDegrees = 0.0f;
    float PitchDegrees = 0.0f;
    float RollDegrees = 0.0f;

    bool bUseOrbitPivot = false;

    /**
     * View Matrix 계산에 필요한 Forward, Right, Up 벡터와 Eye 위치를 반환합니다.
     * 
     * \param OutEye 카메라의 위치입니다.
     * \param OutForward
     * \param OutRight
     * \param OutUp
     */
    void GetViewBasis(FVector &OutEye, FVector &OutForward, FVector &OutRight, FVector &OutUp) const
    {
        OutEye = GetEye();
        OutForward = GetForward();
        OutRight = GetRight();
        OutUp = GetUp();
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
        const float YawRad = DegToRad(YawDegrees);
        const float PitchRad = DegToRad(PitchDegrees);

        const float CosPitch = std::cos(PitchRad);
        const float SinPitch = std::sin(PitchRad);
        const float CosYaw = std::cos(YawRad);
        const float SinYaw = std::sin(YawRad);

        FVector Forward;
        Forward.X = CosPitch * CosYaw;
        Forward.Y = CosPitch * SinYaw;
        Forward.Z = SinPitch;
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
