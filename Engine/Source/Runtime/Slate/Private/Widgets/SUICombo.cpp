#include "Runtime/Slate/Public/Widgets/SUICombo.h"
#include "ThirdParty/imgui/imgui.h"

 SUICombo::SUICombo(const FString &name, const char *items) : SUIMaster(name), Items(items)
 {
 }

SUICombo::~SUICombo() 
{ 
	delete Items; 
}

void SUICombo::Render() 
{  

}
