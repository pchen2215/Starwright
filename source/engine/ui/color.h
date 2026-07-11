#pragma once

#include <SDL3/SDL.h>
#include <imgui.h>
#include <imgui_impl_sdl3.h>
#include <imgui_impl_sdlrenderer3.h>

namespace ui {

    struct rgba {
        u8 r = 0;
        u8 g = 0;
        u8 b = 0;
        u8 a = 0;
    };

    constexpr ImVec4 to_imcol(u8 r, u8 g, u8 b, u8 a) {
        return { r / 255.f, g / 255.f, b / 255.f, a / 255.f };
    }

    constexpr ImVec4 to_imcol(rgba col) {
        const auto [r, g, b, a] = col;
        return to_imcol(r, g, b, a);
    }

    constexpr ImU32 to_imcol32(u8 r, u8 g, u8 b, u8 a) {
        return IM_COL32(r, g, b, a);
    }

    constexpr ImU32 to_imcol32(rgba col) {
        const auto [r, g, b, a] = col;
        return to_imcol32(r, g, b, a);
    }

}
