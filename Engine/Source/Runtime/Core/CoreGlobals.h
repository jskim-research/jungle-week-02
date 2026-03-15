#pragma once

class FMalloc;

extern bool GIsRequestingExit;

inline bool IsEngineExitRequested()
{ return GIsRequestingExit; }

extern FMalloc *GMalloc;
