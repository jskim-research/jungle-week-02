#include "Runtime/Engine/Public/EngineGlobals.h"

FEngine *GEngine = nullptr;
FSceneView *GSceneView = nullptr;
FRendererModule *GRenderer = nullptr;
UStaticMesh     *GTestCube = nullptr;
UStaticMesh     *GTestSphere = nullptr;
UStaticMesh     *GTestPlane = nullptr;

FRendererModule *CachedRendererModule = nullptr;

// Renderer Module 이 Engine Module 보다 먼저 초기화되어있다고 보장할 수 없기에 다음과 같이 처리
// 전역 extern => 초기화 순서 문제
FRendererModule* GetRenderer() 
{ 
	if (!CachedRendererModule)
	{
        CachedRendererModule = new FRendererModule;
	}

	return CachedRendererModule;
}
