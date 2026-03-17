#include "Engine/Source/Runtime/Core/Public/Math/Matrix.h"
#include "Engine/Source/Runtime/Core/Public/Math/Vector4.h"
#include <cmath>

const FMatrix FMatrix::Identity(1.f, 0.f, 0.f, 0.f, 0.f, 1.f, 0.f, 0.f, 0.f, 0.f, 1.f, 0.f, 0.f,
                                0.f, 0.f, 1.f);

const FMatrix FMatrix::Zero(0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,
                            0.f, 0.f);

FMatrix::FMatrix(float InMatrix[4][4])
{
    for (int i = 0; i < 4; ++i)
    {
        for (int j = 0; j < 4; ++j)
        {
            M[i][j] = InMatrix[i][j];
        }
    }
}

// clang-format off
FMatrix::FMatrix(float M00, float M01, float M02, float M03, float M10, float M11, float M12, float M13, float M20, float M21, float M22, float M23, float M30, float M31, float M32, float M33)
{
	M[0][0] = M00;M[0][1] = M01;M[0][2] = M02;M[0][3] = M03;
	M[1][0] = M10;M[1][1] = M11;M[1][2] = M12;M[1][3] = M13;
	M[2][0] = M20;M[2][1] = M21;M[2][2] = M22;M[2][3] = M23;
	M[3][0] = M30;M[3][1] = M31;M[3][2] = M32;M[3][3] = M33;
}

FMatrix::FMatrix(const FVector4& col1, const FVector4& col2, const FVector4& col3, const FVector4& col4)
{
	M[0][0] = col1.X;M[0][1] = col1.Y;M[0][2] = col1.Z;M[0][3] = 0.0f;
	M[1][0] = col2.X;M[1][1] = col2.Y;M[1][2] = col2.Z;M[1][3] = 0.0f;
	M[2][0] = col3.X;M[2][1] = col3.Y;M[2][2] = col3.Z;M[2][3] = 0.0f;
	M[3][0] = col4.X;M[3][1] = col4.Y;M[3][2] = col4.Z;M[3][3] = 1.0f;
}
// clang-format on

void FMatrix::SetIdentity()
{
    for (int i = 0; i < 4; ++i)
    {
        for (int j = 0; j < 4; ++j)
        {
            M[i][j] = (i == j ? 1.0f : 0.0f);
        }
    }
}

FMatrix FMatrix::operator*(const FMatrix &m)
{
    FMatrix tmp;
    for (int i = 0; i < 4; ++i)
    {
        for (int j = 0; j < 4; ++j)
        {
            tmp.M[i][j] = 0.0f;
            for (int k = 0; k < 4; ++k)
            {
                tmp.M[i][j] += M[i][k] * m.M[k][j];
            }
        }
    }
    return tmp;
}

FMatrix FMatrix::operator*(const FMatrix &m) const
{

    FMatrix tmp;
    for (int i = 0; i < 4; ++i)
    {
        for (int j = 0; j < 4; ++j)
        {
            tmp.M[i][j] = 0.0f;
            for (int k = 0; k < 4; ++k)
            {
                tmp.M[i][j] += M[i][k] * m.M[k][j];
            }
        }
    }
    return tmp;
}

FMatrix FMatrix::operator*=(const FMatrix &m)
{
    *this = *this * m;
    return *this;
}

FVector4 FMatrix::operator*(const FVector4 &V) const
{
    FVector4 Out;
    Out.X = M[0][0] * V.X + M[0][1] * V.Y + M[0][2] * V.Z + M[0][3] * V.W;
    Out.Y = M[1][0] * V.X + M[1][1] * V.Y + M[1][2] * V.Z + M[1][3] * V.W;
    Out.Z = M[2][0] * V.X + M[2][1] * V.Y + M[2][2] * V.Z + M[2][3] * V.W;
    Out.W = M[3][0] * V.X + M[3][1] * V.Y + M[3][2] * V.Z + M[3][3] * V.W;
    return Out;
}

float FMatrix::Determinant() const
{
    return M[0][0] * Minor3x3(1, 2, 3, 1, 2, 3) - M[0][1] * Minor3x3(1, 2, 3, 0, 2, 3) +
           M[0][2] * Minor3x3(1, 2, 3, 0, 1, 3) - M[0][3] * Minor3x3(1, 2, 3, 0, 1, 2);
}

