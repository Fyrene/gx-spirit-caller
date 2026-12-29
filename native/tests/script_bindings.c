/* The mixed route binds only the object families it actually links.
 * Missing operations are fatal in the common dispatcher. */
#include "pc/script_lifecycle.h"
extern int Script_UpdateCamera(void *),Script_UpdateLights(void *),Script_UpdateModel(void *);
extern int Script_ApplyCamera(void *),Script_ApplyLights(void *),Script_DrawModel(void *);
extern const void *duel_command_ref(const void *);
extern int Script_InitCameraPool(int),Script_InitLightPool(int),Script_InitModelPool(int),Script_InitEffectPool(int);
extern void *Script_CreateCamera(const void *),*Script_CreateLightSet(const void *),*Script_CreateModel(const void *);
extern int Script_ReleaseLightSet(void *),Script_ReleaseModel(void *);
const PcScriptOps pc_script_ops={
    .update={ [1]=Script_UpdateCamera,[2]=Script_UpdateLights,[3]=Script_UpdateModel },
    .draw={ [1]=Script_ApplyCamera,[2]=Script_ApplyLights,[3]=Script_DrawModel },
    .close=Script_Close,.start=Script_Start,.pause=ScriptPlayer_PauseUpdates,.reference=duel_command_ref
};
const PcScriptPools pc_script_pools={
    .init={ [1]=Script_InitCameraPool,[2]=Script_InitLightPool,[3]=Script_InitModelPool,[6]=Script_InitEffectPool },
    .create={ [1]=Script_CreateCamera,[2]=Script_CreateLightSet,[3]=Script_CreateModel },
    .release={ [2]=Script_ReleaseLightSet,[3]=Script_ReleaseModel }
};
int duel_active_scripts(void) { return gScriptPlayer.users; }
extern int gScriptDefaultLimits[];
int duel_player_ready(void) {
    PcScriptPlayer *p=&gScriptPlayer;
    if(p->options[2]!=1 || p->sizes[3]!=112 || p->slots[7].entries[127].ptr) return 0;
    for(int i=0;i<7;i++) if(i!=3 && p->sizes[i]!=gScriptDefaultLimits[i]) return 0;
    return 1;
}
void *duel_script_entry(unsigned slot,unsigned part) {
    PcScriptPlayer *player=&gScriptPlayer;
    if (player->state!=1 || player->users!=2 || slot>=2) return 0;
    PcScriptSlot *p=&player->slots[slot];
    unsigned count;
    const PcScriptPart *parts=duel_script_parts(slot,&count);
    if (p->script!=duel_script_header(slot) || p->flag0 || p->count!=(int)count ||
        part>=count || p->entries[part].type!=parts[part].kind ||
        p->entries[part].unk!=parts[part].commands) return 0;
    return p->entries[part].ptr;
}
