#include "Engine/Source/Editor/Public/Camera/EditorCameraController.h" //TODO: path 등록 후 수정 필요
#include "Engine/Source/Editor/Public/Camera/EditorCameraConfig.h"
#include "Engine/Source/Editor/Public/Camera/EditorCameraInput.h"
#include "Engine/Source/Editor/Public/Camera/EditorCameraTransformState.h"
#include "Engine/Source/Editor/Public/Camera/EditorViewportClient.h"
#include "Engine/Source/Editor/Public/Camera/ViewportViewState.h"
#include <algorithm>

CEditorCameraController::CEditorCameraController(const FEditorCameraControllerConfig& InConfig)
    : Config(InConfig)
    , LinearVelocity(0.0f, 0.0f, 0.0f)
    , FovVelocity(0.0f)
{
}

void CEditorCameraController::Update(FEditorCameraTransformState& InOutTransform,
                                     const FEditorViewportViewState& ViewState,
                                     const FEditorCameraInput& Input, float DeltaTime)
{
    if (Input.bMouseLook || Input.bOrbit)
    {
        InOutTransform.YawDegrees += Input.YawDelta * Config.RotationSpeed;
        InOutTransform.PitchDegrees += Input.PitchDelta * Config.RotationSpeed;

        InOutTransform.PitchDegrees = (std::max)(Config.MinPitchDegrees, (std::min)(InOutTransform.PitchDegrees, Config.MaxPitchDegrees));
    }

    FVector Acceleration(0.0f, 0.0f, 0.0f);

    FVector Forward = InOutTransform.GetForward();
    FVector Right = InOutTransform.GetRight();
    FVector Up = InOutTransform.GetUp();

    Acceleration += Forward * Input.MoveForward;
    Acceleration += Right * Input.MoveRight;
    Acceleration += Up * Input.MoveUpLocal;

    Acceleration += FVector(0.0f, 0.0f, 1.0f) * Input.MoveUpWorld;

    LinearVelocity += Acceleration * Config.TranslationAcceleration * DeltaTime;

    float DampingScale = 1.0f - (Config.TranslationDamping * DeltaTime);
    LinearVelocity *= (std::max)(0.0f, DampingScale);

    InOutTransform.Position += LinearVelocity * DeltaTime;

    if (Input.bPan)
    {
        InOutTransform.Position -=
            Right * Input.PanX * Config.TranslationAcceleration * Config.PanSpeed * DeltaTime;
        InOutTransform.Position +=
            Up * Input.PanY * Config.TranslationAcceleration * Config.PanSpeed * DeltaTime;
    }

    if (std::abs(Input.Zoom) > 0.001f)
    {
        InOutTransform.Position += Forward * Input.Zoom * Config.ZoomSpeed * DeltaTime;
    }

    if (Input.bOrbit)
    {
        FVector Direction = InOutTransform.Position - InOutTransform.Pivot;
        float   Distance = Direction.Length();
        FVector NewForward = InOutTransform.GetForward();
        InOutTransform.Position = InOutTransform.Pivot - (NewForward * Distance);
    }
}

void CEditorCameraController::ResetVelocity()
{
    LinearVelocity = FVector(0.0f, 0.0f, 0.0f);
    FovVelocity = 0.0f;
}
