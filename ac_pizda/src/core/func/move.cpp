#include "move.h"

void move::Update()
{
    uintptr_t localPlayerPtr = *reinterpret_cast<uintptr_t*>(mem::ac_base + offs::LocalPlayer);
    if (!localPlayerPtr)
        return;

    Entity* LocalPlayer = reinterpret_cast<Entity*>(localPlayerPtr);
    if (!LocalPlayer)
        return;

    Noclip(LocalPlayer);
    SpeedHack(LocalPlayer);
}

void move::Noclip(Entity* localPlayer)
{

    if (localPlayer->IsAlive)
        return;
    if (localPlayer->PlayerHealth <= 0 || localPlayer->PlayerHealth > 100)
        return;

    static bool wasActive = false;
    const int DEFAULT_PHYS_STATE = 0;
    const int NOCLIP_PHYS_STATE = 4;

    bool isHotkeyDown = (GetAsyncKeyState(VK_LCONTROL) & 0x8000) != 0;

    if (cfg::NoClip && isHotkeyDown)
    {
        localPlayer->NoClip = NOCLIP_PHYS_STATE;
        wasActive = true;
    }

    else if (wasActive)
    {
        localPlayer->NoClip = DEFAULT_PHYS_STATE;
        wasActive = false;
    }
}

void move::SpeedHack(Entity* localPlayer)
{
    if (localPlayer->IsAlive)
        return;
    if (localPlayer->PlayerHealth <= 0 || localPlayer->PlayerHealth > 100)
        return;

    static bool wasActive = false;
    const int DEFAULT_PHYS_STATE = 0;
    const int SPEED_PHYS_STATE = 2;

    bool isHotkeyDown = (GetAsyncKeyState('C') & 0x8000) != 0;

    if (cfg::SpeedHack && isHotkeyDown)
    {
        localPlayer->SpeedHacks = SPEED_PHYS_STATE;
        wasActive = true;
    }

    else if (wasActive)
    {
        localPlayer->SpeedHacks = DEFAULT_PHYS_STATE;
        wasActive = false;
    }
}
