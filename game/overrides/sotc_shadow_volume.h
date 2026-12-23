#pragma once

#include <algorithm>
#include <array>
#include <cstdint>
#include <cstring>
#include <unordered_map>
#include <vector>

// The game draws a closed prism per shadow triangle and counts its faces. Two
// neighbours count the wall between them once up and once down, so only the
// walls that do not cancel are kept: the same count, a fraction of the fill.
namespace sotc_shadow_volume {

constexpr float kNear = 0.1f;
using Point = std::array<float, 3>;

struct PointHash
{
    size_t operator()(const Point &p) const
    {
        uint64_t hash = 0;
        for (const float v : p)
        {
            uint32_t bits;
            std::memcpy(&bits, &v, sizeof(bits));
            hash = (hash ^ (v == 0.0f ? 0u : bits)) * 0x9E3779B97F4A7C15ull; // -0 equals 0
            hash ^= hash >> 32;
        }
        return static_cast<size_t>(hash);
    }
};

struct Volume
{
    std::vector<Point> corners;    // near and far end of each extrusion edge
    std::vector<uint32_t> indices; // three per triangle, into corners
};

// triangles: three camera-space points each; d: the extrusion.
inline void build(const std::vector<Point> &triangles, const float d[3], Volume &volume)
{
    struct Extruded
    {
        Point near, far;
        bool behind;
    };
    struct Wall
    {
        uint64_t key; // lower and higher point
        int count;    // +1 from the lower to the higher
    };
    static thread_local std::vector<Extruded> points;
    static thread_local std::unordered_map<Point, uint32_t, PointHash> ids;
    static thread_local std::vector<Wall> walls;
    volume.indices.clear();
    const auto put = [&](uint32_t corner) { volume.indices.push_back(corner); };
    points.clear();
    ids.clear();
    walls.clear();
    // Each extrusion edge cut at z = 0.1 as microcode 8 does, so the far cap
    // stays in front of the camera.
    const auto extrude = [&](const Point &p) {
        const auto [it, added] = ids.try_emplace(p, static_cast<uint32_t>(points.size()));
        if (added)
        {
            Extruded e{p, {p[0] + d[0], p[1] + d[1], p[2] + d[2]}, false};
            const float zn = e.near[2], zf = e.far[2];
            if (zn <= kNear && zf <= kNear)
                e.behind = true;
            else if (zf < kNear || zn < kNear)
            {
                Point &out = zf < kNear ? e.far : e.near;
                const Point &in = zf < kNear ? e.near : e.far;
                const float t = (in[2] - kNear) / (in[2] - out[2]);
                for (int r = 0; r < 3; ++r)
                    out[r] = in[r] + (out[r] - in[r]) * t;
            }
            points.push_back(e);
        }
        return it->second;
    };
    for (size_t i = 0; i + 2 < triangles.size(); i += 3)
    {
        const Point &a = triangles[i], &b = triangles[i + 1], &c = triangles[i + 2];
        const float u[3] = {b[0] - a[0], b[1] - a[1], b[2] - a[2]}, w[3] = {c[0] - a[0], c[1] - a[1], c[2] - a[2]};
        const float n[3] = {u[1] * w[2] - u[2] * w[1], u[2] * w[0] - u[0] * w[2], u[0] * w[1] - u[1] * w[0]};
        const float facing = n[0] * d[0] + n[1] * d[1] + n[2] * d[2];
        if (facing == 0.0f)
            continue; // degenerate (strip joins) or edge-on
        uint32_t id[3] = {extrude(a), extrude(b), extrude(c)};
        if (facing > 0.0f)
            std::swap(id[1], id[2]); // the near face looks away from the extrusion
        if (points[id[0]].behind || points[id[1]].behind || points[id[2]].behind)
            continue; // the microcode drops a triangle with an edge wholly behind
        // Caps, faces outwards.
        for (const int k : {0, 1, 2})
            put(id[k] * 2u);
        for (const int k : {0, 2, 1})
            put(id[k] * 2u + 1u);
        for (int k = 0; k < 3; ++k)
        {
            const uint32_t from = id[k], to = id[(k + 1) % 3];
            walls.push_back({static_cast<uint64_t>(std::min(from, to)) << 32 | std::max(from, to), from < to ? 1 : -1});
        }
    }
    std::sort(walls.begin(), walls.end(), [](const Wall &a, const Wall &b) { return a.key < b.key; });
    for (size_t i = 0; i < walls.size();)
    {
        const uint64_t key = walls[i].key;
        int count = 0;
        for (; i < walls.size() && walls[i].key == key; ++i)
            count += walls[i].count;
        uint32_t from = static_cast<uint32_t>(key >> 32) * 2u, to = static_cast<uint32_t>(key) * 2u;
        if (count < 0)
            std::swap(from, to);
        for (count = count < 0 ? -count : count; count > 0; --count)
        {
            put(from), put(from + 1u), put(to + 1u);
            put(from), put(to + 1u), put(to);
        }
    }
    volume.corners.clear();
    for (const Extruded &e : points)
        volume.corners.insert(volume.corners.end(), {e.near, e.far});
}

} // namespace sotc_shadow_volume
