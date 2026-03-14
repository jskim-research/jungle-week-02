#pragma once

#include "Containers/Array.h"
#include "Containers/UnrealString.h"
#include "HAL/Platform.h"
#include "Math/Vector.h"
#include <cstdint>
#include <string>
#include <vector>

struct ActorRawData
{
    uint32  UUID;
    FVector Location;
    FVector Rotation;
    FVector Scale;
    FString Type;

    ActorRawData()
        : UUID(0), Location(0.0f, 0.0f, 0.0f), Rotation(0.0f, 0.0f, 0.0f), Scale(1.0f, 1.0f, 1.0f),
          Type()
    {
    }
};

struct SceneRawData
{
    uint32               Version;
    uint32               NextUUID;
    TArray<ActorRawData> Actors;

    SceneRawData() : Version(1), NextUUID(0), Actors() {}
};