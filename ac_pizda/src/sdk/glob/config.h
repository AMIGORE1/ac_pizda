#pragma once

namespace cfg
{
    //=========================================================
    // AIM
    //=========================================================

    inline bool AimBot = false;
    inline bool SilentAim = false;
    inline bool TriggerBot = false;
    inline bool RecoilControl = false;

    inline bool TeamCheck = false;
    inline bool VisibleCheckAim = false;
    inline bool ShowFov = false;

    inline float FovRadius = 120.f;
    inline float AimSmooth = 4.f;
    inline float TriggerDelay = 30.f;

    inline int AimBone = 0;          // 0 Head | 1 Neck | 2 Chest

    //=========================================================
    // VISUAL
    //=========================================================

    inline bool BoxEsp = false;
    inline bool FillBox = false;
    inline bool HpEsp = false;
    inline bool SkeletonEsp = false;

    inline bool NameEsp = false;
    inline bool DistanceEsp = false;
    inline bool WeaponEsp = false;

    inline bool LinesEsp = false;
    inline bool CornerBox = false;
    inline bool HeadDot = false;
    inline bool GlowEsp = false;

    inline bool TeamCheckVisual = false;
    inline bool VisibleCheck = false;

    //=========================================================
    // COLORS
    //=========================================================

    inline float BoxColor[3] = { 1.f,1.f,1.f };
    inline float FillColor[3] = { 1.f,1.f,1.f };
    inline float SkeletonColor[3] = { 1.f,1.f,1.f };
    inline float NameColor[3] = { 1.f,1.f,1.f };
    inline float DistanceColor[3] = { 1.f,1.f,1.f };
    inline float LinesColor[3] = { 1.f,1.f,1.f };
    inline float HeadDotColor[3] = { 1.0f, 1.0f, 1.0f };
    inline float GlowColor[3] = { 0.35f,0.45f,1.f };

    //=========================================================
    // VISUAL SETTINGS
    //=========================================================

    inline float BoxThickness = 1.f;
    inline float SkeletonThickness = 1.f;
    inline float LineThickness = 1.f;

    inline float GlowStrength = 1.f;
    inline float MaxDistance = 500.f;

    //=========================================================
    // MOVEMENT
    //=========================================================

    inline bool NoClip = false;
    inline bool SpeedHack = false;
    inline bool BunnyHop = false;
    inline bool AutoStrafe = false;
    inline bool FastStop = false;
    inline bool InfiniteStamina = false;

    inline float SpeedMultiplier = 1.5f;
    inline float AirControl = 100.f;

    //=========================================================
    // MISC
    //=========================================================

    inline bool InfAmmo = false;
    inline bool NoRecoil = false;
    inline bool NoSpread = false;

    inline bool Crosshair = false;
    inline bool Watermark = true;
    inline bool FpsCounter = true;
    inline bool StreamProof = false;

    //=========================================================
    // MENU
    //=========================================================

    inline bool Visible = false;
    inline float VisibleSlider = 100.f;
}