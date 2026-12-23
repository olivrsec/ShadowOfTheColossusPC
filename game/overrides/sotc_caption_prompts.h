#pragma once

#include "sotc_button_prompts.h"
#include <cstring>
#include <initializer_list>
#include <vector>

// The US tutorial messages are finished pictures, three 512 x 512 sheets with
// the button icons painted into the sentences. Each message is laid out again
// from pieces of its own text with the player's keys in between.
namespace sotc_caption_prompts
{
    using desktop_input::Control;
    using desktop_input::PromptStyle;
    using sotc_button_prompts::Cell;
    using sotc_button_prompts::Pixel;

    constexpr int kSize = 512, kLineHeight = 17;
    // Room for text inside every message box, which are 64 rows apart.
    constexpr int kLeft = 82, kRight = 428, kBoxPitch = 64, kBoxTop = 10, kBoxHeight = 44;

    enum class Kind : uint8_t { Text, Button, Move, Camera };
    struct Piece
    {
        Kind kind;
        int x0 = 0, x1 = 0, y = 0; // columns of the sheet to keep, and their top row
        Control control{};
        bool glued = false; // no space before this piece
    };
    constexpr Piece text(int x0, int x1, int y, bool glued = false) { return {Kind::Text, x0, x1, y, {}, glued}; }
    constexpr Piece button(Control control, bool glued = false) { return {Kind::Button, 0, 0, 0, control, glued}; }
    // The columns hold the drawn stick and its name, which an Xbox pad keeps.
    constexpr Piece move(int x0, int x1, int y) { return {Kind::Move, x0, x1, y}; }
    constexpr Piece kCamera{Kind::Camera};

    struct Line { int y; std::vector<Piece> pieces; };
    struct Message
    {
        int box;
        std::vector<Line> lines;
        bool keyboardOnly = false; // only names controls that an Xbox pad has too
    };
    struct Sheet { uint64_t pixels; std::vector<Message> messages; };

    inline const std::vector<Sheet> &sheets()
    {
        constexpr auto jump = Control::Jump, attack = Control::Attack, grab = Control::Grab, action = Control::Action;
        static const std::vector<Sheet> all{
            {0xfc29a06d7f69371cull, { // wanda_cap_e_alert_common1
                {0, {{23, {text(188, 228, 23), button(jump), text(250, 312, 23)}}}},
                {1, {{79, {text(112, 154, 79), button(jump), text(176, 396, 79)}}, {96, {text(112, 164, 96)}}}},
                {2, {{142, {text(84, 425, 142)}},
                     {159, {button(Control::Horse), text(110, 116, 159, true), text(118, 398, 159)}}}},
                {3, {{206, {text(98, 243, 206), move(247, 381, 206), text(382, 388, 206, true)}},
                     // "To stop, hold": the verb comes from the next message.
                     {223, {text(98, 154, 223), text(309, 341, 269), button(Control::MoveDown), text(409, 412, 223, true)}}}, true},
                {4, {{270, {text(97, 341, 270), button(jump)}},
                     {287, {text(97, 156, 287), move(160, 294, 287), text(298, 416, 287)}}}},
                {5, {{342, {text(110, 164, 342), button(jump), text(191, 402, 342)}}}},
                {6, {{408, {button(Control::Start), text(134, 374, 418)}}}, true},
                {7, {{471, {text(110, 139, 471), kCamera, text(288, 404, 471)}}}, true},
            }},
            {0xc2b55d3ea219643cull, { // wanda_cap_e_alert_temple1
                {0, {{23, {text(116, 175, 23), button(grab), text(210, 214, 23, true), text(218, 393, 23)}}}},
                {1, {{88, {text(97, 137, 88), button(jump), text(164, 307, 88), button(grab), text(342, 416, 88)}}}},
                {2, {{143, {text(144, 222, 143), button(grab), text(257, 332, 143)}},
                     {160, {text(144, 170, 160), move(172, 308, 160), text(311, 373, 160)}}}},
                {3, {{215, {text(85, 245, 207), button(Control::WeaponLeft), text(85, 113, 224), button(Control::WeaponRight),
                            text(299, 304, 224, true)}}}, true},
                {4, {{271, {text(122, 149, 271), button(Control::Look), text(184, 339, 271)}},
                     {288, {text(122, 155, 288), button(Control::Look), text(191, 390, 288)}}}},
                {5, {{336, {text(108, 378, 336), button(action)}}, {353, {text(108, 385, 353)}}}},
                {6, {{399, {text(84, 259, 399), button(attack), text(284, 422, 399)}},
                     {416, {text(84, 115, 416), button(grab), text(150, 155, 416, true), text(158, 197, 416), button(attack),
                            text(223, 428, 416)}}}},
            }},
            {0x061ef62a20b18b46ull, { // wanda_cap_e_alert_common2
                {0, {{16, {text(90, 420, 16)}},
                     {33, {text(94, 100, 33), button(action, true), text(120, 126, 33, true), text(128, 412, 33)}}}},
                {2, {{143, {text(134, 175, 143), button(grab), text(209, 237, 143), button(jump), text(263, 378, 143)}},
                     {160, {text(134, 281, 160)}}}},
                {3, {{206, {text(110, 311, 206), button(attack)}}, {223, {text(110, 402, 223)}}}},
                {4, {{270, {text(110, 346, 270), button(attack)}}, {287, {text(110, 402, 287)}}}},
                {5, {{334, {text(110, 305, 334), button(action)}}, {351, {text(110, 402, 351)}}}},
                {6, {{398, {text(110, 346, 398), button(action)}}, {415, {text(110, 402, 415)}}}},
            }},
        };
        return all;
    }

