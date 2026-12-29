/* ScriptPlayer_Update.c, Script_CreateObjects and ScriptPlayer_Finish.
 * Packed F1/F0 headers are decoded by the resource reader. Only the
 * returned part list contains pointers. */
#include "script_objects.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
extern int Script_InitShared(int);
#include "sprite_list.h"

static _Noreturn void missing(const char *op,unsigned kind)
{
    fprintf(stderr,"Missing script %s for kind %u\n",op,kind);
    abort();
}

static int uses_pool(int kind)
{
    if (kind>=1 && kind<=3) return !ScriptPlayer_GetOption(1);
    if (kind==4 || kind==5) return !ScriptPlayer_GetOption(2);
    return 1;
}

static void finish_pool(unsigned kind)
{
    if (!pc_script_pools.finish[kind]) missing("pool close",kind);
    pc_script_pools.finish[kind]();
}

void *Script_Open(unsigned *script)
{
    PcScriptPlayer *p=&gScriptPlayer;
    unsigned slot=0,index=0,count=0;
    while (slot<8 && p->slots[slot].script) ++slot;
    if (!script || slot==8) return NULL;
    while (index<PC_SCRIPT_COUNT && script!=duel_script_header(index)) ++index;
    if (index==PC_SCRIPT_COUNT || (*script>>24)!=0xf1) return NULL;
    const PcScriptPart *parts=duel_script_parts(index,&count);
    if (!parts || count>128) return NULL;
    for (unsigned i=0;i<count;i++) {
        unsigned kind=parts[i].kind;
        if (!parts[i].commands || kind>=7) return NULL;
        if (!pc_script_pools.create[kind]) missing("create",kind);
    }
    PcScriptSlot *s=&p->slots[slot];
    *s=(PcScriptSlot){.script=script};
    if (!p->users) {
        Script_InitShared(p->sizes[0]);
        for (unsigned kind=1;kind<7;kind++) if (uses_pool(kind)) {
            if (!pc_script_pools.init[kind]) missing("pool init",kind);
            pc_script_pools.init[kind](p->sizes[kind]);
        }
    }
    pc_create_parts(s,parts,count,&pc_script_pools);
    ++p->users;
    return s;
}

int Script_Close(PcScriptSlot *s)
{
    PcScriptPlayer *p=&gScriptPlayer;
    if (!p->state) return 1;
    if (!s->script) return 0;
    pc_release_parts(s,&pc_script_pools);
    if (s->callback) s->callback(s->arg);
    *s=(PcScriptSlot){0};
    if (!--p->users) {
        p->state=0;
        for (unsigned kind=0;kind<7;kind++) if (uses_pool(kind)) finish_pool(kind);
    }
    return 1;
}

int ScriptPlayer_Finish(void)
{
    PcScriptPlayer *p=&gScriptPlayer;
    for (int i=0;i<8;i++) if (p->slots[i].script) Script_Close(&p->slots[i]);
    if (!pc_script_pools.shutdown) missing("shutdown",0);
    pc_script_pools.shutdown();
    finish_pool(0);
    *p=(PcScriptPlayer){0};
    return 1;
}

int Script_UpdateAll(PcScriptPlayer *p) { return pc_update_scripts(p,&pc_script_ops); }
int Script_DrawAll(PcScriptPlayer *p) { return pc_draw_scripts(p,&pc_script_ops); }
