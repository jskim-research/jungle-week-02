#pragma once

#include "Math/Matrix.h"
#include "Math/Rotator.h"
#include "Math/Vector.h"
#include "Math/MathUtility.h"
#include <cmath>

class UPrimitiveComponent;

class FPrimitiveSceneProxy
{
  public:
    FPrimitiveSceneProxy(const UPrimitiveComponent *InComponent);
    virtual ~FPrimitiveSceneProxy() = default;

    const FMatrix &GetModelMatrix()
    {
        // Scale
        FMatrix S = FMatrix::Identity;
        S.M[0][0] = Scale->X;
        S.M[1][1] = Scale->Y;
        S.M[2][2] = Scale->Z;

        // Rotation (Yaw, Pitch, Roll → 행렬)

        const float Pitch = DegreesToRadians(Rotation->Pitch); // X
        const float Yaw = DegreesToRadians(Rotation->Yaw);       // Z
        const float Roll = DegreesToRadians(Rotation->Roll);     // Y

        const float SP = sinf(Pitch);
        const float CP = cosf(Pitch);
        const float SY = sinf(Yaw);
        const float CY = cosf(Yaw);
        const float SR = sinf(Roll);
        const float CR = cosf(Roll);

        FMatrix R = FMatrix::Identity;

        // UE 스타일 (Yaw(Z) → Pitch(Y) → Roll(X) 순서)
        R.M[0][0] = CY * CR + SY * SP * SR;
        R.M[0][1] = SR * CP;
        R.M[0][2] = -SY * CR + CY * SP * SR;

        R.M[1][0] = -CY * SR + SY * SP * CR;
        R.M[1][1] = CR * CP;
        R.M[1][2] = SR * SY + CY * SP * CR;

        R.M[2][0] = SY * CP;
        R.M[2][1] = -SP;
        R.M[2][2] = CY * CP;

        // Translation
        FMatrix T = FMatrix::Identity;
        T.M[0][3] = Location->X;
        T.M[1][3] = Location->Y;
        T.M[2][3] = Location->Z;

        // 최종
        ModelMatrix = T * R * S;

        return ModelMatrix; 
    }
    

  protected:
    FMatrix        ModelMatrix = FMatrix::Identity;
    const FVector *Location = nullptr;
    const FRotator *Rotation = nullptr;
    const FVector  *Scale = nullptr;
};