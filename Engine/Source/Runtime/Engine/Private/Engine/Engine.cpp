#include "Engine/Engine.h"
#include "Editor/public/EditorViewport.h"
#include "Runtime/Engine/Public/EngineGlobals.h"

FEngine::FEngine() : World() { }

FEngine::~FEngine()
{
}

bool FEngine::Init()
{
    return true;
}

void FEngine::Shutdown() { ClearWorld(); }

void FEngine::Tick(float DeltaTime)
{
}

void FEngine::ClearWorld()
{
    // todo: Actor의 소유권 정책 확정 후 정리
    World.ClearAll();
}

UWorld &FEngine::GetWorld() { return World; }

const UWorld &FEngine::GetWorld() const { return World; }