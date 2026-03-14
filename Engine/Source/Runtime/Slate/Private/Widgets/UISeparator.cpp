#include "Runtime/Slate/Public/Widgets/UISeparator.h"
#include "ThirdParty/imgui/imgui.h"
SUISeparator::SUISeparator(const FString &name) : SUIMaster(name)
{

}

SUISeparator::~SUISeparator() {}

void SUISeparator::Render() 
{
	ImGui::Separator(); 
}
