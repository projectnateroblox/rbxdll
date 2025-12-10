#include "execution/execution.h"

void execution_class::set_proto_capabilties(Proto* p, uintptr_t* capabilities) {
	if (!p) return;
	p->userdata = capabilities;
	for (int i = 0; i < p->sizep; ++i) {
		set_proto_capabilties(p->p[i], capabilities);
	}
}

void execution_class::set_thread_capabilities(lua_State* L, int identity, uintptr_t capabilities) {
	if (!L || !L->userdata) return;

	uintptr_t* userdata = reinterpret_cast<uintptr_t*>(L->userdata);
	*reinterpret_cast<uintptr_t*>(reinterpret_cast<uintptr_t>(userdata) + offsets::rbx_userdata::capabilities) = capabilities;
	*reinterpret_cast<int*>(reinterpret_cast<uintptr_t>(userdata) + offsets::rbx_userdata::identity) = identity;
}

std::string execution_class::compile_script(lua_State* L, const char* script_source) {
	auto bytecode_encoder = bytecode_encoder_class();

	static const char* mutable_globals[] = { "Game", "Workspace", "game", "plugin", "script", "shared", "workspace", "_G", "_ENV", nullptr };

	Luau::CompileOptions Options;
	Options.debugLevel = 1;
	Options.optimizationLevel = 1;
	Options.mutableGlobals = mutable_globals;
	Options.vectorLib = "Vector3";
	Options.vectorCtor = "new";
	Options.vectorType = "Vector3";

	const auto luau_bytecode = Luau::compile(script_source, Options, {}, &bytecode_encoder);

	return luau_bytecode;
}

void execution_class::execute_script(lua_State* L, const char* script_source) {
	if (!script_source) { return;}

	const auto luau_bytecode = compile_script(L, script_source);

	if (luau_bytecode.empty()) { return; }

	lua_settop(L, 0);
	
	lua_State* execution_state = lua_newthread(L);
	set_thread_capabilities(execution_state, 8, max_capabilties);

	luaL_sandboxthread(execution_state);
	lua_settop(execution_state, 0);

	const auto execution_result = luau_load(execution_state, "@Madindindun", luau_bytecode.data(), luau_bytecode.size(), 0);

	if (execution_result != LUA_OK) {
		std::string Error = lua_tostring(execution_state, -1);
		rbx::print(3, "%s", Error.c_str());
		lua_pop(execution_state, 1);
		return;
	}

	Closure* execution_closure = clvalue(luaA_toobject(execution_state, -1));
	set_proto_capabilties(execution_closure->l.p, &max_capabilties);

	auto pcall_result = lua_pcall(execution_state, 0, NULL, NULL);

	if (pcall_result != LUA_OK) {
		std::string Error = lua_tostring(execution_state, -1);
		rbx::print(3, "%s", Error.c_str());
		lua_pop(execution_state, 1);
		return;
	}
}