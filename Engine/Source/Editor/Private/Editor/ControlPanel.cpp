#include "Editor/ControlPanel.h"
#include "Editor/Public/SceneIO.h"
#include "EditorViewportClient.h"
#include "EngineGlobals.h"
#include "HAL/Platform.h"
#include "Logging/LogMacros.h"
#include "Math/Rotator.h"
#include "Runtime/Core/CoreGlobals.h"
#include "SceneJson.h"
#include <imgui.h>
#include <imgui_stdlib.h>

SControlPanel::SControlPanel(FString name) : SUIPanel(std::move(name)) {}

SControlPanel::~SControlPanel() {}

void SControlPanel::Render()
{
    if (!bIsVisible)
        return;

    ImGuiWindowFlags flags = ImGuiWindowFlags_NoCollapse;

    if (PosX > 0.f || PosY > 0.f)
        ImGui::SetNextWindowPos(ImVec2(PosX, PosY), ImGuiCond_Always);
    if (SizeX > 0.f && SizeY > 0.f)
        ImGui::SetNextWindowSize(ImVec2(SizeX, SizeY), ImGuiCond_Always);

    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(Padding, Padding));

    if (!ImGui::Begin(Name.c_str(), nullptr, flags))
    {
        ImGui::End();
        return;
    }

    ImGui::Text("Hello Jungle World!");

    /**
     * FPS.
     *
     */
    ImGuiIO io = ImGui::GetIO();
    ImGui::Text("FPS %.0f (%.0f ms) ", io.Framerate, 1000.f / io.Framerate);

    ImGui::Separator();
    /**
     * Select Actor & Actor Spawn.
     *
     */
    ImGui::Combo("Primitive", &CurrentItem, items, IM_COUNTOF(items));

    if (ImGui::Button("Spawn"))
    {
        // TODO: Actor Spawn
    }
    ImGui::SameLine();
    ImGui::DragScalar("Number of spawn", ImGuiDataType_S32, &NumberOfSpawnActor, DragSpeed, &Min,
                      &Max);

    /**
     * Set Scene name.
     * 
     */
    if (ImGui::InputText("Scene Name", &SceneName,
                         ImGuiInputTextFlags_EnterReturnsTrue | ImGuiInputTextFlags_CharsNoBlank))
    {
        UE_LOG(LogControlPanel, Log, "SceneName : %s", SceneName.c_str());
    }

    /**
     * Scene IO
     * 
     */
    if (ImGui::Button("New Scene"))
    {
        GEngine->GetWorld().Clear();
    }
    if (ImGui::Button("Save Scene"))
    {
        FString FilePath = SceneName + ".Scene";
        FSceneIO::SaveSceneToFile(FilePath, GEngine->GetWorld());
    }
    if (ImGui::Button("Load Scene"))
    {
        FString FilePath = SceneName + ".Scene";
        FSceneIO::LoadSceneFromFile(FilePath, GEngine->GetWorld());
    }
    ImGui::Separator();

    /**
     * Projection Mode.
     *
     */
    if (ImGui::Checkbox("Orthogonal", &bIsOrthogonal))
    {
        if (bIsOrthogonal)
        {
            //EditorViewportClient->SetProjectionMode(EEditorProjectionMode::Orthographic);
        }
        else
        {
            // EditorViewportClient->SetProjectionMode(EEditorProjectionMode::Perspective);
        }
    }

    /**
     * Camera FOV.
     *
     */
    //FOV = EditorViewportClient->GetCameraFov();
    if (ImGui::DragScalar("FOV", ImGuiDataType_Float, &FOV, DragSpeed, &FOVMin, &FOVMax))
    {
        //EditorViewportClient->SetCameraFov(FOV);
    }

    /**
     * Camera Location.
     *
     */
    //CameraPos = EditorViewportClient->GetCameraLocation();
    ImGui::InputFloat3("Camera Location", &CameraPos.X, "%.3f");
    if (ImGui::IsItemDeactivatedAfterEdit())
    {
        //EditorViewportClient->SetCameraLocation(CameraPos);

        UE_LOG(LogProperty, Log, "Camera Position: (%f, %f, %f)", CameraPos.X, CameraPos.Y,
               CameraPos.Z);
    }
    /**
     * Camera Rotation.
     *
     */
    //EditorViewportClient->GetCameraRotation(CameraRot.Yaw, CameraRot.Pitch, CameraRot.Roll);
    ImGui::InputFloat3("Camera Rotation", &CameraRot.Pitch, "%.3f");
    if (ImGui::IsItemDeactivatedAfterEdit())
    {
       // EditorViewportClient->SetCameraRotation(CameraRot.Yaw, CameraRot.Pitch, CameraRot.Roll);

        UE_LOG(LogProperty, Log, "Camera Position: (%f, %f, %f)", CameraRot.Pitch, CameraRot.Yaw,
               CameraRot.Roll);
    }

    ImGui::End();
    ImGui::PopStyleVar();
}

void SControlPanel::Update(float deltaTime) {}

void SControlPanel::SetViewportClient(FEditorViewportClient *InEditorViewportClient)
{
    EditorViewportClient = InEditorViewportClient;
}
