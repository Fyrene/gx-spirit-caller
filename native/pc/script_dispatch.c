#include "script_command.h"
int ScriptObject_RunCommand(void *object) { return pc_run_command(object, &pc_script_pools); }
