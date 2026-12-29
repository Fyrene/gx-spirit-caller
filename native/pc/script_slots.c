#include <stddef.h>
/* EUR 022bdb44. Check the native script reference, never the alignment
 * gap after the status flags. Close callbacks can already have cleared it. */
#include "script_player.h"
#include "board_message.h"

int Script_IsOpen(const PcScriptSlot *slot)
{
    return slot->script != NULL;
}

void pc_collect_effects(BoardEffect slots[16])
{
    for (int i=0; i<16; ++i) {
        if (slots[i].script && !Script_IsOpen(slots[i].script))
            slots[i] = (BoardEffect){0};
    }
}

#include <stdlib.h>
#include <string.h>

void *Script_FindObject(void *slot, int kind, int index)
{
    PcScriptSlot *s=slot;
    for (int i=0;i<s->count;i++) {
        if (s->entries[i].type!=(unsigned)kind) continue;
        if (index<0) return NULL;
        if (!index) return s->entries[i].ptr;
        --index;
    }
    return NULL;
}

int Script_SetCloseCallback(void *slot, void (*callback)(void *), void *arg)
{
    PcScriptSlot *s=slot;
    s->callback=callback;
    s->arg=arg;
    return 1;
}

/* A command, card and camera have the same scalar prefix but different
 * enclosing types. Copy halfwords without aliasing unrelated owners. */
static unsigned char *variable(void *object,int index)
{
    if ((unsigned)index>=32) abort();
    return (unsigned char *)object+offsetof(PcScriptState,values)+index*sizeof(short);
}

int ScriptObject_WriteLocalValue(void *object,int index,unsigned value)
{
    unsigned short word=(unsigned short)value;
    memcpy(variable(object,index),&word,sizeof word);
    return 1;
}

int ScriptObject_GetValue(void *object,int index)
{
    short word;
    memcpy(&word,variable(object,index),sizeof word);
    return word;
}
