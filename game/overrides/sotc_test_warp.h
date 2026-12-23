#pragma once

#include "ps2_runtime.h"
#include "ps2_runtime_macros.h"
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>

// For testing the USA edition: SOTC_TEST_WARP=<file> takes Wander and Agro to
// a colossus when a number from 1 to 16 is written to the file. They land where
// the game puts them for a rematch, and that colossus becomes the next one.
// "number x y z" takes Wander alone to that place in the world instead.
namespace sotc_test_warp
{
    inline constexpr uint32_t kPerTick = 0x01343010u; // GAMEUTIL_get_1p_right_analog_input
    inline constexpr uint32_t kCameraReturn = 0x0141EAD8u; // its call from the game camera, once a tick
    inline constexpr uint32_t kFirstObject = 0x0137C348u, kSetPosition = 0x013522A0u, kSetActiveBoss = 0x013494D8u;
    inline constexpr uint32_t kWanders = 0x01465900u, kHorses = 0x01465904u;
    inline constexpr uint32_t kActiveBoss = 0x01465AD0u;
    inline constexpr uint32_t kBosses = 0x0156A540u, kBossBytes = 0xECu;
    inline constexpr int kHeldTicks = 240; // until the stage around them has loaded

    inline PS2Runtime::RecompiledFunction original = nullptr;
    inline int boss = -1, ticks = 0;
    inline float place[3];
    inline bool placed = false;

    template <typename T>
    T read(const uint8_t *ram, uint32_t address)
    {
        T value;
        std::memcpy(&value, ram + address, sizeof(value));
        return value;
    }

    inline uint32_t call(uint8_t *ram, const R5900Context &ctx, PS2Runtime *runtime, uint32_t function, uint32_t a0,
                         float x = 0, float y = 0, float z = 0, float yaw = 0)
    {
        R5900Context local = ctx;
        SET_GPR_U32(&local, 29, GPR_U32(&ctx, 29) - 0x100u);
        SET_GPR_U32(&local, 4, a0);
        local.f[12] = x, local.f[13] = y, local.f[14] = z;
        local.f[15] = 0, local.f[16] = yaw, local.f[17] = 0;
        local.pc = function;
        runtime->lookupFunction(function)(ram, &local, runtime);
        return GPR_U32(&local, 2);
    }

    inline void tick(uint8_t *ram, const R5900Context &ctx, PS2Runtime *runtime)
    {
        static const std::string path = std::getenv("SOTC_TEST_WARP");
        if (FILE *file = std::fopen(path.c_str(), "r"))
        {
            int number = 0;
            const int fields = std::fscanf(file, "%d %f %f %f", &number, &place[0], &place[1], &place[2]);
            const bool valid = (fields == 1 || fields == 4) && number >= 1 && number <= 16;
            std::fclose(file);
            std::remove(path.c_str());
            if (valid)
            {
                boss = number - 1;
                ticks = kHeldTicks;
                placed = fields == 4;
                if (read<uint32_t>(ram, kActiveBoss) != static_cast<uint32_t>(boss))
                    call(ram, ctx, runtime, kSetActiveBoss, kBosses + boss * kBossBytes);
            }
        }
        if (ticks <= 0)
            return;
        --ticks;
        if (placed)
        {
            // gameflowSetPos negates x and z.
            if (const uint32_t wander = call(ram, ctx, runtime, kFirstObject, kWanders))
                call(ram, ctx, runtime, kSetPosition, wander, -place[0], place[1], -place[2]);
            return;
        }
        // As bossStatSekibanJumpSetHorsePos: an offset from the centre of the
        // stage's 600-unit square, with x and z negated.
        const uint32_t entry = kBosses + boss * kBossBytes;
        const int square = ram[entry + 0x51u];
        const float x = read<float>(ram, entry + 0x64u) + (square % 10) * 600.0f - 2700.0f;
        const float y = read<float>(ram, entry + 0x68u);
        const float z = read<float>(ram, entry + 0x6Cu) - (square / 10) * 600.0f + 2700.0f;
        const float yaw = read<float>(ram, entry + 0x70u);
        if (const uint32_t horse = call(ram, ctx, runtime, kFirstObject, kHorses))
            call(ram, ctx, runtime, kSetPosition, horse, x, y, z, yaw);
        if (const uint32_t wander = call(ram, ctx, runtime, kFirstObject, kWanders))
            call(ram, ctx, runtime, kSetPosition, wander, x + 3.0f, y, z, yaw);
    }

    inline void hook(uint8_t *ram, R5900Context *ctx, PS2Runtime *runtime)
    {
        if (GPR_U32(ctx, 31) == kCameraReturn)
            tick(ram, *ctx, runtime);
        original(ram, ctx, runtime);
    }

    inline void install(PS2Runtime &runtime)
    {
        if (!std::getenv("SOTC_TEST_WARP") || !runtime.hasFunction(kPerTick) || runtime.lookupFunction(kPerTick) == hook)
            return;
        original = runtime.lookupFunction(kPerTick);
        runtime.registerFunction(kPerTick, hook);
    }
}
