#pragma once
#include <Windows.h>

inline auto rbx_base = reinterpret_cast<uintptr_t>(GetModuleHandleA("RobloxPlayerBeta.exe"));

struct lua_State;

namespace offsets {
	// updated for version: (@version-e380c8edc8f6477c)

	// internal functions and pointers
	const uintptr_t print = (rbx_base + 0x17C5040);

	const uintptr_t luah_dummynode = (rbx_base + 0x55EC588);
	const uintptr_t luao_nilobj = (rbx_base + 0x55ECE58);
	const uintptr_t luau_execute = (rbx_base + 0x3972CB0);

	const uintptr_t luad_throw = (rbx_base + 0x396B750);

	const uintptr_t get_global_state_for_instance = (rbx_base + 0xD77710);

	const uintptr_t opcode_table_ptr = (rbx_base + 0x5ab1700);

	// roblox datamodel
	const uintptr_t fakedm_pointer = (rbx_base + 0x7D02458);
	constexpr uintptr_t fakedm_to_real = 0x1C0;

	constexpr uintptr_t children = 0x70;

	constexpr uintptr_t script_context = 0x3F0;
	constexpr uintptr_t obf_state = 0x288;

	constexpr uintptr_t require_lock = 0x920;

	namespace rbx_userdata {
		constexpr uintptr_t capabilities = 0x58;
		constexpr uintptr_t identity = 0x68;
	}
}

namespace rbx {
	inline auto print = (int(__fastcall*)(int, const char*, ...))(offsets::print);
	inline auto luau_execute = (void(__fastcall*)(lua_State*))(offsets::luau_execute);
	inline auto luad_throw = (void(__fastcall*)(lua_State*, int))(offsets::luad_throw);	
	inline auto get_global_state_for_instance = (uintptr_t*(__fastcall*)(uintptr_t, uintptr_t*, uintptr_t*))(offsets::get_global_state_for_instance);
}
