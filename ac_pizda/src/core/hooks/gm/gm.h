#pragma once
#include <Windows.h>
#include "../../../sdk/math/math.h"
#include "../../../sdk/glob/struct.h"
#include "../../../sdk/glob/offsets.h"
#include "../../func/aim.h"
#include "../../../sdk/glob/config.h"
#include "../wgl/wgl.h"

typedef bool(__fastcall* tShotGun)(DWORD* _this, void* edx, Vector3* a2);
inline tShotGun oShotGun = nullptr;
bool __fastcall hShotGun(DWORD* _this, void* edx, Vector3* a2);

typedef int(__fastcall* RayDamage)(Vector3* from, Vector3* to, int dt);
inline RayDamage oRayDamage = nullptr;
int __fastcall hRayDamageHook(Vector3* from, Vector3* to, int d);