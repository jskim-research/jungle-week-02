#pragma once
#include "../../../Runtime/Core/Public/Math/FVector.h"
#include <cmath>

// BrechtToDo: 카메라의 위치, 회전, 피벗, 줌 정도 등을 담는 구조체. 이것들은 바깥에 노출x
// 언리얼에 따라 내부적으로 처리되더라도 외부에는 eye, at, up 벡터로 변환해 제공.
// 이러한 구분이 아주 중요한 이유 : 카메라 조작을 부드럽게 하기 위함.
// 이 주석은 위 사항을 여러번 복기하고 푸시하기 전 삭제할 것.
struct FEditorCameraTransformState
{
    FVector Position = FVector(0.f, 0.f, 0.f);
    FVector Pivot = FVector(0.f, 0.f, 0.f);

    float YawDegrees = 0.0f;
    float PitchDegrees = 0.0f;
    float RollDegrees = 0.0f;

    static constexpr float DegToRad(float Degrees)
    {
        return Degrees * 3.14159265358979323846f / 180.0f;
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

    void GetLookAtVectors(FVector &OutEye, FVector &OutAt, FVector &OutUp, float Distance = 1000.0f) const
    {
        OutEye = GetEye();
        OutAt = GetLookTarget(Distance);
        OutUp = GetUp();
    }
};