    // pause_font3_e, the words under the map. "Right" and "Left" lead to one
    // "Analog Stick" word for both lines, so the second line takes its keys
    // from the empty rows kMapShift above it.
    constexpr uint64_t kMapWords = 0xf3b7c2a2d74d83f9ull;
    constexpr int kMapSheet = 4, kMapSize = 256, kMapShift = 40;
    constexpr Cell kMapRight{83, 225, 33, 15}, kMapLeft{116, 225, 27, 15}, kMapStick{143, 225, 75, 15};

    // 0 when the texture is not one of the sheets, else its number from 1.
    inline int identify(uint64_t pixelHash)
    {
        for (size_t i = 0; i < sheets().size(); ++i)
            if (sheets()[i].pixels == pixelHash)
                return static_cast<int>(i) + 1;
        return pixelHash == kMapWords ? kMapSheet : 0;
    }

    // A small canvas in the format KeyboardAtlas draws on (128 pixels wide).
    struct Badge
    {
        std::vector<uint8_t> pixels = std::vector<uint8_t>(128 * kLineHeight * 4);
        int width = 0;

        void key(int code, bool small)
        {
            const sotc_button_prompts::KeyboardAtlas atlas{pixels.data()};
            const bool drawn = code < 0 || (code >= KEY_RIGHT && code <= KEY_UP);
            const int letters = static_cast<int>(sotc_button_prompts::keyLabel(code).size());
            const int cell = code < 0 ? (code <= -4 ? 17 : 13) : drawn ? 15 : std::max(15, (small ? 4 : 8) * letters + (small ? 3 : 4));
            if (width) width += 2;
            if (width + cell > 128) return;
            atlas.key({width, 1, cell, 15}, code, 128);
            width += cell;
        }

        void camera()
        {
            // The mouse with no button lit.
            const sotc_button_prompts::KeyboardAtlas atlas{pixels.data()};
            atlas.mouse({0, 1, 13, 15}, 0, 128);
            width = 13;
        }

