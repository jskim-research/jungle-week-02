#include "Engine/Engine.h"

FEngine::FEngine() : World(), EditorViewportClient() {}

FEngine::~FEngine() = default;

bool FEngine::Init()
{
    EditorViewportClient.SetWorld(&World);
    return true;
}

void FEngine::Shutdown() { ClearWorld(); }

void FEngine::Tick(float DeltaTime) { EditorViewportClient.Tick(DeltaTime); }

void FEngine::Render() { EditorViewportClient.Draw(); }

void FEngine::ClearWorld()
{
    // todo: Actor의 소유권 정책 확정 후 정리
    World.Clear();
}

UWorld &FEngine::GetWorld() { return World; }

const UWorld &FEngine::GetWorld() const { return World; }

FEditorViewportClient &FEngine::GetEditorViewportClient() { return EditorViewportClient; }

const FEditorViewportClient &FEngine::GetEditorViewportClient() const
{
    return EditorViewportClient;
}