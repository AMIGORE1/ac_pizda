#define IMGUI_DEFINE_MATH_OPERATORS

#include "menu.h"


// =============================================================
// HELPERS
// =============================================================

namespace
{
    static float Clamp01(float v)
    {
        return std::clamp(v, 0.0f, 1.0f);
    }

    static float SmoothStep(float v)
    {
        v = Clamp01(v);
        return v * v * (3.0f - 2.0f * v);
    }

    static ImU32 ColorU32(const float color[3], int alpha = 255)
    {
        return IM_COL32(
            static_cast<int>(std::clamp(color[0], 0.0f, 1.0f) * 255.0f),
            static_cast<int>(std::clamp(color[1], 0.0f, 1.0f) * 255.0f),
            static_cast<int>(std::clamp(color[2], 0.0f, 1.0f) * 255.0f),
            alpha
        );
    }

    static void Separator()
    {
        ImDrawList* draw = ImGui::GetWindowDrawList();

        ImVec2 p = ImGui::GetCursorScreenPos();
        float w = ImGui::GetContentRegionAvail().x;

        draw->AddLine(
            ImVec2(p.x, p.y),
            ImVec2(p.x + w, p.y),
            IM_COL32(255, 255, 255, 18),
            1.0f
        );

        ImGui::Dummy(ImVec2(0.0f, 10.0f));
    }

    static void SectionTitle(const char* title, const char* description = nullptr)
    {
        ImGui::TextColored(
            ImVec4(0.68f, 0.72f, 1.0f, 1.0f),
            "%s",
            title
        );

        if (description)
        {
            ImGui::TextDisabled("%s", description);
        }

        ImGui::Spacing();
    }

    static void BeginCard(const char* id, const char* title, const ImVec2& size)
    {
        ImGui::BeginChild(
            id,
            size,
            ImGuiChildFlags_Borders |
            ImGuiChildFlags_AlwaysUseWindowPadding
        );

        ImGui::TextColored(
            ImVec4(0.72f, 0.75f, 0.90f, 1.0f),
            "%s",
            title
        );

        ImGui::Spacing();
    }

    static void EndCard()
    {
        ImGui::EndChild();
    }

    static void DrawColorBar(const char* id, float color[3])
    {
        ImGui::PushID(id);

        const float width = ImGui::GetContentRegionAvail().x;
        const float height = 14.0f;

        ImVec2 pos = ImGui::GetCursorScreenPos();

        ImGui::InvisibleButton(
            "##ColorBar",
            ImVec2(width, height)
        );

        const bool hovered = ImGui::IsItemHovered();
        const bool active = ImGui::IsItemActive();

        if (active)
        {
            float hue =
                (ImGui::GetIO().MousePos.x - pos.x) /
                std::max(width, 1.0f);

            hue = std::clamp(hue, 0.0f, 1.0f);

            float h, s, v;

            ImGui::ColorConvertRGBtoHSV(
                color[0],
                color[1],
                color[2],
                h,
                s,
                v
            );

            if (s < 0.01f)
                s = 1.0f;

            if (v < 0.01f)
                v = 1.0f;

            ImGui::ColorConvertHSVtoRGB(
                hue,
                s,
                v,
                color[0],
                color[1],
                color[2]
            );
        }

        ImDrawList* draw = ImGui::GetWindowDrawList();

        const ImU32 rainbow[] =
        {
            IM_COL32(255, 55, 70, 255),
            IM_COL32(255, 220, 60, 255),
            IM_COL32(60, 255, 100, 255),
            IM_COL32(40, 230, 255, 255),
            IM_COL32(70, 100, 255, 255),
            IM_COL32(220, 60, 255, 255),
            IM_COL32(255, 55, 70, 255)
        };

        const float segment = width / 6.0f;

        for (int i = 0; i < 6; ++i)
        {
            draw->AddRectFilledMultiColor(
                ImVec2(pos.x + segment * i, pos.y),
                ImVec2(pos.x + segment * (i + 1), pos.y + height),
                rainbow[i],
                rainbow[i + 1],
                rainbow[i + 1],
                rainbow[i]
            );
        }

        draw->AddRect(
            pos,
            ImVec2(pos.x + width, pos.y + height),
            hovered
            ? IM_COL32(255, 255, 255, 90)
            : IM_COL32(255, 255, 255, 35),
            5.0f,
            0,
            1.0f
        );

        float h, s, v;

        ImGui::ColorConvertRGBtoHSV(
            color[0],
            color[1],
            color[2],
            h,
            s,
            v
        );

        float markerX = pos.x + h * width;

        draw->AddCircleFilled(
            ImVec2(markerX, pos.y + height * 0.5f),
            active ? 6.5f : 5.5f,
            IM_COL32(245, 245, 250, 255)
        );

        draw->AddCircle(
            ImVec2(markerX, pos.y + height * 0.5f),
            active ? 6.5f : 5.5f,
            IM_COL32(15, 15, 20, 255),
            0,
            1.2f
        );

        ImGui::PopID();
    }

    static void ColorSetting(
        const char* label,
        const char* id,
        float color[3])
    {
        ImGui::TextDisabled("%s", label);
        ImGui::Spacing();

        DrawColorBar(id, color);

        ImGui::Spacing();
    }

