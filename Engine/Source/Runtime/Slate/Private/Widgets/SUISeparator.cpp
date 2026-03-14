#include "Runtime/Slate/Public/Widgets/SUISeparator.h"
#include "ThirdParty/imgui/imgui.h"
SUISeparator::SUISeparator(const FString &name) : SUIMaster(name)
{

}

SUISeparator::~SUISeparator() {}

void SUISeparator::Render() 
{
	ImGui::Separator(); 
}
