#include "gm.h"


bool __fastcall hShotGun(DWORD* _this, void* edx, Vector3* targetPos)
{
    uintptr_t weaponData = *reinterpret_cast<uintptr_t*>((uintptr_t)_this + 0x10);
    *reinterpret_cast<int*>(weaponData + 0x48) = 0;

    return oShotGun(_this, edx, targetPos);
}

int __fastcall hRayDamageHook(Vector3* from, Vector3* to, int d)
{
    if (cfg::SilentAim && aim::HasTarget)
    {
        *to = aim::NearEnemy;
    }
    return oRayDamage(from, to, d);
}