    static void StatusDot(bool active)
    {
        ImDrawList* draw = ImGui::GetWindowDrawList();

        ImVec2 p = ImGui::GetCursorScreenPos();

        draw->AddCircleFilled(
            ImVec2(p.x + 5.0f, p.y + 7.0f),
            4.0f,
            active
            ? IM_COL32(110, 230, 160, 255)
            : IM_COL32(90, 90, 105, 255)
        );

        ImGui::Dummy(ImVec2(12.0f, 14.0f));
    }

    static void FeatureStatus(const char* name, bool enabled)
    {
        StatusDot(enabled);

        ImGui::SameLine();

        if (enabled)
        {
            ImGui::Text("%s", name);
        }
        else
        {
            ImGui::TextDisabled("%s", name);
        }
    }
}

// =============================================================
// THEME
// =============================================================

void menu::ApplyTheme(int)
{
    ImGuiStyle& style = ImGui::GetStyle();

    style.WindowPadding = ImVec2(18.0f, 18.0f);
    style.WindowRounding = 14.0f;

    style.ChildRounding = 10.0f;
    style.FrameRounding = 7.0f;
    style.PopupRounding = 8.0f;

    style.FramePadding = ImVec2(10.0f, 7.0f);

    style.ItemSpacing = ImVec2(9.0f, 8.0f);
    style.ItemInnerSpacing = ImVec2(8.0f, 6.0f);

    style.ScrollbarSize = 10.0f;
    style.ScrollbarRounding = 8.0f;

    style.GrabMinSize = 8.0f;
    style.GrabRounding = 8.0f;

    style.TabRounding = 7.0f;

    style.WindowBorderSize = 0.0f;
    style.ChildBorderSize = 1.0f;
    style.FrameBorderSize = 0.0f;

    ImVec4* c = style.Colors;

    c[ImGuiCol_Text] =
        ImVec4(0.91f, 0.92f, 0.96f, 1.0f);

    c[ImGuiCol_TextDisabled] =
        ImVec4(0.48f, 0.50f, 0.57f, 1.0f);

    c[ImGuiCol_WindowBg] =
        ImVec4(0.045f, 0.047f, 0.060f, 1.0f);

    c[ImGuiCol_ChildBg] =
        ImVec4(0.060f, 0.063f, 0.080f, 1.0f);

    c[ImGuiCol_PopupBg] =
        ImVec4(0.055f, 0.058f, 0.072f, 1.0f);

    c[ImGuiCol_Border] =
        ImVec4(0.18f, 0.19f, 0.25f, 0.65f);

    c[ImGuiCol_FrameBg] =
        ImVec4(0.085f, 0.088f, 0.115f, 1.0f);

    c[ImGuiCol_FrameBgHovered] =
        ImVec4(0.115f, 0.120f, 0.155f, 1.0f);

    c[ImGuiCol_FrameBgActive] =
        ImVec4(0.135f, 0.140f, 0.180f, 1.0f);

    c[ImGuiCol_CheckMark] =
        ImVec4(0.56f, 0.62f, 1.0f, 1.0f);

    c[ImGuiCol_SliderGrab] =
        ImVec4(0.48f, 0.55f, 1.0f, 1.0f);

    c[ImGuiCol_SliderGrabActive] =
        ImVec4(0.67f, 0.72f, 1.0f, 1.0f);

    c[ImGuiCol_Button] =
        ImVec4(0.09f, 0.095f, 0.125f, 1.0f);

    c[ImGuiCol_ButtonHovered] =
        ImVec4(0.15f, 0.155f, 0.20f, 1.0f);

    c[ImGuiCol_ButtonActive] =
        ImVec4(0.20f, 0.205f, 0.27f, 1.0f);

    c[ImGuiCol_Header] =
        ImVec4(0.10f, 0.105f, 0.14f, 1.0f);

    c[ImGuiCol_HeaderHovered] =
        ImVec4(0.15f, 0.16f, 0.21f, 1.0f);

    c[ImGuiCol_HeaderActive] =
        ImVec4(0.20f, 0.21f, 0.28f, 1.0f);

    c[ImGuiCol_Tab] =
        ImVec4(0.075f, 0.078f, 0.10f, 1.0f);

    c[ImGuiCol_TabHovered] =
        ImVec4(0.16f, 0.17f, 0.23f, 1.0f);

    c[ImGuiCol_TabActive] =
        ImVec4(0.12f, 0.13f, 0.18f, 1.0f);
}

// =============================================================
// CUSTOM CHECKBOX
// =============================================================

