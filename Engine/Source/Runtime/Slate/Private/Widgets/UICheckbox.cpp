#include "Runtime/Slate/Public/Widgets/UICheckbox.h"
#include "ThirdParty/imgui/imgui.h"

SUICheckbox::SUICheckbox(const FString name) : SUIMaster(std::move(name)) {}

SUICheckbox::~SUICheckbox() {}

void SUICheckbox::Render()
{
    if (!bIsVisible)
        return;

    // ID 충돌 방지
    std::string checkboxID = Name + "##Checkbox";

    // ImGui 체크박스 렌더링
    if (ImGui::Checkbox(checkboxID.c_str(), &bChecked))
    {
        // 체크 상태 변경 시 콜백 호출
        if (OnCheckedChanged)
            OnCheckedChanged(bChecked);
    }
}