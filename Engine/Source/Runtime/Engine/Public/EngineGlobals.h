#pragma once
#include "Engine/Engine.h"
#include "Runtime/Renderer/Public/SceneView.h"
#include "Runtime/Renderer/Public/RendererModule.h"
#include "Runtime/Engine/Public/Engine/StaticMesh.h"

extern FEngine *GEngine;
extern FSceneView *GSceneView;
extern UStaticMesh *GTestCube;
extern UStaticMesh *GTestSphere;
extern UStaticMesh *GTestPlane;

FRendererModule* GetRenderer();
