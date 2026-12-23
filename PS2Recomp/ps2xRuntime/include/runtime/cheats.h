#pragma once

#include <atomic>
#include <iterator>

// The F1 menu's Cheats tab: the menu sets these, the game's hooks read them.
// They last until the game closes. The launcher can start with health and
// stamina on.
namespace cheats
{
    inline std::atomic<bool> available{false}; // the game's hooks are in place (USA edition)
    inline std::atomic<bool> infiniteHealth{false}, infiniteGrip{false};
    inline std::atomic<bool> used{false}; // any of them, since the game started: marks achievements

    inline constexpr const char *kColossi[] = {
        "1. Valus", "2. Quadratus", "3. Gaius", "4. Phaedra", "5. Avion", "6. Barba", "7. Hydrus", "8. Kuromori",
        "9. Basaran", "10. Dirge", "11. Celosia", "12. Pelagia", "13. Phalanx", "14. Cenobia", "15. Argus", "16. Malus"};
    // The save shrines by their square on the game's map, and their place in
    // the game's own list.
    struct Shrine
    {
        const char *name;
        int index;
    };
    inline constexpr Shrine kShrines[] = {
        {"F4 (temple)", 22}, {"C1", 0}, {"E1", 1}, {"G1", 2}, {"D2", 3}, {"F2", 4}, {"G2", 23}, {"E3 north", 6}, {"E3 south", 5},
        {"G3", 7}, {"B4 north", 8}, {"B4 south", 24}, {"C4", 9}, {"E4", 10}, {"G4", 11}, {"B5", 12}, {"C5", 13}, {"D5", 14},
        {"E5", 15}, {"G6", 16}, {"H6", 17}, {"D7", 18}, {"F7", 19}, {"G7", 20}, {"F8", 21}};
    inline constexpr int kShrineCount = static_cast<int>(std::size(kShrines));

    // The place the player asked for: 1-16 a colossus, from kShrineTarget on
    // kShrines, 0 none. The game's thread takes it.
    inline constexpr int kShrineTarget = 100;
    inline std::atomic<int> target{0};

    inline void toggle(std::atomic<bool> &cheat)
    {
        cheat = !cheat;
        if (cheat)
            used = true;
    }
    inline void teleport(int to)
    {
        used = true;
        target = to;
    }
}
