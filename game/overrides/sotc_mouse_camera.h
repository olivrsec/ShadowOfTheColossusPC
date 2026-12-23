#pragma once

#include "ps2_runtime.h"
#include "ps2_runtime_macros.h"
#include "runtime/host_menu.h"
#include "runtime/state_manager.h"
#include "sotc_bow_aim.h"
#include <cstring>

// Mouse look for the USA edition. The game ignores weak pushes of the right stick
// and leaves its free camera when the stick reads zero, so a mouse cannot act as
// a stick. This code adds the mouse's angle to the free camera and holds it until
// the player resets, looks, draws the bow or uses a controller, or a scene starts.
// With the bow drawn, the mouse moves the sight and the game frames it.
namespace sotc_mouse_camera
{
    inline constexpr uint32_t kRightStick = 0x01343010u; // GAMEUTIL_get_1p_right_analog_input
    inline constexpr uint32_t kMergeYaw = 0x01347878u;   // get_merge_yaw_nico_yaw_pitch_cntrl
    inline constexpr uint32_t kMergePitch = 0x013478F0u; // get_merge_pitch_nico_yaw_pitch_cntrl
    // Return addresses: the game camera's input, and its free mode's two merges.
    inline constexpr uint32_t kCameraReturn = 0x0141EAD8u;
    inline constexpr uint32_t kFreeYawReturn = 0x01422FDCu;
    inline constexpr uint32_t kFreePitchReturn = 0x01422FE8u;
    inline constexpr uint32_t kStickInCamera = 0x137Cu; // the caller passes camera + this
    inline constexpr uint32_t kCameraMode = 0x1360u;
    inline constexpr uint32_t kOffsetYaw = 0x40u, kOffsetPitch = 0x50u; // in the yaw / pitch control
    inline constexpr uint32_t kHeldButtons = 0x0118D680u;
    inline constexpr uint32_t kAttract = 0x01465E38u, kTitleActive = 0x01466DB4u; // the demo and the title menu
    inline constexpr uint32_t kResetOrLook = 0x1u | 0x4u; // L2, L1
    // Nonzero for the game's free camera test, too small to turn the view.
    inline constexpr float kRest = 1e-5f;
    inline constexpr float kRadiansPerPixel = 0.05f * 3.14159265f / 180.0f; // at sensitivity 1

    inline PS2Runtime::RecompiledFunction originalStick = nullptr, originalYaw = nullptr, originalPitch = nullptr;
    inline bool held = false;
    inline bool scene = true; // a cutscene has the camera, or nothing does yet
    inline desktop_input::MouseMotion turn;

    // Modes the player steers: automatic (1, 2), look (4, 5) and free (6). The
    // others (target change, aiming, cutscenes) take the view and end the hold.
    inline constexpr uint32_t kSceneMode = 8u;
    inline bool playerMode(uint32_t mode) { return mode == 1 || mode == 2 || (mode >= 4 && mode <= 6); }

    inline void apply(float &x, float &y, desktop_input::MouseMotion travel, uint32_t mode, uint32_t buttons, bool aiming)
    {
        turn = {};
        if ((buttons & kResetOrLook) || !playerMode(mode) || aiming)
            held = false;
        else if (x != 0.0f || y != 0.0f)
            held = false; // a controller or the camera keys: the game's own behaviour
        else if (travel.x != 0.0f || travel.y != 0.0f || held)
        {
            turn = travel;
            held = true;
            x = kRest;
        }
    }

    inline void rightStick(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
    {
        const uint32_t caller = GPR_U32(ctx, 31);
        const uint32_t xAt = GPR_U32(ctx, 4), yAt = GPR_U32(ctx, 5);
        originalStick(rdram, ctx, runtime);
        if (caller != kCameraReturn || xAt < kStickInCamera || xAt > PS2_RAM_SIZE - 4 || yAt > PS2_RAM_SIZE - 4)
            return;
        float x, y;
        std::memcpy(&x, rdram + xAt, 4);
        std::memcpy(&y, rdram + yAt, 4);
        const uint32_t mode = Ps2FastRead32(rdram, xAt - kStickInCamera + kCameraMode);
        const auto travel = desktop_input::takeMouseTravel();
        scene = mode == kSceneMode;
        desktop_input::claimMouseCamera(playerMode(mode), scene);
        const bool aiming = sotc_bow_aim::aimingFrames > 0;
        if (aiming)
            --sotc_bow_aim::aimingFrames;
        savestates::autosaveTick(playerMode(mode) && !Ps2FastRead32(rdram, kAttract) && !Ps2FastRead32(rdram, kTitleActive),
                                 hostmenu::settings().autosaveMinutes.load(std::memory_order_relaxed));
        apply(x, y, travel, mode, Ps2FastRead32(rdram, kHeldButtons), aiming);
        std::memcpy(rdram + xAt, &x, 4);
    }

    // The merge adds the control's offset to the camera's angle and clips it to
    // the game's limits, so the mouse goes through the offset for that one call.
    // Yaw grows to the right and pitch upwards; mouse y grows downwards.
    template <PS2Runtime::RecompiledFunction &original, uint32_t caller, uint32_t offset, float desktop_input::MouseMotion::*axis, int sign>
    void merge(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
    {
        const uint32_t at = GPR_U32(ctx, 4) + offset;
        const float angle = turn.*axis * sign * kRadiansPerPixel;
        if (GPR_U32(ctx, 31) != caller || angle == 0.0f || at > PS2_RAM_SIZE - 4)
            return original(rdram, ctx, runtime);
        turn.*axis = 0.0f;
        float saved;
        std::memcpy(&saved, rdram + at, 4);
        const float moved = saved + angle;
        std::memcpy(rdram + at, &moved, 4);
        original(rdram, ctx, runtime);
        std::memcpy(rdram + at, &saved, 4);
    }

    inline void install(PS2Runtime &runtime)
    {
        if (!runtime.hasFunction(kRightStick) || !runtime.hasFunction(kMergeYaw) || !runtime.hasFunction(kMergePitch))
            return;
        if (runtime.lookupFunction(kRightStick) == rightStick)
            return;
        originalStick = runtime.lookupFunction(kRightStick);
        originalYaw = runtime.lookupFunction(kMergeYaw);
        originalPitch = runtime.lookupFunction(kMergePitch);
        runtime.registerFunction(kRightStick, rightStick);
        runtime.registerFunction(kMergeYaw, merge<originalYaw, kFreeYawReturn, kOffsetYaw, &desktop_input::MouseMotion::x, 1>);
        runtime.registerFunction(kMergePitch, merge<originalPitch, kFreePitchReturn, kOffsetPitch, &desktop_input::MouseMotion::y, -1>);
    }
}