bool menu::CustomCheckbox(
    const char* label,
    bool* value)
{
    ImGuiWindow* window = ImGui::GetCurrentWindow();

    if (window->SkipItems)
        return false;

    ImGuiContext& g = *GImGui;

    const ImGuiStyle& style = g.Style;

    ImGuiID id = window->GetID(label);

    ImVec2 textSize = ImGui::CalcTextSize(label);

    const float width = 38.0f;
    const float height = 20.0f;

    ImVec2 pos = window->DC.CursorPos;

    ImRect box(
        pos,
        ImVec2(pos.x + width, pos.y + height)
    );

    ImRect total = box;

    total.Max.x +=
        style.ItemInnerSpacing.x +
        textSize.x;

    total.Max.y =
        std::max(
            total.Max.y,
            pos.y + textSize.y
        );

    ImGui::ItemSize(total);

    if (!ImGui::ItemAdd(total, id))
        return false;

    bool hovered = false;
    bool held = false;

    bool pressed =
        ImGui::ButtonBehavior(
            total,
            id,
            &hovered,
            &held
        );

    if (pressed)
        *value = !*value;

    ImDrawList* draw = window->DrawList;

    float radius = height * 0.5f;

    ImU32 background =
        *value
        ? (hovered
            ? IM_COL32(105, 115, 210, 255)
            : IM_COL32(82, 92, 180, 255))
        : (hovered
            ? IM_COL32(55, 57, 70, 255)
            : IM_COL32(38, 40, 50, 255));

    draw->AddRectFilled(
        box.Min,
        box.Max,
        background,
        radius
    );

    draw->AddRect(
        box.Min,
        box.Max,
        IM_COL32(255, 255, 255, hovered ? 55 : 20),
        radius,
        0,
        1.0f
    );

    float knobX =
        *value
        ? box.Max.x - radius
        : box.Min.x + radius;

    draw->AddCircleFilled(
        ImVec2(knobX, box.GetCenter().y),
        hovered ? 6.4f : 6.0f,
        IM_COL32(235, 237, 245, 255)
    );

    draw->AddCircle(
        ImVec2(knobX, box.GetCenter().y),
        hovered ? 6.4f : 6.0f,
        IM_COL32(10, 10, 15, 150),
        0,
        1.0f
    );

    ImGui::RenderText(
        ImVec2(
            box.Max.x + style.ItemInnerSpacing.x,
            box.Min.y +
            (box.GetHeight() - textSize.y) * 0.5f
        ),
        label
    );

    return pressed;
}

// =============================================================
// CUSTOM SLIDER
// =============================================================

bool menu::CustomSliderFloat(
    const char* label,
    float* value,
    float minValue,
    float maxValue)
{
    ImGuiWindow* window = ImGui::GetCurrentWindow();

    if (window->SkipItems)
        return false;

    ImGui::PushID(label);

    const float width =
        ImGui::GetContentRegionAvail().x;

    ImGui::TextDisabled("%s", label);

    char valueText[32];

    std::snprintf(
        valueText,
        sizeof(valueText),
        "%.1f",
        *value
    );

    float valueWidth =
        ImGui::CalcTextSize(valueText).x;

    ImGui::SameLine();

    ImGui::SetCursorPosX(
        ImGui::GetCursorPosX() +
        width -
        valueWidth
    );

    ImGui::Text(
        "%s",
        valueText
    );

    ImVec2 pos =
        ImGui::GetCursorScreenPos();

    const float height = 18.0f;

    ImGui::InvisibleButton(
        "##Slider",
        ImVec2(width, height)
    );

    bool hovered =
        ImGui::IsItemHovered();

    bool active =
        ImGui::IsItemActive();

    bool changed = false;

    if (active)
    {
        float mouseX =
            ImGui::GetIO().MousePos.x;

        float t =
            (mouseX - pos.x) /
            std::max(width, 1.0f);

        t = std::clamp(t, 0.0f, 1.0f);

        float newValue =
            minValue +
            t * (maxValue - minValue);

        if (*value != newValue)
        {
            *value = newValue;
            changed = true;
        }
    }

    float t =
        (*value - minValue) /
        std::max(maxValue - minValue, 0.0001f);

    t = std::clamp(t, 0.0f, 1.0f);

    ImDrawList* draw =
        ImGui::GetWindowDrawList();

    float trackY =
        pos.y + height * 0.5f;

    const float trackHeight = 4.0f;

    draw->AddRectFilled(
        ImVec2(
            pos.x,
            trackY - trackHeight * 0.5f
        ),
        ImVec2(
            pos.x + width,
            trackY + trackHeight * 0.5f
        ),
        IM_COL32(35, 37, 48, 255),
        3.0f
    );

    if (t > 0.0f)
    {
        draw->AddRectFilled(
            ImVec2(
                pos.x,
                trackY - trackHeight * 0.5f
            ),
            ImVec2(
                pos.x + width * t,
                trackY + trackHeight * 0.5f
            ),
            IM_COL32(90, 103, 205, 255),
            3.0f
        );
    }

    float knobX =
        pos.x + width * t;

    float knobRadius =
        active
        ? 7.0f
        : hovered
        ? 6.5f
        : 5.5f;

    draw->AddCircleFilled(
        ImVec2(knobX, trackY),
        knobRadius + 2.0f,
        IM_COL32(0, 0, 0, 90)
    );

    draw->AddCircleFilled(
        ImVec2(knobX, trackY),
        knobRadius,
        active
        ? IM_COL32(185, 190, 255, 255)
        : IM_COL32(135, 145, 235, 255)
    );

    ImGui::Dummy(ImVec2(0.0f, 6.0f));

    ImGui::PopID();

    return changed;
}

// =============================================================
// RAINBOW SLIDER
// =============================================================

