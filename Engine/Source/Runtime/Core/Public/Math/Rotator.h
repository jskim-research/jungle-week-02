#pragma once

/**
 * @brief FRotator
 *
 * Pitch: rotation around Y axis
 * Yaw  : rotation around Z axis
 * Roll : rotation around X axis
 * Composition order: Yaw -> Pitch -> Roll
 */
struct FRotator
{
    float Pitch;
    float Yaw;
    float Roll;

    static const FRotator Zero;

    FRotator();
    FRotator(float InPitch, float InYaw, float InRoll);
};