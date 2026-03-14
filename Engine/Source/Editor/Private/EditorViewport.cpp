#include "EditorViewport.h"

bool FEditorViewport::OnKeyDown(const FKeyEvent &InKeyEvent) { return false; }

bool FEditorViewport::OnKeyUp(const FKeyEvent &InKeyEvent) { return false; }

bool FEditorViewport::OnMouseDown(const FPointerEvent &InMouseEvent) { return false; }

bool FEditorViewport::OnMouseUp(const FPointerEvent &InMouseEvent) { return false; }

bool FEditorViewport::OnMouseMove(const FPointerEvent &InMouseEvent) { return false; }

bool FEditorViewport::OnMouseWheel(const FMouseWheelEvent &InWheelEvent) { return false; }

bool FEditorViewport::HandleImGuiKeyDown(const FKeyEvent &InKeyEvent) { return false; }

bool FEditorViewport::HandleImGuiMouseDown(const FPointerEvent &InMouseEvent) { return false; }

bool FEditorViewport::HandleViewportCameraInput(const FPointerEvent &InMouseEvent) { return false; }