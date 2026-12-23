#pragma once

#include "ps2_runtime.h"
#include "ps2_runtime_macros.h"
#include "runtime/cheats.h"
#include "runtime/state_manager.h"
#include <cstdio>
#include <cstdlib>
#include <cstring>

// The Cheats tab's teleport (USA edition): takes Wander and Agro to a colossus,
// where the game puts them for a rematch, or to a save shrine. A colossus
// becomes the next one to fight. The game autosaves before it goes.
// For tests, SOTC_TEST_WARP=<file> goes, without a save, where the file says:
// a target number, or "number x y z" for Wander alone to that point.
namespace sotc_teleport
{
    inline constexpr uint32_t kPerTick = 0x01343010u; // GAMEUTIL_get_1p_right_analog_input
    inline constexpr uint32_t kCameraReturn = 0x0141EAD8u; // its call from the game camera, once a tick
    inline constexpr uint32_t kFirstObject = 0x0137C348u, kSetPosition = 0x013522A0u, kSetActiveBoss = 0x013494D8u;
    inline constexpr uint32_t kLoadStage = 0x0135DF88u; // forceLoadSeamlessStage
    inline constexpr uint32_t kWanders = 0x01465900u, kHorses = 0x01465904u;
    inline constexpr uint32_t kAttract = 0x01465E38u, kTitleActive = 0x01466DB4u, kTimeAttack = 0x01465D38u;
    inline constexpr uint32_t kActiveBoss = 0x01465AD0u;
    inline constexpr uint32_t kBosses = 0x0156A540u, kBossBytes = 0xECu;
    inline constexpr uint32_t kShrines = 0x01538078u, kShrineBytes = 0x44u;
    inline constexpr int kHeldTicks = 240; // until the stage around them has loaded

    struct Spot
    {
        float x, y, z, yaw; // as gameflowSetPos takes them: x and z negated
    };

    inline PS2Runtime::RecompiledFunction original = nullptr;
    inline Spot wanderSpot{}, horseSpot{};
    inline bool moveHorse = false, saving = false;
    inline int ticks = 0;
    inline uint64_t loads = 0;

    template <typename T>
    T read(const uint8_t *ram, uint32_t address)
    {
        T value;
        std::memcpy(&value, ram + address, sizeof(value));
        return value;
    }

    // A point the game keeps from the centre of a stage's 600-unit square.
    inline Spot spot(const uint8_t *ram, int square, uint32_t at)
    {
        return {read<float>(ram, at) + (square % 10) * 600.0f - 2700.0f, read<float>(ram, at + 4u),
                read<float>(ram, at + 8u) - (square / 10) * 600.0f + 2700.0f, read<float>(ram, at + 12u)};
    }

    inline uint32_t call(uint8_t *ram, const R5900Context &ctx, PS2Runtime *runtime, uint32_t function, uint32_t a0, const Spot &to = {})
    {
        R5900Context local = ctx;
        SET_GPR_U32(&local, 29, GPR_U32(&ctx, 29) - 0x100u);
        SET_GPR_U32(&local, 4, a0);
        local.f[12] = to.x, local.f[13] = to.y, local.f[14] = to.z;
        local.f[15] = 0, local.f[16] = to.yaw, local.f[17] = 0;
        local.pc = function;
        runtime->lookupFunction(function)(ram, &local, runtime);
        return GPR_U32(&local, 2);
    }

    // Where a target is. False for an unknown one.
    inline bool aim(const uint8_t *ram, int target)
    {
        if (target >= 1 && target <= 16)
        {
            const uint32_t entry = kBosses + (target - 1) * kBossBytes;
            horseSpot = wanderSpot = spot(ram, ram[entry + 0x51u], entry + 0x64u);
            wanderSpot.x += 3.0f;
        }
        else if (target >= cheats::kShrineTarget && target < cheats::kShrineTarget + cheats::kShrineCount)
        {
            const uint32_t entry = kShrines + cheats::kShrines[target - cheats::kShrineTarget].index * kShrineBytes;
            wanderSpot = spot(ram, ram[entry], entry + 0x14u);
            horseSpot = spot(ram, ram[entry], entry + 0x24u);
        }
        else
            return false;
        return moveHorse = true;
    }

    inline void go(uint8_t *ram, const R5900Context &ctx, PS2Runtime *runtime, int target)
    {
        if (target <= 16 && read<uint32_t>(ram, kActiveBoss) != static_cast<uint32_t>(target - 1))
            call(ram, ctx, runtime, kSetActiveBoss, kBosses + (target - 1) * kBossBytes);
        ticks = kHeldTicks;
    }

    inline void tick(uint8_t *ram, const R5900Context &ctx, PS2Runtime *runtime)
    {
        if (loads != savestates::loads()) // a loaded state is somewhere else
        {
            loads = savestates::loads();
            cheats::target = ticks = 0;
            saving = false;
        }
        static const char *const testFile = std::getenv("SOTC_TEST_WARP");
        if (FILE *file = testFile ? std::fopen(testFile, "r") : nullptr)
        {
            int target = 0;
            float x, y, z;
            const int fields = std::fscanf(file, "%d %f %f %f", &target, &x, &y, &z);
            std::fclose(file);
            std::remove(testFile);
            if ((fields == 1 || fields == 4) && aim(ram, target))
            {
                if (fields == 4)
                {
                    wanderSpot = {-x, y, -z, 0};
                    moveHorse = false;
                }
                go(ram, ctx, runtime, target);
            }
        }
        if (const int target = cheats::target)
        {
            const bool playing = !read<uint32_t>(ram, kAttract) && !read<uint32_t>(ram, kTitleActive) && !read<uint32_t>(ram, kTimeAttack);
            if (!playing || !aim(ram, target))
                cheats::target = 0;
            else if (!saving)
                saving = savestates::autosaveNow(); // tried again while another save or load runs
            else if (!savestates::busy())
            {
                saving = false;
                cheats::target = 0;
                go(ram, ctx, runtime, target);
            }
        }
        if (ticks <= 0)
            return;
        --ticks;
        if (const uint32_t horse = moveHorse ? call(ram, ctx, runtime, kFirstObject, kHorses) : 0)
            call(ram, ctx, runtime, kSetPosition, horse, horseSpot);
        if (const uint32_t wander = call(ram, ctx, runtime, kFirstObject, kWanders))
            call(ram, ctx, runtime, kSetPosition, wander, wanderSpot);
        // The game loads the land when Wander walks over a line in a square,
        // which he skipped: without this it stays empty until he does.
        if (ticks == kHeldTicks - 1)
            call(ram, ctx, runtime, kLoadStage, 0);
    }

    inline void hook(uint8_t *ram, R5900Context *ctx, PS2Runtime *runtime)
    {
        if (GPR_U32(ctx, 31) == kCameraReturn)
            tick(ram, *ctx, runtime);
        original(ram, ctx, runtime);
    }

    inline void install(PS2Runtime &runtime)
    {
        if (!runtime.hasFunction(kPerTick) || !runtime.hasFunction(kFirstObject) || !runtime.hasFunction(kSetPosition) ||
            !runtime.hasFunction(kSetActiveBoss) || !runtime.hasFunction(kLoadStage) || runtime.lookupFunction(kPerTick) == hook)
            return;
        original = runtime.lookupFunction(kPerTick);
        runtime.registerFunction(kPerTick, hook);
        cheats::available = true;
    }
}
