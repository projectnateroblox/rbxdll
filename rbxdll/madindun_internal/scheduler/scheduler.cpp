#include "scheduler/scheduler.h"

uintptr_t scheduler_class::get_dm() {
	auto fakedm_ptr = *reinterpret_cast<uintptr_t*>(offsets::fakedm_pointer);
	auto real_dm = *reinterpret_cast<uintptr_t*>(fakedm_ptr + offsets::fakedm_to_real);

	return real_dm;
}

uintptr_t scheduler_class::get_sc(uintptr_t dm) {
	auto dm_members = *reinterpret_cast<uintptr_t*>(dm + offsets::children);
	auto sc = *reinterpret_cast<uintptr_t*>(*reinterpret_cast<uintptr_t*>(dm_members) + offsets::script_context);

	return sc;
}

lua_State* scheduler_class::get_rbx_state(uintptr_t script_context) {
	uintptr_t identity, script = 0;
	uintptr_t* traleltora = rbx::get_global_state_for_instance(script_context, &identity, &script);

	lua_State* rbx_state = reinterpret_cast<lua_State*>(traleltora);
	return rbx_state;
}

