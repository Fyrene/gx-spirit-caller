#include "script_player.h"
#include <stdlib.h>

PcScriptPlayer data_02194340;

int ScriptPlayer_SetOption(int option, int value)
{
    if ((unsigned)option>=3) abort();
    data_02194340.options[option]=value;
    return 1;
}

int func_020211a4(int option)
{
    if ((unsigned)option>=3) abort();
    return data_02194340.options[option];
}

int ScriptPlayer_SetObjectLimit(int kind, int count)
{
    if ((unsigned)kind>=7) abort();
    data_02194340.sizes[kind]=count;
    return 1;
}

int Script_Start(PcScriptSlot *slot)
{
    if (!slot || !slot->script) return 0;
    slot->flag0=0;
    data_02194340.state=1;
    return 1;
}

int func_0202142c(PcScriptSlot *slot)
{
    if (data_02194340.state!=1) return 1;
    if (!slot->script) return 0;
    slot->flag0=1;
    data_02194340.state=2;
    return 1;
}

PcScriptSlot *Script_GetCurrent(void)
{
    if ((unsigned)data_02194340.current>=8) abort();
    return &data_02194340.slots[data_02194340.current];
}

int func_020215ec(int request)
{
    PcScriptSlot *slot=Script_GetCurrent();
    slot->unk8 |= request;
    return slot->script!=0;
}