bool menu::DrawRainbowSlider(
    const char* label,
    float color[3])
{
    ImGuiWindow* window =
        ImGui::GetCurrentWindow();

    if (window->SkipItems)
        return false;

    ImGui::PushID(label);

    const float width =
        ImGui::GetContentRegionAvail().x;

    const float height = 15.0f;

    ImVec2 pos =
        ImGui::GetCursorScreenPos();

    ImGui::InvisibleButton(
        "##Rainbow",
        ImVec2(width, height)
    );

    bool active =
        ImGui::IsItemActive();

    float h, s, v;

    ImGui::ColorConvertRGBtoHSV(
        color[0],
        color[1],
        color[2],
        h,
        s,
        v
    );

    if (active)
    {
        h =
            (ImGui::GetIO().MousePos.x - pos.x) /
            std::max(width, 1.0f);

        h = std::clamp(h, 0.0f, 1.0f);

        if (s < 0.05f)
            s = 1.0f;

        if (v < 0.05f)
            v = 1.0f;

        ImGui::ColorConvertHSVtoRGB(
            h,
            s,
            v,
            color[0],
            color[1],
            color[2]
        );
    }

    ImDrawList* draw =
        window->DrawList;

    const ImU32 colors[] =
    {
        IM_COL32(255, 50, 70, 255),
        IM_COL32(255, 220, 50, 255),
        IM_COL32(60, 255, 100, 255),
        IM_COL32(40, 235, 255, 255),
        IM_COL32(65, 100, 255, 255),
        IM_COL32(220, 60, 255, 255),
        IM_COL32(255, 50, 70, 255)
    };

    float segment =
        width / 6.0f;

    for (int i = 0; i < 6; ++i)
    {
        draw->AddRectFilledMultiColor(
            ImVec2(
                pos.x + segment * i,
                pos.y
            ),
            ImVec2(
                pos.x + segment * (i + 1),
                pos.y + height
            ),
            colors[i],
            colors[i + 1],
            colors[i + 1],
            colors[i]
        );
    }

    float markerX =
        pos.x + h * width;

    draw->AddCircleFilled(
        ImVec2(
            markerX,
            pos.y + height * 0.5f
        ),
        active ? 6.5f : 5.5f,
        IM_COL32(245, 245, 250, 255)
    );

    draw->AddCircle(
        ImVec2(
            markerX,
            pos.y + height * 0.5f
        ),
        active ? 6.5f : 5.5f,
        IM_COL32(15, 15, 20, 255),
        0,
        1.2f
    );

    ImGui::PopID();

    return active;
}

// =============================================================
// OPACITY
// =============================================================

void menu::ApplyMenuOpacity()
{
    ImGui::GetStyle().Alpha =
        std::clamp(
            cfg::VisibleSlider / 100.0f,
            0.05f,
            1.0f
        );
}

// =============================================================
// RENDER MENU
// =============================================================

