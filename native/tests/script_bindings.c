/* The mixed route binds only the object families it actually links.
 * Missing operations are fatal in the common dispatcher. */
#include "pc/script_lifecycle.h"
extern int func_0202359c(void *),func_020240bc(void *),func_02024630(void *);
extern int func_02023a68(void *),func_020242d4(void *),func_02025678(void *);
extern const void *duel_command_ref(const void *);
extern int func_02023274(int),func_02023f7c(int),func_02024430(int),func_0202a1cc(int);
extern void *func_020234f8(const void *),*func_02024024(const void *),*func_02024574(const void *);
extern int func_020240a0(void *),func_020245e8(void *);
const PcScriptOps pc_script_ops={
    .update={ [1]=func_0202359c,[2]=func_020240bc,[3]=func_02024630 },
    .draw={ [1]=func_02023a68,[2]=func_020242d4,[3]=func_02025678 },
    .close=Script_Close,.start=Script_Start,.pause=func_0202142c,.reference=duel_command_ref
};
const PcScriptPools pc_script_pools={
    .init={ [1]=func_02023274,[2]=func_02023f7c,[3]=func_02024430,[6]=func_0202a1cc },
    .create={ [1]=func_020234f8,[2]=func_02024024,[3]=func_02024574 },
    .release={ [2]=func_020240a0,[3]=func_020245e8 }
};
int duel_active_scripts(void) { return data_02194340.users; }
extern int data_020c6878[];
void duel_close_effect(void *slot) { Script_Close(slot); }
int duel_player_ready(void) {
    PcScriptPlayer *p=&data_02194340;
    if(p->options[2]!=1 || p->sizes[3]!=112 || p->slots[7].entries[127].ptr) return 0;
    for(int i=0;i<7;i++) if(i!=3 && p->sizes[i]!=data_020c6878[i]) return 0;
    return 1;
}
void *duel_script_entry(unsigned slot,unsigned part) {
    PcScriptPlayer *player=&data_02194340;
    if (player->state!=1 || player->users!=2 || slot>=2) return 0;
    PcScriptSlot *p=&player->slots[slot];
    unsigned count;
    const PcScriptPart *parts=duel_script_parts(slot,&count);
    if (p->script!=duel_script_header(slot) || p->flag0 || p->count!=(int)count ||
        part>=count || p->entries[part].type!=parts[part].kind ||
        p->entries[part].unk!=parts[part].commands) return 0;
    return p->entries[part].ptr;
}
