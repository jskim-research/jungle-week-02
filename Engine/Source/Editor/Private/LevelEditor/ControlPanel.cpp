#include "LevelEditor/ControlPanel.h"
#include "EngineGlobals.h"
#include "HAL/Platform.h"
#include "Logging/LogMacros.h"
#include "Runtime/Core/CoreGlobals.h"
#include "UIHorizontalPanel.h"
#include <imgui.h>
#include <imgui_stdlib.h>
#include "SceneJson.h"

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
    static int  item_current = 0;
    ImGui::Combo("Primitive", &item_current, items, IM_COUNTOF(items));
    switch (item_current)
    {
    case 0:
        break;
    case 1:
        break;
    case 2:
        break;
    }

    if (ImGui::Button("Spawn"))
    {
        // Actor Spawn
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

    if (ImGui::Button("New Scene"))
    {
        // TODO : New Scene
    }
    if (ImGui::Button("Save Scene"))
    {
        // TODO: Save Scene (¿ì¼± ½ºÅµ)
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
        }
        else
        {
        }
    }
    ImGui::DragScalar("FOV", ImGuiDataType_Float, &FOV, drag_speed, &FOVMin, &FOVMax);

    ImGui::InputFloat3("Camera Location", camPos, "%.3f");
    ImGui::InputFloat3("Camera Rotation", camRot, "%.3f");

    ImGui::End();
    ImGui::PopStyleVar();
}

void SControlPanel::Update(float deltaTime) {}