void menu::RenderMenu()
{
    ImGuiIO& io =
        ImGui::GetIO();

    const float dt =
        std::min(
            io.DeltaTime,
            1.0f / 30.0f
        );

    const float target =
        IsOpen ? 1.0f : 0.0f;

    constexpr float animationSpeed = 9.0f;

    if (OpenAnimation < target)
    {
        OpenAnimation =
            std::min(
                OpenAnimation +
                animationSpeed * dt,
                target
            );
    }
    else if (OpenAnimation > target)
    {
        OpenAnimation =
            std::max(
                OpenAnimation -
                animationSpeed * dt,
                target
            );
    }

    if (OpenAnimation <= 0.0f)
        return;

    const float animation =
        SmoothStep(OpenAnimation);

    constexpr float menuWidth = 760.0f;
    constexpr float menuHeight = 620.0f;

    const float scale =
        0.96f + animation * 0.04f;

    ImVec2 animatedSize(
        menuWidth * scale,
        menuHeight * scale
    );

    ImVec2 pos =
        menu_physics::position;

    pos.x +=
        (menuWidth - animatedSize.x) * 0.5f;

    pos.y +=
        (menuHeight - animatedSize.y) * 0.5f;

    pos.y +=
        (1.0f - animation) * 15.0f;

    // ---------------------------------------------------------
    // DRAG
    // ---------------------------------------------------------

    const ImVec2 mouse =
        io.MousePos;

    const float headerHeight = 58.0f;

    const bool overHeader =
        mouse.x >= pos.x &&
        mouse.x <= pos.x + animatedSize.x &&
        mouse.y >= pos.y &&
        mouse.y <= pos.y + headerHeight;

    if (!menu_physics::dragging &&
        overHeader &&
        ImGui::IsMouseClicked(ImGuiMouseButton_Left))
    {
        menu_physics::dragging = true;

        menu_physics::dragOffset =
        {
            mouse.x - pos.x,
            mouse.y - pos.y
        };

        menu_physics::velocity.x *= 0.25f;
        menu_physics::velocity.y *= 0.25f;
    }

    if (menu_physics::dragging)
    {
        if (ImGui::IsMouseDown(ImGuiMouseButton_Left))
        {
            ImVec2 targetPos =
            {
                mouse.x - menu_physics::dragOffset.x,
                mouse.y - menu_physics::dragOffset.y
            };

            ImVec2 diff =
            {
                targetPos.x - menu_physics::position.x,
                targetPos.y - menu_physics::position.y
            };

            menu_physics::position.x +=
                diff.x * menu_physics::FollowSpeed;

            menu_physics::position.y +=
                diff.y * menu_physics::FollowSpeed;

            ImVec2 newVelocity =
            {
                diff.x * menu_physics::FollowSpeed,
                diff.y * menu_physics::FollowSpeed
            };

            menu_physics::velocity.x =
                menu_physics::velocity.x *
                (1.0f - menu_physics::VelocitySmooth) +
                newVelocity.x *
                menu_physics::VelocitySmooth;

            menu_physics::velocity.y =
                menu_physics::velocity.y *
                (1.0f - menu_physics::VelocitySmooth) +
                newVelocity.y *
                menu_physics::VelocitySmooth;

            menu_physics::velocity.x =
                std::clamp(
                    menu_physics::velocity.x,
                    -menu_physics::MaxVelocity,
                    menu_physics::MaxVelocity
                );

            menu_physics::velocity.y =
                std::clamp(
                    menu_physics::velocity.y,
                    -menu_physics::MaxVelocity,
                    menu_physics::MaxVelocity
                );
        }
        else
        {
            menu_physics::dragging = false;
        }
    }

    if (!menu_physics::dragging)
    {
        menu_physics::position.x +=
            menu_physics::velocity.x;

        menu_physics::position.y +=
            menu_physics::velocity.y;

        menu_physics::velocity.x *=
            menu_physics::InertiaFriction;

        menu_physics::velocity.y *=
            menu_physics::InertiaFriction;

        if (std::fabs(menu_physics::velocity.x) <
            menu_physics::StopVelocity)
        {
            menu_physics::velocity.x = 0.0f;
        }

        if (std::fabs(menu_physics::velocity.y) <
            menu_physics::StopVelocity)
        {
            menu_physics::velocity.y = 0.0f;
        }
    }

    // ---------------------------------------------------------
    // WINDOW
    // ---------------------------------------------------------

    ImGui::SetNextWindowPos(
        pos,
        ImGuiCond_Always
    );

    ImGui::SetNextWindowSize(
        animatedSize,
        ImGuiCond_Always
    );

    ImGuiWindowFlags flags =
        ImGuiWindowFlags_NoTitleBar |
        ImGuiWindowFlags_NoResize |
        ImGuiWindowFlags_NoCollapse;

    float alpha =
        std::clamp(
            cfg::VisibleSlider / 100.0f,
            0.05f,
            1.0f
        ) * animation;

    ImGui::PushStyleVar(
        ImGuiStyleVar_WindowRounding,
        14.0f
    );

    ImGui::PushStyleVar(
        ImGuiStyleVar_ChildRounding,
        10.0f
    );

    ImGui::PushStyleVar(
        ImGuiStyleVar_FrameRounding,
        7.0f
    );

    ImGui::PushStyleVar(
        ImGuiStyleVar_WindowBorderSize,
        0.0f
    );

    ImGui::PushStyleVar(
        ImGuiStyleVar_Alpha,
        alpha
    );

    ImGui::PushStyleColor(
        ImGuiCol_WindowBg,
        ImVec4(
            0.045f,
            0.047f,
            0.060f,
            alpha
        )
    );

    ImGui::PushStyleColor(
        ImGuiCol_ChildBg,
        ImVec4(
            0.060f,
            0.063f,
            0.080f,
            alpha
        )
    );

    ImGui::PushStyleColor(
        ImGuiCol_Border,
        ImVec4(
            0.20f,
            0.21f,
            0.28f,
            alpha * 0.60f
        )
    );

    if (ImGui::Begin(
        "Agyzak",
        &IsOpen,
        flags))
    {
        ImDrawList* draw =
            ImGui::GetWindowDrawList();

        ImVec2 windowPos =
            ImGui::GetWindowPos();

        ImVec2 windowSize =
            ImGui::GetWindowSize();

        // -----------------------------------------------------
        // SHADOW
        // -----------------------------------------------------

        ImDrawList* background =
            ImGui::GetBackgroundDrawList();

        for (int i = 8; i >= 1; --i)
        {
            float spread =
                static_cast<float>(i) * 2.0f;

            background->AddRectFilled(
                ImVec2(
                    windowPos.x - spread,
                    windowPos.y - spread + 8.0f
                ),
                ImVec2(
                    windowPos.x +
                    windowSize.x +
                    spread,
                    windowPos.y +
                    windowSize.y +
                    spread +
                    8.0f
                ),
                IM_COL32(
                    0,
                    0,
                    0,
                    5 + (8 - i) * 2
                ),
                14.0f + spread
            );
        }

        // -----------------------------------------------------
        // BORDER
        // -----------------------------------------------------

        draw->AddRect(
            windowPos,
            ImVec2(
                windowPos.x + windowSize.x,
                windowPos.y + windowSize.y
            ),
            IM_COL32(255, 255, 255, 28),
            14.0f,
            0,
            1.0f
        );

        // -----------------------------------------------------
        // HEADER
        // -----------------------------------------------------

        draw->AddRectFilled(
            windowPos,
            ImVec2(
                windowPos.x + windowSize.x,
                windowPos.y + 58.0f
            ),
            IM_COL32(12, 13, 19, 235),
            14.0f
        );

        draw->AddRectFilled(
            ImVec2(
                windowPos.x,
                windowPos.y + 48.0f
            ),
            ImVec2(
                windowPos.x + windowSize.x,
                windowPos.y + 58.0f
            ),
            IM_COL32(12, 13, 19, 235)
        );

        draw->AddLine(
            ImVec2(
                windowPos.x + 18.0f,
                windowPos.y + 57.0f
            ),
            ImVec2(
                windowPos.x + windowSize.x - 18.0f,
                windowPos.y + 57.0f
            ),
            IM_COL32(255, 255, 255, 20),
            1.0f
        );

        ImGui::SetCursorPos(
            ImVec2(20.0f, 15.0f)
        );

        ImGui::TextColored(
            ImVec4(
                0.62f,
                0.68f,
                1.0f,
                1.0f
            ),
            "AGYZAK"
        );

        ImGui::SameLine();

        ImGui::TextDisabled(
            "  /  INTERNAL"
        );

        ImGui::SetCursorPos(
            ImVec2(
                windowSize.x - 125.0f,
                18.0f
            )
        );

        ImGui::TextDisabled(
            "FPS %.0f",
            io.Framerate
        );

        // -----------------------------------------------------
        // CONTENT
        // -----------------------------------------------------

        ImGui::SetCursorPos(
            ImVec2(18.0f, 72.0f)
        );

        ImGui::BeginChild(
            "##MainContent",
            ImVec2(
                windowSize.x - 36.0f,
                windowSize.y - 90.0f
            ),
            ImGuiChildFlags_None
        );

        // =====================================================
        // TABS
        // =====================================================

        if (ImGui::BeginTabBar(
            "##Tabs",
            ImGuiTabBarFlags_FittingPolicyScroll))
        {
            // =================================================
            // AIM
            // =================================================

            if (ImGui::BeginTabItem("AIM"))
            {
                float width =
                    ImGui::GetContentRegionAvail().x;

                float column =
                    (width - 10.0f) * 0.5f;

                BeginCard(
                    "##AimMain",
                    "TARGETING",
                    ImVec2(column, 360.0f)
                );

                CustomCheckbox(
                    "Aimbot",
                    &cfg::AimBot
                );

                CustomCheckbox(
                    "Silent Aim",
                    &cfg::SilentAim
                );

                CustomCheckbox(
                    "Trigger Bot",
                    &cfg::TriggerBot
                );

                CustomCheckbox(
                    "Recoil Control",
                    &cfg::RecoilControl
                );

                Separator();

                SectionTitle(
                    "FILTERS"
                );

                CustomCheckbox(
                    "Team Check",
                    &cfg::TeamCheck
                );

                CustomCheckbox(
                    "Visible Check",
                    &cfg::VisibleCheckAim
                );

                EndCard();

                ImGui::SameLine();

                BeginCard(
                    "##AimSettings",
                    "AIM SETTINGS",
                    ImVec2(column, 360.0f)
                );

                CustomCheckbox(
                    "Show FOV",
                    &cfg::ShowFov
                );

                ImGui::Spacing();

                CustomSliderFloat(
                    "FOV Radius",
                    &cfg::FovRadius,
                    20.0f,
                    350.0f
                );

                CustomSliderFloat(
                    "Aim Smooth",
                    &cfg::AimSmooth,
                    1.0f,
                    15.0f
                );

                ImGui::TextDisabled(
                    "TARGET BONE"
                );

                static const char* bones[] =
                {
                    "Head",
                    "Neck",
                    "Chest"
                };

                ImGui::SetNextItemWidth(-1.0f);

                ImGui::Combo(
                    "##AimBone",
                    &cfg::AimBone,
                    bones,
                    IM_ARRAYSIZE(bones)
                );

                ImGui::Spacing();

                if (cfg::TriggerBot)
                {
                    CustomSliderFloat(
                        "Trigger Delay",
                        &cfg::TriggerDelay,
                        0.0f,
                        150.0f
                    );
                }

                EndCard();

                ImGui::Spacing();

                BeginCard(
                    "##AimStatus",
                    "STATUS",
                    ImVec2(-1.0f, 120.0f)
                );

                FeatureStatus(
                    "Aimbot",
                    cfg::AimBot
                );

                ImGui::SameLine(180.0f);

                FeatureStatus(
                    "Silent Aim",
                    cfg::SilentAim
                );

                ImGui::SameLine(360.0f);

                FeatureStatus(
                    "Trigger",
                    cfg::TriggerBot
                );

                FeatureStatus(
                    "Recoil Control",
                    cfg::RecoilControl
                );

                ImGui::SameLine(180.0f);

                FeatureStatus(
                    "FOV",
                    cfg::ShowFov
                );

                EndCard();

                ImGui::EndTabItem();
            }

            // =================================================
            // VISUAL
            // =================================================

            if (ImGui::BeginTabItem("VISUAL"))
            {
                float width =
                    ImGui::GetContentRegionAvail().x;

                float column =
                    (width - 10.0f) * 0.5f;

                // -------------------------------------------------
                // ESP
                // -------------------------------------------------

                BeginCard(
                    "##VisualESP",
                    "ESP ELEMENTS",
                    ImVec2(column, 225.0f)
                );

                CustomCheckbox(
                    "Box ESP",
                    &cfg::BoxEsp
                );

                if (cfg::BoxEsp)
                {
                    ImGui::Indent(10.0f);

                    ColorSetting(
                        "Box Color",
                        "##BoxColor",
                        cfg::BoxColor
                    );

                    CustomSliderFloat(
                        "Box Thickness",
                        &cfg::BoxThickness,
                        1.0f,
                        5.0f
                    );

                    ImGui::Unindent(10.0f);
                }

                CustomCheckbox(
                    "Corner Box",
                    &cfg::CornerBox
                );

                CustomCheckbox(
                    "Fill Box",
                    &cfg::FillBox
                );

                if (cfg::FillBox)
                {
                    ImGui::Indent(10.0f);

                    ColorSetting(
                        "Fill Color",
                        "##FillColor",
                        cfg::FillColor
                    );

                    ImGui::Unindent(10.0f);
                }

                CustomCheckbox(
                    "Health Bar",
                    &cfg::HpEsp
                );

                CustomCheckbox(
                    "Skeleton",
                    &cfg::SkeletonEsp
                );

                if (cfg::SkeletonEsp)
                {
                    ImGui::Indent(10.0f);

                    ColorSetting(
                        "Skeleton Color",
                        "##SkeletonColor",
                        cfg::SkeletonColor
                    );

                    CustomSliderFloat(
                        "Skeleton Thickness",
                        &cfg::SkeletonThickness,
                        1.0f,
                        5.0f
                    );

                    ImGui::Unindent(10.0f);
                }

                CustomCheckbox(
                    "Head Dot",
                    &cfg::HeadDot
                );

                EndCard();

                ImGui::SameLine();

                // -------------------------------------------------
                // PLAYER INFO
                // -------------------------------------------------

                BeginCard(
                    "##VisualInfo",
                    "PLAYER INFO",
                    ImVec2(column, 225.0f)
                );

                CustomCheckbox(
                    "Name ESP",
                    &cfg::NameEsp
                );

                if (cfg::NameEsp)
                {
                    ImGui::Indent(10.0f);

                    ColorSetting(
                        "Name Color",
                        "##NameColor",
                        cfg::NameColor
                    );

                    ImGui::Unindent(10.0f);
                }

                CustomCheckbox(
                    "Distance ESP",
                    &cfg::DistanceEsp
                );

                if (cfg::DistanceEsp)
                {
                    ImGui::Indent(10.0f);

                    ColorSetting(
                        "Distance Color",
                        "##DistanceColor",
                        cfg::DistanceColor
                    );

                    ImGui::Unindent(10.0f);
                }

                CustomCheckbox(
                    "Weapon ESP",
                    &cfg::WeaponEsp
                );

                Separator();

                SectionTitle(
                    "LINES"
                );

                CustomCheckbox(
                    "Snaplines",
                    &cfg::LinesEsp
                );

                if (cfg::LinesEsp)
                {
                    ImGui::Indent(10.0f);

                    ColorSetting(
                        "Line Color",
                        "##LineColor",
                        cfg::LinesColor
                    );

                    CustomSliderFloat(
                        "Line Thickness",
                        &cfg::LineThickness,
                        1.0f,
                        5.0f
                    );

                    ImGui::Unindent(10.0f);
                }

                EndCard();

                ImGui::Spacing();

                // -------------------------------------------------
                // FILTERS
                // -------------------------------------------------

                BeginCard(
                    "##VisualFilters",
                    "FILTERS & GLOW",
                    ImVec2(column, 250.0f)
                );

                CustomCheckbox(
                    "Team Check",
                    &cfg::TeamCheckVisual
                );

                CustomCheckbox(
                    "Visible Check",
                    &cfg::VisibleCheck
                );

                Separator();

                CustomCheckbox(
                    "Glow ESP",
                    &cfg::GlowEsp
                );

                if (cfg::GlowEsp)
                {
                    ImGui::Indent(10.0f);

                    ColorSetting(
                        "Glow Color",
                        "##GlowColor",
                        cfg::GlowColor
                    );

                    CustomSliderFloat(
                        "Glow Strength",
                        &cfg::GlowStrength,
                        0.0f,
                        5.0f
                    );

                    ImGui::Unindent(10.0f);
                }

                EndCard();

                ImGui::SameLine();

                BeginCard(
                    "##VisualDistance",
                    "DISTANCE",
                    ImVec2(column, 250.0f)
                );

                CustomSliderFloat(
                    "Max Distance",
                    &cfg::MaxDistance,
                    50.0f,
                    1000.0f
                );

                ImGui::Spacing();
                ImGui::Spacing();

                ImGui::TextDisabled(
                    "ACTIVE FEATURES"
                );

                ImGui::Spacing();

                FeatureStatus(
                    "Box",
                    cfg::BoxEsp
                );

                FeatureStatus(
                    "Skeleton",
                    cfg::SkeletonEsp
                );

                FeatureStatus(
                    "Glow",
                    cfg::GlowEsp
                );

                EndCard();

                ImGui::EndTabItem();
            }

            // =================================================
            // MOVEMENT
            // =================================================

            if (ImGui::BeginTabItem("MOVEMENT"))
            {
                float width =
                    ImGui::GetContentRegionAvail().x;

                float column =
                    (width - 10.0f) * 0.5f;

                BeginCard(
                    "##MovementFeatures",
                    "MOVEMENT",
                    ImVec2(column, 450.0f)
                );

                CustomCheckbox(
                    "NoClip",
                    &cfg::NoClip
                );

                CustomCheckbox(
                    "Speed Hack",
                    &cfg::SpeedHack
                );

                if (cfg::SpeedHack)
                {
                    ImGui::Indent(10.0f);

                    CustomSliderFloat(
                        "Speed Multiplier",
                        &cfg::SpeedMultiplier,
                        0.5f,
                        5.0f
                    );

                    ImGui::Unindent(10.0f);
                }

                CustomCheckbox(
                    "Bunny Hop",
                    &cfg::BunnyHop
                );

                CustomCheckbox(
                    "Auto Strafe",
                    &cfg::AutoStrafe
                );

                CustomCheckbox(
                    "Fast Stop",
                    &cfg::FastStop
                );

                CustomCheckbox(
                    "Infinite Stamina",
                    &cfg::InfiniteStamina
                );

                Separator();

                CustomSliderFloat(
                    "Air Control",
                    &cfg::AirControl,
                    0.0f,
                    200.0f
                );

                EndCard();

                ImGui::SameLine();

                BeginCard(
                    "##MovementStatus",
                    "STATUS",
                    ImVec2(column, 450.0f)
                );

                FeatureStatus(
                    "NoClip",
                    cfg::NoClip
                );

                FeatureStatus(
                    "Speed Hack",
                    cfg::SpeedHack
                );

                FeatureStatus(
                    "Bunny Hop",
                    cfg::BunnyHop
                );

                FeatureStatus(
                    "Auto Strafe",
                    cfg::AutoStrafe
                );

                FeatureStatus(
                    "Fast Stop",
                    cfg::FastStop
                );

                FeatureStatus(
                    "Infinite Stamina",
                    cfg::InfiniteStamina
                );

                Separator();

                ImGui::TextDisabled(
                    "SPEED MULTIPLIER"
                );

                ImGui::Text(
                    "%.2fx",
                    cfg::SpeedMultiplier
                );

                ImGui::TextDisabled(
                    "AIR CONTROL"
                );

                ImGui::Text(
                    "%.0f%%",
                    cfg::AirControl
                );

                EndCard();

                ImGui::EndTabItem();
            }

            // =================================================
            // MISC
            // =================================================

            if (ImGui::BeginTabItem("MISC"))
            {
                float width =
                    ImGui::GetContentRegionAvail().x;

                float column =
                    (width - 10.0f) * 0.5f;

                BeginCard(
                    "##MiscGameplay",
                    "GAMEPLAY",
                    ImVec2(column, 430.0f)
                );

                CustomCheckbox(
                    "Infinite Ammo",
                    &cfg::InfAmmo
                );

                CustomCheckbox(
                    "No Recoil",
                    &cfg::NoRecoil
                );

                CustomCheckbox(
                    "No Spread",
                    &cfg::NoSpread
                );

                Separator();

                SectionTitle(
                    "OVERLAY"
                );

                CustomCheckbox(
                    "Crosshair",
                    &cfg::Crosshair
                );

                CustomCheckbox(
                    "Watermark",
                    &cfg::Watermark
                );

                CustomCheckbox(
                    "FPS Counter",
                    &cfg::FpsCounter
                );

                CustomCheckbox(
                    "Stream Proof",
                    &cfg::StreamProof
                );

                EndCard();

                ImGui::SameLine();

                BeginCard(
                    "##MiscStatus",
                    "ACTIVE",
                    ImVec2(column, 430.0f)
                );

                FeatureStatus(
                    "Infinite Ammo",
                    cfg::InfAmmo
                );

                FeatureStatus(
                    "No Recoil",
                    cfg::NoRecoil
                );

                FeatureStatus(
                    "No Spread",
                    cfg::NoSpread
                );

                Separator();

                FeatureStatus(
                    "Crosshair",
                    cfg::Crosshair
                );

                FeatureStatus(
                    "Watermark",
                    cfg::Watermark
                );

                FeatureStatus(
                    "FPS Counter",
                    cfg::FpsCounter
                );

                FeatureStatus(
                    "Stream Proof",
                    cfg::StreamProof
                );


                EndCard();

                ImGui::EndTabItem();
            }

            // =================================================
            // SETTINGS
            // =================================================

            if (ImGui::BeginTabItem("SETTINGS"))
            {
                BeginCard(
                    "##SettingsGeneral",
                    "MENU",
                    ImVec2(-1.0f, 300.0f)
                );

                CustomCheckbox(
                    "Menu Visible",
                    &cfg::Visible
                );

                ImGui::Spacing();

                CustomSliderFloat(
                    "Menu Opacity",
                    &cfg::VisibleSlider,
                    5.0f,
                    100.0f
                );

                Separator();

                ImGui::TextDisabled(
                    "CURRENT STATE"
                );

                ImGui::Spacing();

                ImGui::Text(
                    "Menu: %s",
                    IsOpen
                    ? "OPEN"
                    : "CLOSED"
                );

                ImGui::Text(
                    "Opacity: %.0f%%",
                    cfg::VisibleSlider
                );

                EndCard();

                ImGui::Spacing();


                BeginCard(
                    "##SettingsInfo",
                    "CONFIG OVERVIEW",
                    ImVec2(-1.0f, 230.0f)
                );

                static const char* themeNames[] = { "Nordic Frost", "Clean Dark", "Emerald", "Gruvbox Dark", "Ocean Depth", "Monokai Pro" };
                if (ImGui::Combo("##ThemeSelector", &CurrentTheme, themeNames, IM_ARRAYSIZE(themeNames))) {
                    ApplyTheme(CurrentTheme);
                }

                ImGui::TextDisabled(
                    "AIM"
                );

                ImGui::Text(
                    "%s",
                    cfg::AimBot
                    ? "Aimbot enabled"
                    : "Aimbot disabled"
                );

                ImGui::Spacing();

                ImGui::TextDisabled(
                    "VISUAL"
                );

                ImGui::Text(
                    "%s",
                    cfg::BoxEsp ||
                    cfg::SkeletonEsp ||
                    cfg::GlowEsp
                    ? "Visual features active"
                    : "No visual features active"
                );

                ImGui::Spacing();

                ImGui::TextDisabled(
                    "MOVEMENT"
                );

                ImGui::Text(
                    "%s",
                    cfg::NoClip ||
                    cfg::SpeedHack ||
                    cfg::BunnyHop
                    ? "Movement features active"
                    : "No movement features active"
                );

                EndCard();

                ImGui::EndTabItem();
            }

            ImGui::EndTabBar();
        }

        ImGui::EndChild();
    }

    ImGui::End();

    ImGui::PopStyleColor(3);
    ImGui::PopStyleVar(5);
}