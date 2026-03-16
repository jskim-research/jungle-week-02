#include "Editor/PropertyPanel.h"
#include "EditorViewportClient.h"
#include "GameFramework/Actor.h"
#include "HAL/Platform.h"
#include "Logging/LogMacros.h"
#include "Runtime/Core/CoreGlobals.h"
#include <EngineGlobals.h>
#include <imgui.h>
#include <imgui_stdlib.h>

SPropertyPanel::SPropertyPanel(FString name) : SUIPanel(std::move(name)) {}

SPropertyPanel::~SPropertyPanel() {}

void SPropertyPanel::Render()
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

    /**
     * TODO
     * Get SRT from Picked Actor and Set Actor's SRT.
     */
    // Test Code

    // Location
    ImGui::InputFloat3("Translation", &PrimitivePos.X, "%.3f");
    if (ImGui::IsItemDeactivatedAfterEdit())
    {
        UE_LOG(LogProperty, Log, "Position: (%f, %f, %f)", PrimitivePos.X, PrimitivePos.Y,
               PrimitivePos.Z);
    }

    // Rotation
    ImGui::InputFloat3("Rotation", &PrimitiveRot.X, "%.3f");
    if (ImGui::IsItemDeactivatedAfterEdit())
    {
        UE_LOG(LogProperty, Log, "Rotation: (%f, %f, %f)", PrimitiveRot.X, PrimitiveRot.Y,
               PrimitiveRot.Z);
    }

    // Scale 3D
    ImGui::InputFloat3("Scale", &PrimitiveScale.X, "%.3f");
    if (ImGui::IsItemDeactivatedAfterEdit())
    {
        UE_LOG(LogProperty, Log, "Scale: (%f, %f, %f)", PrimitiveScale.X, PrimitiveScale.Y,
               PrimitiveScale.Z);
    }

    ImGui::End();
    ImGui::PopStyleVar();
}

void SPropertyPanel::Update(float deltaTime) {}

void SPropertyPanel::SetCameraportClient(FEditorViewportClient *InEditorViewportClient)
{
    EditorViewportClient = InEditorViewportClient;
}
