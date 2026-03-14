#pragma once

#include "HAL/Platform.h"

class UEngineStatics
{
	static uint32 GenUUID()
	{
		return NextUUID++;
	}
	
	static uint32 NextUUID;
};