#pragma once
#include "script_lifecycle.h"
int pc_run_command(PcScriptState *, const PcScriptPools *);
int pc_replace_script(PcScriptSlot *, unsigned *, const PcScriptPools *);
int ScriptObject_Calculate(void *, int, int, int);
int Rand_Next(void);
