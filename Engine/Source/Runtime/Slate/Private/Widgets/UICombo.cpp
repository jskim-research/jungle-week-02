#include "Runtime/Slate/Public/Widgets/UICombo.h"
#include "ThirdParty/imgui/imgui.h"

 SUICombo::SUICombo(const FString &name, const TArray<FString> &items)
    : SUIMaster(name), Items(items)
 {

 }

SUICombo::~SUICombo() 
{
}

void SUICombo::Render() 
{  
    if (!bIsVisible)
        return;

    const char *preview = Items[CurrentIndex].c_str();

    if (ImGui::BeginCombo(Name.c_str(), preview))
    {
        for (int32 i = 0; i < Items.size(); ++i)
        {
            bool bSelected = (CurrentIndex == i);

            if (ImGui::Selectable(Items[i].c_str(), bSelected))
                CurrentIndex = i;

            if (bSelected)
                ImGui::SetItemDefaultFocus();
        }

        ImGui::EndCombo();
    }
}
