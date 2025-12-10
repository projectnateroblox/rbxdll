#pragma once
#include <Windows.h>
#include <string>
#include <memory>

#include "offsets.h"

class scheduler_class {
public:
	static uintptr_t get_dm();
	static uintptr_t get_sc(uintptr_t dm);
	static lua_State* get_rbx_state(uintptr_t sc);
};

inline auto scheduler = std::make_unique<scheduler_class>();