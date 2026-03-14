#pragma once
#include "Math/FVector.h"
#include "UObject.h"

class AActor;

class UActorComponent : public UObject
{
  public:
    AActor *own;

  public:
    // 컴포넌트 생명 주기 함수는 생략
};