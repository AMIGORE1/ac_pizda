#pragma once
#include <Windows.h>
#include <vector>


namespace mem
{
	inline uint8_t* ac_base = nullptr;
	inline uint8_t* gl_base = nullptr;

	std::uint8_t* PatternScan(void* module, const char* signature);
	bool Init_Modules();

}