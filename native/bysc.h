#pragma once
#include "story.h"
typedef struct { int command,argc,args[4]; } Event;
typedef struct { int stack[32],base[1],sp,pc; unsigned flags; } ScriptVM;
int bysc_step(ScriptVM *work,const Script *script,int answer,int saved,Event *event);
int bysc_test(void);
