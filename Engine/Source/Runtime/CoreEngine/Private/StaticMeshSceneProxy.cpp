#include "StaticMeshSceneProxy.h"
#include "Components/CubeComp.h"
#include "Components/PlaneComp.h"
#include "Components/SphereComp.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "EngineGlobals.h"
#include "Math/Matrix.h"
#include "StaticMeshResources.h"
#include "StaticMeshSceneProxy.h"

namespace
{
    FMatrix MakeScaleMatrix(const FVector &Scale)
    {
        return FMatrix(Scale.X, 0.0f, 0.0f, 0.0f, 0.0f, Scale.Y, 0.0f, 0.0f, 0.0f, 0.0f, Scale.Z,
                       0.0f, 0.0f, 0.0f, 0.0f, 1.0f);
    }
} // namespace

FStaticMeshSceneProxy::FStaticMeshSceneProxy(UStaticMeshComponent *InComponent)
    : FPrimitiveSceneProxy(InComponent)
{
    RenderData = nullptr;
    Location = nullptr;
    PickId = 0;

    if (InComponent == nullptr)
    {
        return;
    }

    PickId = InComponent->PickId;
    Location = &InComponent->GetRelativeLocation();

    UStaticMesh *StaticMesh = InComponent->GetStaticMesh();
    if (StaticMesh == nullptr)
    {
        return;
    }

    RenderData = StaticMesh->RenderData;
}

FStaticMeshSceneProxy::FStaticMeshSceneProxy(UCubeComp *InComponent)
    : FPrimitiveSceneProxy(InComponent)
{
    RenderData = (GDefaultCube != nullptr) ? GDefaultCube->RenderData : nullptr;
    Location = nullptr;
    PickId = 0;

    if (InComponent == nullptr)
    {
        return;
    }

    PickId = InComponent->PickId;
    Location = &InComponent->GetRelativeLocation();

    	// BoxExtent가 "반쪽 크기"라면 실제 전체 크기를 맞추기 위해 2배
    const FVector Extent = InComponent->BoxExtent;
    const FVector PrimitiveScale(Extent.X * 2.0f, Extent.Y * 2.0f, Extent.Z * 2.0f);
    ModelMatrix = ModelMatrix * MakeScaleMatrix(PrimitiveScale);
}

FStaticMeshSceneProxy::FStaticMeshSceneProxy(USphereComp *InComponent)
    : FPrimitiveSceneProxy(InComponent)
{
    RenderData = (GDefaultSphere != nullptr) ? GDefaultSphere->RenderData : nullptr;
    Location = nullptr;
    PickId = 0;

    if (InComponent == nullptr)
    {
        return;
    }

    PickId = InComponent->PickId;
    Location = &InComponent->GetRelativeLocation();

    const float Radius = InComponent->Radius;
    const FVector PrimitiveScale(Radius, Radius, Radius);
    ModelMatrix = ModelMatrix * MakeScaleMatrix(PrimitiveScale);
}

FStaticMeshSceneProxy::FStaticMeshSceneProxy(UPlaneComp *InComponent)
    : FPrimitiveSceneProxy(InComponent)
{
    RenderData = (GDefaultPlane != nullptr) ? GDefaultPlane->RenderData : nullptr;
    Location = nullptr;
    PickId = 0;

    if (InComponent == nullptr)
    {
        return;
    }

    PickId = InComponent->PickId;
    Location = &InComponent->GetRelativeLocation();
    // PlaneComp에 별도 크기 프로퍼티가 없으면 일단 추가 스케일 없이 사용
    // 필요하면 아래처럼 Size 같은 멤버를 추가해서 반영 가능
    //
    // const FVector2D Size = InComponent->PlaneSize;
    // ModelMatrix = ModelMatrix * MakeScaleMatrix(FVector(Size.X, Size.Y, 1.0f));
}
