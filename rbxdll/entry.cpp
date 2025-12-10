#include <Windows.h>
#include <thread>

#include <lualib.h>
#include <lua.h>

#include "offsets.h"
#include "scheduler/scheduler.h"
#include "execution/execution.h"
int madindun_thread() {
    rbx::print(0, "madindun loaded");
    uintptr_t dm = scheduler->get_dm();
    uintptr_t sc = scheduler->get_sc(dm);
    lua_State* rbx_state = scheduler->get_rbx_state(sc);
	lua_State* madindun_state = lua_newthread(rbx_state);

	rbx::print(0, "datamodel: %p", (uintptr_t)dm);
	rbx::print(0, "scriptcontext: %p", (uintptr_t)sc);
	rbx::print(0, "rbx lua state: %p", (uintptr_t)rbx_state);
	rbx::print(0, "madindun lua state: %p", (uintptr_t)madindun_state);

	//aL_sandboxthread(madindun_state);
	//ecution->set_thread_capabilities(madindun_state, 8, max_capabilties);

	//x::print(0, "madindindun state: %p", (uintptr_t)madindun_state);

    // Debug getgenv closure members
    //debug_getgenv_closure(madindun_state);
    
    // Call getgenv and debug what it returns
    //call_and_debug_getgenv(madindun_state);

  //execution->execute_script(madindun_state, "print('madindun script executed')\n");
   
    return 1;
}

BOOL APIENTRY DllMain( HMODULE module_handle, DWORD  ul_reason_for_call, LPVOID lpReserved ) {
    switch (ul_reason_for_call) {
    case DLL_PROCESS_ATTACH:
		std::thread(madindun_thread).detach();
        break;
    case DLL_PROCESS_DETACH:
        break;
    }
    return TRUE;
}

