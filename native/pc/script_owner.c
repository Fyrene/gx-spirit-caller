#include "script_player.h"
#include <stdlib.h>

PcScriptPlayer gScriptPlayer;

int ScriptPlayer_SetOption(int option, int value)
{
    if ((unsigned)option>=3) abort();
    gScriptPlayer.options[option]=value;
    return 1;
}

int ScriptPlayer_GetOption(int option)
{
    if ((unsigned)option>=3) abort();
    return gScriptPlayer.options[option];
}

int ScriptPlayer_SetObjectLimit(int kind, int count)
{
    if ((unsigned)kind>=7) abort();
    gScriptPlayer.sizes[kind]=count;
    return 1;
}

int Script_Start(PcScriptSlot *slot)
{
    if (!slot || !slot->script) return 0;
    slot->flag0=0;
    gScriptPlayer.state=1;
    return 1;
}

int ScriptPlayer_PauseUpdates(PcScriptSlot *slot)
{
    if (gScriptPlayer.state!=1) return 1;
    if (!slot->script) return 0;
    slot->flag0=1;
    gScriptPlayer.state=2;
    return 1;
}

PcScriptSlot *Script_GetCurrent(void)
{
    if ((unsigned)gScriptPlayer.current>=8) abort();
    return &gScriptPlayer.slots[gScriptPlayer.current];
}

int Script_SetRequestFlags(int request)
{
    PcScriptSlot *slot=Script_GetCurrent();
    slot->unk8 |= request;
    return slot->script!=0;
}
