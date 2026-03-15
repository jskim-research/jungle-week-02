#include "Runtime/Slate/Public/Widgets/UIButton.h"
#include "ThirdParty/imgui/imgui.h"

SUIButton::SUIButton(const FString name) : SUIMaster(std::move(name)) {}
SUIButton::~SUIButton()
{
}

void SUIButton::SetText(const char* fmt, ...)
{
    char    buf[1024];
    va_list args;
    va_start(args, fmt);
    vsnprintf(buf, sizeof(buf), fmt, args);
    va_end(args);
    Text = buf;
}

void SUIButton::Render()
{
    if (!bIsVisible)
        return;

    // ID 충돌 방지를 위해 Name + ##Button
    std::string buttonID = Name + "##Button";

    // 버튼 안에 Text를 표시
    const char *label = Text.empty() ? Name.c_str() : Text.c_str();

    if (ImGui::Button(label))
    {
        if (OnClicked)
            OnClicked();
    }
}