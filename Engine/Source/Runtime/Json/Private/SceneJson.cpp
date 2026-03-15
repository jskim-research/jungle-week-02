#include "SceneJson.h"
#include "Engine/PrimitiveType.h"
#include "json.hpp"
#include <fstream>
#include <iomanip>
#include <limits>
#include <string>
#include <unordered_set>

using json = nlohmann::json;

namespace
{
    json FVectorToJson(const FVector &V) { return json::array({V.X, V.Y, V.Z}); }

    bool JsonToFVector(const json &J, FVector &OutV)
    {
        if (!J.is_array() || J.size() != 3)
        {
            return false;
        }

        try
        {
            OutV.X = J[0].get<float>();
            OutV.Y = J[1].get<float>();
            OutV.Z = J[2].get<float>();
        }
        catch (...)
        {
            return false;
        }

        return true;
    }
} // namespace

namespace SceneJson
{
    bool SaveScene(const FString &FilePath, const SceneRawData &Scene)
    {
        json Root;
        Root["Version"] = Scene.Version;
        Root["NextUUID"] = Scene.NextUUID;

        json ActorsJson = json::object();

        for (const ActorRawData &Actor : Scene.Actors)
        {
            if (!PrimitiveType::IsValid(Actor.Type))
            {
                return false;
            }

            const char *TypeString = PrimitiveType::ToJsonString(Actor.Type);
            if (TypeString == nullptr)
            {
                return false;
            }

            json ActorJson;
            ActorJson["Location"] = FVectorToJson(Actor.Location);
            ActorJson["Rotation"] = FVectorToJson(Actor.Rotation);
            ActorJson["Scale"] = FVectorToJson(Actor.Scale);
            ActorJson["Type"] = TypeString;

            ActorsJson[std::to_string(Actor.UUID)] = ActorJson;
        }

        Root["Actors"] = ActorsJson;

        std::ofstream File(FilePath);
        if (!File.is_open())
        {
            return false;
        }

        File << std::setw(2) << Root;
        return File.good();
    }

    bool LoadScene(const FString &FilePath, SceneRawData &OutScene)
    {
        std::ifstream File(FilePath);
        if (!File.is_open())
        {
            return false;
        }

        json Root;
        try
        {
            File >> Root;
        }
        catch (...)
        {
            return false;
        }

        SceneRawData TempScene;

        try
        {
            if (!Root.is_object())
            {
                return false;
            }

            if (!Root.contains("Version") || !Root.contains("NextUUID") || !Root.contains("Actors"))
            {
                return false;
            }

            TempScene.Version = Root.at("Version").get<uint32>();
            TempScene.NextUUID = Root.at("NextUUID").get<uint32>();

            if (TempScene.Version != 1)
            {
                return false;
            }

            const json &ActorsJson = Root.at("Actors");
            if (!ActorsJson.is_object())
            {
                return false;
            }

            std::unordered_set<uint32> UUIDSet;

            for (auto It = ActorsJson.begin(); It != ActorsJson.end(); ++It)
            {
                const std::string UUIDString = It.key();
                const json       &ActorJson = It.value();

                if (!ActorJson.is_object())
                {
                    return false;
                }

                if (!ActorJson.contains("Location") || !ActorJson.contains("Rotation") ||
                    !ActorJson.contains("Scale") || !ActorJson.contains("Type"))
                {
                    return false;
                }

                ActorRawData Actor;

                try
                {
                    size_t        ParsedLength = 0;
                    unsigned long ParsedValue = std::stoul(UUIDString, &ParsedLength);

                    if (ParsedLength != UUIDString.size())
                    {
                        return false;
                    }

                    if (ParsedValue >
                        static_cast<unsigned long>(std::numeric_limits<uint32>::max()))
                    {
                        return false;
                    }

                    Actor.UUID = static_cast<uint32>(ParsedValue);
                }
                catch (...)
                {
                    return false;
                }

                if (UUIDSet.find(Actor.UUID) != UUIDSet.end())
                {
                    return false;
                }
                UUIDSet.insert(Actor.UUID);

                if (!JsonToFVector(ActorJson.at("Location"), Actor.Location))
                {
                    return false;
                }

                if (!JsonToFVector(ActorJson.at("Rotation"), Actor.Rotation))
                {
                    return false;
                }

                if (!JsonToFVector(ActorJson.at("Scale"), Actor.Scale))
                {
                    return false;
                }

                FString TypeString;
                try
                {
                    TypeString = ActorJson.at("Type").get<std::string>().c_str();
                }
                catch (...)
                {
                    return false;
                }

                if (!PrimitiveType::FromJsonString(TypeString, Actor.Type))
                {
                    return false;
                }

                if (!PrimitiveType::IsValid(Actor.Type))
                {
                    return false;
                }

                if (Actor.UUID >= TempScene.NextUUID)
                {
                    return false;
                }

                TempScene.Actors.push_back(Actor);
            }
        }
        catch (...)
        {
            return false;
        }

        OutScene = TempScene;
        return true;
    }
} // namespace SceneJson