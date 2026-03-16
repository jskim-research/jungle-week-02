#include "EditorViewportClient.h"
#include "Input/InputEvent.h"
#include "Runtime/Core/Public/HAL/Platform.h"
#include "Runtime/Core/Public/Math/Matrix.h"
#include <cmath>

// TODO

bool FEditorViewportClient::InputKey(EKey Key, EInputEvent Event) { return false; }

bool FEditorViewportClient::InputAxis(EKey Key, float Delta) { return false; }

bool FEditorViewportClient::MouseMove(int32 X, int32 Y) { return false; }

bool FEditorViewportClient::CapturedMouseMove(int32 DeltaX, int32 DeltaY) { return false; }

void FEditorViewportClient::ProcessClick(int32 X, int32 Y) {}

bool FEditorViewportClient::IsClickRelease(int32 X, int32 Y) const { return false; }
