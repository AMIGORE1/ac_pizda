#pragma once
#include <cstdio>

namespace offs
{
	const uintptr_t LocalPlayer   = 0x17E0A8;
	const uintptr_t EntityList    = 0x18AC04;
	const uintptr_t NumOfPlayers  = 0x18AC0C;
	const uintptr_t ViewMatrix    = 0x57DFD0;

	namespace func
	{
		const uintptr_t WglSwapBuffer = 0x407D0;
		const uintptr_t ShotGun       = 0xC7200;
		const uintptr_t GunAttack     = 0x004C7140;
		const uintptr_t RayDamage     = 0x004C9510;
	}
}