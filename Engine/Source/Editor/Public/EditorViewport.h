#pragma once
#include "Editor/public/Camera/EditorCameraInput.h"
#include "Editor/public/EditorViewportClient.h"
#include "Runtime/ApplicationCore/Public/GenericPlatform/GenericApplicationMessageHandler.h"
#include "Runtime/Core/Public/HAL/Platform.h"

class FEditorViewportClient;

/**
 * Editor viewport responsible for receiving window input events
 * and forwarding them to the editor viewport client.
 */
class FEditorViewport : public FGenericApplicationMessageHandler
{
  public:
    virtual bool OnKeyDown(EKey Key, bool bIsRepeat) override;
    virtual bool OnKeyUp(EKey Key) override;

    virtual bool OnMouseDown(EKey Button, int32 X, int32 Y) override;
    virtual bool OnMouseUp(EKey Button, int32 X, int32 Y) override;
    virtual bool OnMouseDoubleClick(EKey Button, int32 X, int32 Y) override;

    virtual bool OnMouseMove(int32 X, int32 Y) override;
    virtual bool OnRawMouseMove(int32 DeltaX, int32 DeltaY) override;
    virtual bool OnMouseWheel(float Delta, int32 X, int32 Y) override;

    virtual bool OnSizeChanged(int32 Width, int32 Height) override;

    void                   SetEditorViewportClient(FEditorViewportClient *InViewportClient);
    FEditorViewportClient *GetEditorViewportClient();

  private:
    FEditorViewportClient *ViewportClient = nullptr;
};