FMatrix FMatrix::Inverse()
{
    float   Det[4];
    float   Tmp[4][4];
    FMatrix Result;

    Tmp[0][0] = M[2][2] * M[3][3] - M[2][3] * M[3][2];
    Tmp[0][1] = M[1][2] * M[3][3] - M[1][3] * M[3][2];
    Tmp[0][2] = M[1][2] * M[2][3] - M[1][3] * M[2][2];

    Tmp[1][0] = M[2][2] * M[3][3] - M[2][3] * M[3][2];
    Tmp[1][1] = M[0][2] * M[3][3] - M[0][3] * M[3][2];
    Tmp[1][2] = M[0][2] * M[2][3] - M[0][3] * M[2][2];

    Tmp[2][0] = M[1][2] * M[3][3] - M[1][3] * M[3][2];
    Tmp[2][1] = M[0][2] * M[3][3] - M[0][3] * M[3][2];
    Tmp[2][2] = M[0][2] * M[1][3] - M[0][3] * M[1][2];

    Tmp[3][0] = M[1][2] * M[2][3] - M[1][3] * M[2][2];
    Tmp[3][1] = M[0][2] * M[2][3] - M[0][3] * M[2][2];
    Tmp[3][2] = M[0][2] * M[1][3] - M[0][3] * M[1][2];

    Det[0] = M[1][1] * Tmp[0][0] - M[2][1] * Tmp[0][1] + M[3][1] * Tmp[0][2];
    Det[1] = M[0][1] * Tmp[1][0] - M[2][1] * Tmp[1][1] + M[3][1] * Tmp[1][2];
    Det[2] = M[0][1] * Tmp[2][0] - M[1][1] * Tmp[2][1] + M[3][1] * Tmp[2][2];
    Det[3] = M[0][1] * Tmp[3][0] - M[1][1] * Tmp[3][1] + M[2][1] * Tmp[3][2];

    const float Determinant =
        M[0][0] * Det[0] - M[1][0] * Det[1] + M[2][0] * Det[2] - M[3][0] * Det[3];

    if (Determinant == 0.0f || !std::isfinite(Determinant))
    {
        return FMatrix::Identity;
    }
    const float RDet = 1.0f / Determinant;
    Result.M[0][0] = RDet * Det[0];
    Result.M[0][1] = -RDet * Det[1];
    Result.M[0][2] = RDet * Det[2];
    Result.M[0][3] = -RDet * Det[3];
    Result.M[1][0] = -RDet * (M[1][0] * Tmp[0][0] - M[2][0] * Tmp[0][1] + M[3][0] * Tmp[0][2]);
    Result.M[1][1] = RDet * (M[0][0] * Tmp[1][0] - M[2][0] * Tmp[1][1] + M[3][0] * Tmp[1][2]);
    Result.M[1][2] = -RDet * (M[0][0] * Tmp[2][0] - M[1][0] * Tmp[2][1] + M[3][0] * Tmp[2][2]);
    Result.M[1][3] = RDet * (M[0][0] * Tmp[3][0] - M[1][0] * Tmp[3][1] + M[2][0] * Tmp[3][2]);
    Result.M[2][0] = RDet * (M[1][0] * (M[2][1] * M[3][3] - M[2][3] * M[3][1]) -
                             M[2][0] * (M[1][1] * M[3][3] - M[1][3] * M[3][1]) +
                             M[3][0] * (M[1][1] * M[2][3] - M[1][3] * M[2][1]));
    Result.M[2][1] = -RDet * (M[0][0] * (M[2][1] * M[3][3] - M[2][3] * M[3][1]) -
                              M[2][0] * (M[0][1] * M[3][3] - M[0][3] * M[3][1]) +
                              M[3][0] * (M[0][1] * M[2][3] - M[0][3] * M[2][1]));
    Result.M[2][2] = RDet * (M[0][0] * (M[1][1] * M[3][3] - M[1][3] * M[3][1]) -
                             M[1][0] * (M[0][1] * M[3][3] - M[0][3] * M[3][1]) +
                             M[3][0] * (M[0][1] * M[1][3] - M[0][3] * M[1][1]));
    Result.M[2][3] = -RDet * (M[0][0] * (M[1][1] * M[2][3] - M[1][3] * M[2][1]) -
                              M[1][0] * (M[0][1] * M[2][3] - M[0][3] * M[2][1]) +
                              M[2][0] * (M[0][1] * M[1][3] - M[0][3] * M[1][1]));
    Result.M[3][0] = -RDet * (M[1][0] * (M[2][1] * M[3][2] - M[2][2] * M[3][1]) -
                              M[2][0] * (M[1][1] * M[3][2] - M[1][2] * M[3][1]) +
                              M[3][0] * (M[1][1] * M[2][2] - M[1][2] * M[2][1]));
    Result.M[3][1] = RDet * (M[0][0] * (M[2][1] * M[3][2] - M[2][2] * M[3][1]) -
                             M[2][0] * (M[0][1] * M[3][2] - M[0][2] * M[3][1]) +
                             M[3][0] * (M[0][1] * M[2][2] - M[0][2] * M[2][1]));
    Result.M[3][2] = -RDet * (M[0][0] * (M[1][1] * M[3][2] - M[1][2] * M[3][1]) -
                              M[1][0] * (M[0][1] * M[3][2] - M[0][2] * M[3][1]) +
                              M[3][0] * (M[0][1] * M[1][2] - M[0][2] * M[1][1]));
    Result.M[3][3] = RDet * (M[0][0] * (M[1][1] * M[2][2] - M[1][2] * M[2][1]) -
                             M[1][0] * (M[0][1] * M[2][2] - M[0][2] * M[2][1]) +
                             M[2][0] * (M[0][1] * M[1][2] - M[0][2] * M[1][1]));

    return Result;
}

FMatrix FMatrix::GetTranspose() const
{
    FMatrix Result;
    Result.M[0][0] = M[0][0];
    Result.M[0][1] = M[1][0];
    Result.M[0][2] = M[2][0];
    Result.M[0][3] = M[3][0];

    Result.M[1][0] = M[0][1];
    Result.M[1][1] = M[1][1];
    Result.M[1][2] = M[2][1];
    Result.M[1][3] = M[3][1];

    Result.M[2][0] = M[0][2];
    Result.M[2][1] = M[1][2];
    Result.M[2][2] = M[2][2];
    Result.M[2][3] = M[3][2];

    Result.M[3][0] = M[0][3];
    Result.M[3][1] = M[1][3];
    Result.M[3][2] = M[2][3];
    Result.M[3][3] = M[3][3];

    return Result;
}

float FMatrix::Minor3x3(int32 r0, int32 r1, int32 r2, int32 c0, int32 c1, int32 c2) const
{
    float a = M[r0][c0], b = M[r0][c1], c = M[r0][c2];
    float d = M[r1][c0], e = M[r1][c1], f = M[r1][c2];
    float g = M[r2][c0], h = M[r2][c1], i = M[r2][c2];

    return a * (e * i - f * h) - b * (d * i - f * g) + c * (d * h - e * g);
}
