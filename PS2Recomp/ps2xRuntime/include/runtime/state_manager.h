#pragma once
#include <array>
#include <cstdint>
#include <filesystem>
#include <functional>
#include <span>
#include <string>
#include <vector>
class PS2Runtime;
namespace savestates
{
    constexpr int FirstAutoSlot = 6;
#if defined(__ANDROID__) || defined(PLATFORM_VITA)
    constexpr int SlotCount = FirstAutoSlot; // 0 quick, 1..5 manual
#else
    constexpr int SlotCount = FirstAutoSlot + 2; // and two autosaves, the older one replaced
#endif
    enum class Action { Save, Load, Delete };
    struct Slot { bool exists = false; uint64_t bytes = 0; std::string modified; };
    void bind(PS2Runtime *runtime);
    void request(Action action, int slot = 0);
    bool tryRequest(Action action, int slot);
    bool ready();
    bool busy();
    std::string status();
    std::array<Slot, SlotCount> slots();
    std::filesystem::path directory();
    std::filesystem::path path(int slot);
    // Guest side, every game camera update: saves after `minutes` of play (0: off).
    void autosaveTick(bool playing, int minutes);
    // Saves over the older autosave now. False while another save or load runs.
    bool autosaveNow();
    // Host side, before stopping the game: saves recent play, for 3 s at most.
    void autosaveBeforeExit();
    uint32_t checksum(std::span<const uint8_t> bytes);
    uint32_t checksum(const std::vector<uint8_t> &bytes);
    // Runtime executor side; not callable from the UI thread.
    bool take(Action &action, int &slot);
    void startSaveWrite(std::function<void()> write);
    void complete(const std::string &message, bool saved = false);
    // How many states the game has loaded: what the game keeps outside its
    // memory notices a load by this changing.
    uint64_t loads();
    void noteLoaded();
}
