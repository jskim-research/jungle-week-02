#include "Editor/ControlPanel.h"
#include "EngineGlobals.h"
#include "HAL/Platform.h"
#include "Logging/LogMacros.h"
#include "Runtime/Core/CoreGlobals.h"
#include "SceneJson.h"
#include <imgui.h>
#include <imgui_stdlib.h>
#include "Editor/Public/SceneIO.h"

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
    ImGuiIO io = ImGui::GetIO();
    ImGui::Text("FPS %.0f (%.0f ms) ", io.Framerate, 1000.f / io.Framerate);
    ImGui::Separator();

    const char *items[] = {"Sphere", "Cube", "Plane"};
    ImGui::Combo("Primitive", &CurrentItem, items, IM_COUNTOF(items));

    if (ImGui::Button("Spawn"))
    {
        // TODO: Actor Spawn
    }

    ImGui::SameLine();

    int32       num = 1;
    const float drag_speed = 0.2f;
    const int32 Min = 0;
    const int32 Max = 50;
    ImGui::DragScalar("Number of spawn", ImGuiDataType_S32, &num, drag_speed, &Min, &Max);

    if (ImGui::InputText("Scene Name", &SceneName,
                         ImGuiInputTextFlags_EnterReturnsTrue | ImGuiInputTextFlags_CharsNoBlank))
    {
        UE_LOG(LogControlPanel, Log, "SceneName : %s", SceneName.c_str());
    }

    // Use Scene IO
    if (ImGui::Button("New Scene"))
    {
        // TODO : New Scene
    }
    if (ImGui::Button("Save Scene"))
    {
        // TODO: Save Scene
    }
    if (ImGui::Button("Load Scene"))
    {
        // TODO: Load Scene
    }
    ImGui::Separator();

    if (ImGui::Checkbox("Orthogonal", &bIsOrthogonal))
    {
        if (bIsOrthogonal)
        {
            // InViewState.ProjectionMode = EEditorProjectionMode::Orthographic;
        }
        else
        {
            // InViewState.ProjectionMode = EEditorProjectionMode::Perspective;
        }
    }
    ImGui::DragScalar("FOV", ImGuiDataType_Float, &FOV, drag_speed, &FOVMin, &FOVMax);

    ImGui::InputFloat3("Camera Location", &CameraPos.X, "%.3f");
    if (ImGui::IsItemDeactivatedAfterEdit())
    {
        UE_LOG(LogProperty, Log, "Camera Position: (%f, %f, %f)", CameraPos.X, CameraPos.Y,
               CameraPos.Z);
    }
    ImGui::InputFloat3("Camera Rotation", &CameraRot.X, "%.3f");
    if (ImGui::IsItemDeactivatedAfterEdit())
    {
        UE_LOG(LogProperty, Log, "Camera Position: (%f, %f, %f)", CameraRot.X, CameraRot.Y,
               CameraRot.Z);
    }

    ImGui::End();
    ImGui::PopStyleVar();
}

void SControlPanel::Update(float deltaTime) {}
