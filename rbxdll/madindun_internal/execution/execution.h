#pragma once
#include <Windows.h>
#include <string>
#include <memory>

#include <lua.h>
#include <lualib.h>
#include <lapi.h>
#include <lstate.h>
#include <lobject.h>

#include "Luau/BytecodeBuilder.h"
#include "Luau/BytecodeUtils.h"
#include "Luau/Compiler.h"

#include "offsets.h"

class bytecode_encoder_class : public Luau::BytecodeEncoder {
	inline void encode(uint32_t* data, size_t count) override {
		for (auto i = 0; i < count;) {
			uint8_t opcode = LUAU_INSN_OP(data[i]);
			const auto opcode_table = reinterpret_cast<BYTE*>(offsets::opcode_table_ptr);
			uint8_t last_opcode = opcode * 227;
			last_opcode = opcode_table[last_opcode];

			data[i] = (last_opcode) | (data[i] & ~0xFF);
			i += Luau::getOpLength(static_cast<LuauOpcode>(opcode));
		}
	}
};

inline uintptr_t max_capabilties = 0xFFFFFFFFFFFFFFFF;

class execution_class {
public:
	static void set_proto_capabilties(Proto* p, uintptr_t* capabilities);
	static void set_thread_capabilities(lua_State* L, int identity, uintptr_t capabilities);

	static std::string compile_script(lua_State* L, const char* script_source);
	static void execute_script(lua_State* L, const char* script_source);
};

inline auto execution = std::make_unique<execution_class>();