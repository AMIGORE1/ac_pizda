#pragma once

#include <algorithm>
#include <cmath>
#include <cstdio>
#include "../../../ext/imgui/imgui.h"
#include "../../../ext/imgui/imgui_internal.h"
#include "../../sdk/glob/config.h"

//=========================================================
// THEMES
//=========================================================

enum VisualTheme
{
    THEME_NORD = 0,
    THEME_MINIMAL_DARK,
    THEME_EMERALD,
    THEME_GRUVBOX,
    THEME_OCEAN,
    THEME_MONOKAI
};

//=========================================================
// MENU PHYSICS
//=========================================================

namespace menu_physics
{
    inline ImVec2 position{ 220.f,180.f };
    inline ImVec2 velocity{ 0.f,0.f };
    inline ImVec2 dragOffset{ 0.f,0.f };

    inline bool dragging = false;

    constexpr float FollowSpeed = 0.16f;
    constexpr float VelocitySmooth = 0.20f;
    constexpr float InertiaFriction = 0.90f;

    constexpr float MaxVelocity = 35.f;
    constexpr float StopVelocity = 0.04f;
    constexpr float ParallaxStrength = 4.f;
}

//=========================================================
// MENU
//=========================================================

namespace menu
{
    inline bool IsOpen = true;
    inline int CurrentTheme = THEME_MINIMAL_DARK;
    inline float OpenAnimation = 0.f;

    void RenderMenu();

    void ApplyTheme(int theme);
    void ApplyMenuOpacity();

    // widgets
    bool CustomCheckbox(
        const char* label,
        bool* value
    );

    bool CustomSliderFloat(
        const char* label,
        float* value,
        float min,
        float max
    );

    bool DrawRainbowSlider(
        const char* id,
        float color[3]
    );
}