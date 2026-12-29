/* Script_UpdateAll, Script_DrawAll and Script_IsOpen. Only resource
 * references in the command stream are packed. */
#include "script_player.h"
#include <stdio.h>
#include <stdlib.h>

typedef PcScriptState ScriptState;

extern int Script_CountFrame(void), ScriptObject_RunCommand(void *);
extern int ScriptObject_ReadOperand(void *,int,int), ScriptObject_Compare(void *,unsigned,int,int);
extern void G3d_ResetDrawingState(void);
extern int Script_ResetModelDrawCounter(void),Script_SendSpriteLists(void),Script_ReturnOneStub(void);


static void dispatch(const PcScriptEntry *entry, const PcScriptOperation operations[7])
{
    if (entry->type >= 7 || !operations[entry->type]) {
        fprintf(stderr,"Unbound script operation for kind %u\n",entry->type);
        abort();
    }
    operations[entry->type](entry->ptr);
}

static void pc_update_script_slot(PcScriptPlayer *player,const PcScriptOps *ops)
{
    PcScriptSlot *slot = &player->slots[player->current];
    if (!Script_IsOpen(slot) || slot->flag0) return;
    for (int i=0; i<slot->count; ++i) {
        PcScriptEntry *entry = &slot->entries[i];
        ScriptState *state = entry->ptr;
        if (slot->events) {
            for (int j=0; j<4; ++j) {
                const unsigned *event = state->active[j];
                if (!event) continue;
                unsigned word = event[0];
                short value = (short)ScriptObject_ReadOperand(state,(word>>16)&255,(unsigned short)event[1]);
                if (ScriptObject_Compare(state,(word>>8)&255,word&255,value)) {
                    state->pc = (unsigned *)ops->reference(event+2);
                    if (!state->pc) abort();
                    for (j=0; j<4; ++j) state->active[j] = NULL;
                    state->timer = 0;
                }
            }
        }
        if (entry->type == 0) {
            unsigned *old = state->pc;
#ifdef GX_DIRECT
            if (!ops->update[0]) abort();
            while ((*state->pc >> 24) != 0xf0 && !ops->update[0](state)) {}
#else
            while ((*state->pc >> 24) != 0xf0 && !ScriptObject_RunCommand(state)) {}
#endif
            if (state->pc != old) state->timer = 0;
            else ++state->timer;
        } else dispatch(entry,ops->update);
        if (slot->unk8 & 8) break;
    }
    if (slot->unk8 & 1) ops->close(slot);
    else if (slot->unk8 & 4) ops->start(slot);
    else if (slot->unk8 & 2) ops->pause(slot);
    slot->unk8 = 0;
}

int pc_update_scripts(PcScriptPlayer *p,const PcScriptOps *ops)
{
    for (p->current=0; p->current<8; ++p->current) pc_update_script_slot(p,ops);
    Script_CountFrame();
    return 1;
}

int pc_draw_scripts(PcScriptPlayer *p,const PcScriptOps *ops)
{
    G3d_ResetDrawingState();
    Script_ResetModelDrawCounter();
    for (p->current=0; p->current<8; ++p->current) {
        PcScriptSlot *slot = &p->slots[p->current];
        if (!Script_IsOpen(slot) || slot->flag0) continue;
        for (int i=0; i<slot->count; ++i) {
            PcScriptEntry *entry = &slot->entries[i];
            if (entry->type) dispatch(entry,ops->draw);
        }
    }
    Script_SendSpriteLists();
    Script_ReturnOneStub();
    return 1;
}
