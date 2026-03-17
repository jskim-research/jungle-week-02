#pragma once
#include "Vector.h"

struct FRay
{
    FVector Origin;
    FVector Direction;

    inline bool IntersectRayAABB(const FRay &Ray, const FVector &BoxMin, const FVector &BoxMax, float &OutT);
    inline bool IntersectRayTriangle(const FRay &Ray, const FVector &V0, const FVector &V1, const FVector &V2, float &OutT);
};


inline bool FRay::IntersectRayAABB(const FRay &Ray, const FVector &BoxMin, const FVector &BoxMax,
                                   float &OutT)
{

}
inline bool FRay::IntersectRayTriangle(const FRay &Ray, const FVector &V0, const FVector &V1,
                                       const FVector &V2, float &OutT)
{

}