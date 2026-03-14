#include "Runtime/Slate/Public/Widgets/SUIText.h"
#include "ThirdParty/imgui/imgui.h"

 SUIText::SUIText(const FString name) 
	 : SUIMaster(std::move(name))
 {

 }

 SUIText::~SUIText() {}

 void SUIText::SetText(const char *fmt, ...) 
{
    char    buf[1024];
    va_list args;
    va_start(args, fmt);
    vsnprintf(buf, sizeof(buf), fmt, args);
    va_end(args);
    Text = buf;
}

 void SUIText::Render() { 
	 ImGui::Text(Text.c_str()); 
}
