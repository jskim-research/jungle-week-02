#pragma once
#include "Runtime/CoreUObject/Public/Class.h"
#include "Runtime/Core/Public/HAL/UnrealMemory.h"
#include <cassert>
#include <new>

template <typename T> T* NewObject(const UClass* Class)
{
	// 최종 결과물 크기가 생성할 메모리보다 작거나 같아야함
    assert(sizeof(T) <= Class->GetClassSize());
    void *Memory = FMemory::Malloc(Class->GetClassSize());
	// 생성자를 호출해 할당받은 메모리 초기화
	return new (Memory) T();
}
