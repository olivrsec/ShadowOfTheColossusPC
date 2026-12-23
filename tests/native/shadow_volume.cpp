// The reduced shadow volume must count exactly as one closed prism per triangle.
#include "../../game/overrides/sotc_shadow_volume.h"
#include <chrono>
#include <cmath>
#include <cstdio>
#include <random>

using sotc_shadow_volume::Point;
using Mesh = std::vector<Point>;

// The volume's triangles as corners in a row.
static void append(Mesh &mesh, const Mesh &triangles, const float light[3])
{
    sotc_shadow_volume::Volume volume;
    sotc_shadow_volume::build(triangles, light, volume);
    for (const uint32_t i : volume.indices)
        mesh.push_back(volume.corners.at(i));
}

// Signed crossings of the ray from the camera to p.
static int count(const Mesh &volume, const Point &p)
{
    int total = 0;
    const auto det = [](const double a[3], const double b[3], const double c[3]) {
        return a[0] * (b[1] * c[2] - b[2] * c[1]) - a[1] * (b[0] * c[2] - b[2] * c[0]) + a[2] * (b[0] * c[1] - b[1] * c[0]);
    };
    for (size_t i = 0; i < volume.size(); i += 3)
    {
        double v[3][3], q[3] = {p[0], p[1], p[2]};
        for (int k = 0; k < 3; ++k)
            for (int r = 0; r < 3; ++r)
                v[k][r] = volume[i + k][r];
        const double x = det(q, v[1], v[2]), y = det(v[0], q, v[2]), z = det(v[0], v[1], q), all = det(v[0], v[1], v[2]);
        if (!((x > 0 && y > 0 && z > 0) || (x < 0 && y < 0 && z < 0)))
            continue;
        if (all / (x + y + z) < 1.0) // in front of p
            total += x > 0 ? 1 : -1;
    }
    return total;
}

int main()
{
    std::mt19937 random(7);
    std::uniform_real_distribution<float> unit(-1.0f, 1.0f);
    int failures = 0, shadowed = 0;
    size_t before = 0, after = 0;
    for (int round = 0; round < 60; ++round)
    {
        // A bumpy closed ball, now and then torn open or reaching behind the camera.
        const int rings = 8, sides = 12;
        const float depth = round % 3 ? 6.0f : 1.2f;
        std::vector<Point> grid;
        for (int r = 0; r <= rings; ++r)
            for (int s = 0; s < sides; ++s)
            {
                const float a = 3.14159265f * r / rings, b = 6.2831853f * s / sides;
                const float size = (r == 0 || r == rings) ? 1.0f : 1.0f + 0.3f * unit(random);
                grid.push_back({r % rings ? size * std::sin(a) * std::cos(b) : 0.0f, size * std::cos(a), depth + (r % rings ? size * std::sin(a) * std::sin(b) : 0.0f)});
            }
        Mesh triangles;
        for (int r = 0; r < rings; ++r)
            for (int s = 0; s < sides; ++s)
            {
                if (round % 4 == 1 && (r + s) % 11 == 0)
                    continue;
                const Point a = grid[r * sides + s], b = grid[r * sides + (s + 1) % sides], c = grid[(r + 1) * sides + s], d = grid[(r + 1) * sides + (s + 1) % sides];
                triangles.insert(triangles.end(), {a, b, c, b, d, c});
            }
        const float light[3] = {4.0f * unit(random), -4.0f, 4.0f * unit(random)};
        Mesh prisms, volume;
        for (size_t i = 0; i < triangles.size(); i += 3) // alone, no wall cancels
            append(prisms, {triangles[i], triangles[i + 1], triangles[i + 2]}, light);
        append(volume, triangles, light);
        before += prisms.size();
        after += volume.size();
        for (int i = 0; i < 400; ++i)
        {
            const Point p{3.0f * unit(random), 4.0f * unit(random) - 1.0f, depth + 4.0f * unit(random)};
            if (p[2] < 0.2f)
                continue;
            const int expected = count(prisms, p), got = count(volume, p);
            shadowed += expected != 0;
            failures += expected != got;
        }
    }
    // Speed on a colossus-sized model.
    Mesh large;
    for (int y = 0; y < 40; ++y)
        for (int x = 0; x < 40; ++x)
        {
            const auto at = [](int i, int j) { return Point{i * 0.1f, j * 0.1f, 9.0f + 0.2f * std::sin(i * 0.7f + j)}; };
            large.insert(large.end(), {at(x, y), at(x + 1, y), at(x, y + 1), at(x + 1, y), at(x + 1, y + 1), at(x, y + 1)});
        }
    const float light[3] = {1, -9, 2};
    sotc_shadow_volume::Volume reused;
    const auto start = std::chrono::steady_clock::now();
    for (int i = 0; i < 100; ++i)
        sotc_shadow_volume::build(large, light, reused);
    const double ms = std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - start).count() / 100;
    std::printf("shadow volume: %d mismatches, %d shadowed samples, %zu -> %zu corners, %.3f ms for %zu triangles\n",
                failures, shadowed, before, after, ms, large.size() / 3);
    return failures || shadowed < 500 || after >= before ? 1 : 0;
}
