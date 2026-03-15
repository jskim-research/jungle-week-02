#pragma once

class FLogOutputDevice;

extern bool GIsRequestingExit;

inline bool IsEngineExitRequested()
{ return GIsRequestingExit; }

extern FLogOutputDevice *GLog;
