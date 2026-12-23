#pragma once
#include <array>
#include <cstddef>
#include <cstdint>

namespace desktop_input
{
    struct State {
        uint16_t buttons = 0; // pressed PS2 bits, merged with the physical pad
        uint8_t lx = 128, ly = 128, rx = 128, ry = 128;
    };
    enum class PromptStyle { PlayStation, Xbox, Keyboard };
    enum class Control : size_t {
        MoveUp, MoveDown, MoveLeft, MoveRight, Jump, Attack, Grab, Action,
        Horse, WeaponLeft, WeaponRight, Look, CameraReset, Crouch, Start, Select,
        DpadUp, DpadDown, L3, R3, CameraLeft, CameraRight, CameraUp, CameraDown,
        Confirm, Cancel, Count
    };
    struct PromptProfile {
        PromptStyle style = PromptStyle::PlayStation;
        // Raylib/GLFW key code, -(button + 1) for mouse, or zero for unbound.
        std::array<int, static_cast<size_t>(Control::Count)> codes{};
        bool mouseCamera = true;
        int code(Control control) const { return codes[static_cast<size_t>(control)]; }
        uint64_t variant() const;
    };
    // All window/cursor operations run on the host thread, once per frame.
    void initialize();
    void poll(bool menuBlocked);
    void gamepadActivity(PromptStyle style);
    // Guest thread reads only this synchronized snapshot, never GLFW state.
    State read();
    PromptProfile prompts();
    // The launcher's button_prompts choices, in the order the Controls tab shows them.
    inline constexpr const char *kPromptModes[] = {"auto", "playstation", "xbox", "keyboard"};
    // The in-game Controls tab. Saved to the launcher's keyboard and mouse profile,
    // and promptMode to its preferences.
    struct Options {
        bool mouseCamera = true, invertX = false, invertY = false, grabToggle = false;
        float sensitivity = 1.0f;
        int promptMode = 0; // index in kPromptModes
    };
    Options options();
    void setOptions(const Options &options);
    // Guest side: with grabToggle on, a press of `held` switches it on or off.
    bool grabButton(bool held);
    // While the host menu has the input: whether a hold from before goes on.
    // `gamepad`: the controller's own button is down.
    bool keepsGrab(bool gamepad);
    // The loaded state had grab pressed: it stays held until the player presses it.
    void noteLoadedGrab(bool held);
    // Ends a hold that outlives its button, from grabToggle or a loaded state.
    void releaseGrab();
    void resetAfterStateLoad();
}
