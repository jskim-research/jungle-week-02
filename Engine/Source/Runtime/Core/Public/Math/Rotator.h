/**
 * @brief FRotator
 *
 * Pitch: rotation around Y axis
 * Yaw  : rotation around Z axis
 * Roll : rotation around X axis
 * Composition order: Roll -> Pitch -> Yaw
 */
struct FRotator
{
    float Pitch;
    float Yaw;
    float Roll;
};