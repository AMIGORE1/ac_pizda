#include "../hooks/mhk.h"


bool hooks::Init() 
{
    if (MH_Initialize() != MH_OK)
        return false;
    if (!Init_Hooks())
        return false;


    MH_EnableHook(MH_ALL_HOOKS);
    return true;
}


bool hooks::Init_Hooks()
{
    if (!mem::Init_Modules()) return false;

    uint8_t* wglAddr = mem::gl_base + offs::func::WglSwapBuffer;
    if (MH_CreateHook(wglAddr, &hWglSwapBuffer, reinterpret_cast<LPVOID*>(&oWglSwapBuffer)) != MH_OK) {
        return false;
    }

    uint8_t* shotAddr = mem::ac_base + offs::func::ShotGun;
    if (MH_CreateHook(shotAddr, &hShotGun, reinterpret_cast<LPVOID*>(&oShotGun)) != MH_OK) {
        return false;
    }

    if (MH_CreateHook((BYTE*)offs::func::RayDamage, &hRayDamageHook, reinterpret_cast<LPVOID*>(&oRayDamage)) != MH_OK) {
        return false;
    }

    return true;
}


void hooks::Release()
{
    MH_DisableHook(MH_ALL_HOOKS);
    MH_Uninitialize();
    ReleaseImGui();
}