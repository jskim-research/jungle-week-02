#include "StaticMesh.h"

UStaticMesh::~UStaticMesh()
{
    if (RenderData)
    {
        delete RenderData;
        RenderData = nullptr;
    }
}
