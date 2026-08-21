#pragma once
#include "../../../ext/minhook/include/MinHook.h"
#include "../../sdk/glob/offsets.h"
#include "../../sdk/mem/mem.h"
#include "wgl/wgl.h"
#include "gm/gm.h"


namespace hooks
{
	bool Init();
	void Release();
	bool Init_Hooks();
}