        void xbox(Control control)
        {
            using namespace sotc_button_prompts;
            const KeyboardAtlas atlas{pixels.data()};
            const auto draw = [&](int x, const Glyph &glyph, Pixel color)
            {
                for (int row = 0; row < 11; ++row)
                    for (int column = 0; column < 8; ++column)
                        if (glyph[row * 7 / 11] & (16 >> (column * 5 / 8)))
                            atlas.fill({x + column, 3 + row, 1, 1}, color);
            };
            const Pixel gray{64, 64, 64, 128}, white{254, 254, 254, 128};
            const bool shoulder = control == Control::Grab || control == Control::Look;
            width = shoulder ? 26 : 18;
            atlas.fill({1, 0, width - 2, 17}, gray);
            atlas.fill({0, 1, width, 15}, gray);
            constexpr Glyph l{16, 16, 16, 16, 16, 16, 31}, r{30, 17, 17, 30, 20, 18, 17};
            if (shoulder)
            {
                draw(4, control == Control::Grab ? r : l, white);
                draw(14, kB, white);
            }
            else if (control == Control::Jump) draw(5, kY, {255, 212, 75, 128});
            else if (control == Control::Action) draw(5, kB, {255, 105, 96, 128});
            else if (control == Control::Horse) draw(5, kA, {124, 231, 119, 128});
            else draw(5, kX, {111, 191, 255, 128});
        }
    };

    inline Badge badge(const Piece &piece, const desktop_input::PromptProfile &profile, bool small)
    {
        Badge out;
        if (profile.style == PromptStyle::Xbox)
            out.xbox(piece.control);
        else if (piece.kind == Kind::Button)
            out.key(profile.code(piece.control), small);
        else if (piece.kind == Kind::Camera && profile.mouseCamera)
            out.camera();
        else if (piece.kind == Kind::Camera)
            for (Control c : {Control::CameraLeft, Control::CameraRight, Control::CameraUp, Control::CameraDown})
                out.key(profile.code(c), true);
        else
            for (Control c : {Control::MoveUp, Control::MoveLeft, Control::MoveDown, Control::MoveRight})
                out.key(profile.code(c), small);
        return out;
    }

    inline void applyMapWords(uint8_t *rgba, size_t size, const desktop_input::PromptProfile &profile)
    {
        if (size != kMapSize * kMapSize * 4 || profile.style != PromptStyle::Keyboard)
            return;
        const auto at = [&](int x, int y) { return rgba + (y * kMapSize + x) * 4; };
        for (const Cell &word : {kMapRight, kMapLeft, kMapStick})
            for (int y = word.y; y < word.y + word.height; ++y)
                std::memset(at(word.x, y), 0, word.width * 4);
        for (const bool move : {false, true})
        {
            Badge keys;
            for (const bool small : {false, true})
            {
                keys = {};
                if (move)
                    keys = badge({Kind::Move}, profile, small);
                else
                    for (const Control c : {Control::CameraUp, Control::CameraDown})
                        keys.key(profile.code(c), small);
                if (keys.width < kMapStick.width)
                    break;
            }
            const int width = std::min(keys.width, kMapStick.width - 1); // clear of "="
            for (int y = 0; y < kMapStick.height; ++y)
                std::memcpy(at(kMapStick.x + kMapStick.width - 1 - width, kMapStick.y - (move ? kMapShift : 0) + y),
                            &keys.pixels[(y + 1) * 128 * 4], width * 4);
        }
    }

