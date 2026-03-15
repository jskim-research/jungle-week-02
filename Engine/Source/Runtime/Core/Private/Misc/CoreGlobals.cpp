#include "Engine/Source/Runtime/Core/CoreGlobals.h"
#include "Runtime/Core/Public/HAL/MemoryBase.h"

bool GIsRequestingExit = false; /* Indicates that MainLoop() should be exited at the end of the current iteration*/
FMalloc *GMalloc = nullptr; /** Global Allocator */
