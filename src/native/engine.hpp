// SPDX-License-Identifier: GPL-3.0-or-later
// Decoration geometry extracted unchanged from LUVAREK 0.1.4-44 wm/engine.hpp.
#pragma once
#include <algorithm>
#include <array>
#include <cstdint>
#include <string>
#include <vector>
namespace luvarek { struct Engine {
    struct Decoration
    {
        int width;
        bool active, maximized;
        int hover, pressed;
        std::string caption;
        uint32_t background, foreground, outline;
        int height = 36;
        int radius = 0;
        int borderWidth = 2;
        // dev27: buttons on the left (close outermost), from a global theme or Config.
        bool buttonsLeft = false;
        // 0.1.4-44: the decoration's button slot width, the gap between the frame edge and
        // the outermost button, the slot of each button (rank[i], 0 = outermost) and the
        // accent colour for decorations that use it. Defaults are the built-in look.
        int slot = 32, margin = 0;
        std::array<uint8_t, 3> rank{0, 1, 2};
        uint32_t accent = 0x1e9ab0;
        int buttonWidth() const
        {
            return std::max(0, std::min(slot, (width - 2 * margin) / 3));
        }
        int buttonCenter(int i) const
        {
            const int bw = buttonWidth(), k = rank[size_t(i)];
            return buttonsLeft ? margin + k * bw + bw / 2 : width - margin - (k + 1) * bw + bw / 2;
        }
        // The button under x (title bar coordinates), or -1. Painting and clicking share it.
        int buttonAt(int x) const
        {
            const int bw = buttonWidth();
            if (bw <= 0)
                return -1;
            const int from = buttonsLeft ? x - margin : width - 1 - margin - x;
            if (from < 0 || from >= 3 * bw)
                return -1;
            const int k = from / bw;
            for (int i = 0; i < 3; ++i)
                if (rank[size_t(i)] == k)
                    return i;
            return -1;
        }
        // Space the buttons take on their side, margin included.
        int buttonArea() const
        {
            return margin + 3 * buttonWidth();
        }
    };
}; }
