#pragma once

namespace desktop_input
{
    // The guest expects camera orbit, opposite to the desktop view direction.
    constexpr float cameraStickX(float viewX) { return -viewX; }

    struct MouseMotion {
        float x = 0.0f, y = 0.0f;
    };

    // Guest-side gameplay hooks read the same relative sample as the camera,
    // before the camera-specific horizontal sign change.
    MouseMotion mouseMotion();
    // While the game camera takes the mouse itself (renewed on every guest camera
    // update), mouse motion stays off the right stick and adds up here in
    // pixels, scaled by the sensitivity. takeMouseTravel() returns the sum and clears it.
    void claimMouseCamera(bool claim);
    MouseMotion takeMouseTravel();
    // Horizontal camera key bindings before mouse motion and camera transforms.
    int boundCameraHorizontal();
}