    // The map's sprites, six vertices each: "Analog Stick" on the line of "Left" shows the moved keys.
    template <typename Vertex>
    void splitMapWords(std::vector<Vertex> &sprites)
    {
        const auto shows = [&](size_t i, const Cell &word)
        {
            float u = 1.0f, v = 1.0f;
            for (size_t k = i; k < i + 6; ++k)
            {
                u = std::min(u, sprites[k].u);
                v = std::min(v, sprites[k].v);
            }
            u *= kMapSize, v *= kMapSize;
            return u >= word.x && u < word.x + word.width && v >= word.y && v < word.y + word.height;
        };
        for (size_t left = 0; left + 6 <= sprites.size(); left += 6)
            if (shows(left, kMapLeft))
                for (size_t i = 0; i + 6 <= sprites.size(); i += 6)
                    if (shows(i, kMapStick) && std::abs(sprites[i].y - sprites[left].y) < 0.01f)
                        for (size_t k = i; k < i + 6; ++k)
                            sprites[k].v -= static_cast<float>(kMapShift) / kMapSize;
    }

    inline void apply(uint8_t *rgba, size_t size, int sheet, const desktop_input::PromptProfile &profile)
    {
        if (sheet == kMapSheet)
            return applyMapWords(rgba, size, profile);
        if (size != kSize * kSize * 4 || sheet < 1 || sheet > static_cast<int>(sheets().size()) ||
            profile.style == PromptStyle::PlayStation)
            return;
        const std::vector<uint8_t> source(rgba, rgba + size);
        const auto from = [&](int x, int y) { return source.data() + (y * kSize + x) * 4; };
        const auto to = [&](int x, int y) { return rgba + (y * kSize + x) * 4; };

        for (const Message &message : sheets()[sheet - 1].messages)
        {
            if (message.keyboardOnly && profile.style == PromptStyle::Xbox)
                continue;
            const int top = message.box * kBoxPitch + kBoxTop;
            const uint8_t *background = from(kLeft, top);
            const auto inked = [&](int x, int y)
            {
                for (int row = 0; row < kLineHeight; ++row)
                    if (std::memcmp(from(x, y + row), background, 4) != 0)
                        return true;
                return false;
            };
            struct Placed { int x, width, y; const uint8_t *pixels; int pitch; };
            struct Row { int y; std::vector<Placed> parts; };
            std::vector<Badge> badges;
            std::vector<Row> rows;
            int width = 0;
            // Short key names if a remapped control does not fit in full.
            for (const bool small : {false, true})
            {
                badges.clear();
                badges.reserve(16);
                rows.clear();
                width = 0;
                for (const Line &line : message.lines)
                {
                    Row row{line.y, {}};
                    int x = 0;
                    for (const Piece &piece : line.pieces)
                    {
                        if (x) x += piece.glued ? 2 : 5;
                        if (piece.kind == Kind::Text || (piece.kind == Kind::Move && profile.style == PromptStyle::Xbox))
                        {
                            int a = piece.x0, b = piece.x1;
                            while (a < b && !inked(a, piece.y)) ++a;
                            while (b > a && !inked(b - 1, piece.y)) --b;
                            row.parts.push_back({x, b - a, line.y, from(a, piece.y), kSize});
                            x += b - a;
                        }
                        else
                        {
                            badges.push_back(badge(piece, profile, small));
                            row.parts.push_back({x, badges.back().width, line.y, badges.back().pixels.data(), 128});
                            x += badges.back().width;
                        }
                    }
                    width = std::max(width, x);
                    rows.push_back(std::move(row));
                }
                if (width <= kRight - kLeft)
                    break;
            }
            if (width > kRight - kLeft)
                continue; // keep the original message rather than cut it

            for (int y = top; y < top + kBoxHeight; ++y)
                for (int x = kLeft; x < kRight; ++x)
                    std::memcpy(to(x, y), background, 4);
            const int left = kLeft + (kRight - kLeft - width) / 2;
            for (const Row &row : rows)
                for (const Placed &part : row.parts)
                    for (int y = 0; y < kLineHeight; ++y)
                        for (int x = 0; x < part.width; ++x)
                        {
                            const uint8_t *pixel = part.pixels + (y * part.pitch + x) * 4;
                            if (pixel[3]) // outside a key's shape
                                std::memcpy(to(left + part.x + x, part.y + y), pixel, 4);
                        }
        }
    }
}
