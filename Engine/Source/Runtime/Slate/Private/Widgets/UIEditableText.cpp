#include "Runtime/Slate/Public/Widgets/UIEditableText.h"
#include "Runtime/Core/Public/HAL/Platform.h"
#include "ThirdParty/imgui/imgui.h"
#include <cstdarg>
#include <cstdio>

SUIEditableText::SUIEditableText(const FString name) : SUIMaster(std::move(name))
{
    Buffer[0] = '\0';
}

SUIEditableText::~SUIEditableText() {}

void SUIEditableText::SetText(const char *fmt, ...)
{
    char    buf[1024];
    va_list args;
    va_start(args, fmt);
    vsnprintf(buf, sizeof(buf), fmt, args);
    va_end(args);

    Text = buf;

    strncpy_s(Buffer, buf, sizeof(Buffer));
    Buffer[sizeof(Buffer) - 1] = '\0';
}

void SUIEditableText::Render()
{
    if (!bIsVisible)
        return;

    // ImGui ID 충돌 방지
    FString inputID = Name + "##InputText";

    ImGui::SetNextItemWidth(Size);

    if (ImGui::InputText(inputID.c_str(), Buffer, sizeof(Buffer),
                         ImGuiInputTextFlags_EnterReturnsTrue))
    {
        // Enter 키 눌렸을 때 콜백 호출
        Text = Buffer;
    }
}