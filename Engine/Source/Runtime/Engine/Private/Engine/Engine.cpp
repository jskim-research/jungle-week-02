#include "Engine/Engine.h"
#include "Editor/public/EditorViewport.h"
#include "Runtime/Engine/Public/EngineGlobals.h"

FEngine::FEngine() : World() { }

FEngine::~FEngine()
{
    delete EditorViewport;
    EditorViewport = nullptr;
}

bool FEngine::Init()
{
    EditorViewport = new FEditorViewport();
    EditorViewport->SetWorld(&World);
    EditorViewport->GetViewportClient()->SetScreenView(GSceneView);
    return true;
}

void FEngine::Shutdown() { ClearWorld(); }

void FEngine::Tick(float DeltaTime)
{
    if (EditorViewport)
    {
        EditorViewport->Tick(DeltaTime);
    }
}

void FEngine::Render()
{
    if (EditorViewport)
    {
        // TODO: Pass actual window dimensions
        EditorViewport->Draw(0, 0);
    }
}

void FEngine::ClearWorld()
{
    // todo: Actor의 소유권 정책 확정 후 정리
    World.Clear();
}

UWorld &FEngine::GetWorld() { return World; }

const UWorld &FEngine::GetWorld() const { return World; }

FEditorViewport *FEngine::GetEditorViewport() { return EditorViewport; }

const FEditorViewport *FEngine::GetEditorViewport() const
{
    return EditorViewport;
}
