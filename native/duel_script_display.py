"""Keep the path table in the shared script owner. Only the first two
members of the display object are native pointers. Its 69 entries stay put."""
def generate(main,ov,out,once,regs,motion):
    import script_request
    requests=script_request.generate(main,out,once)
    shared='#include "script-request.h"\n'+(main/'Script_InitShared.c').read_text()
    shared=once(shared,'char pad10b4[0x23f4];','char pad10b4[0x23f4]; void *handles[69]; Requests queue;')
    shared=once(shared,'int unk0;', 'unsigned int unk0;')
    setter=(main/'Script_SetPath.c').read_text()
    setter=setter[setter.index('int Script_SetPath('):]
    setter=once(setter,'int idx, int b) {','int idx, void *b) {\n    if ((unsigned)idx>=69) return 0;')
    (out/'duel-shared.c').write_text(shared+motion+requests+setter+'''
void *duel_path_at(unsigned i) {
    return i<69?gScriptShared.handles[i]:0;
}
''')
    s=(ov/'func_ov002_022b9350.c').read_text()
    s=once(s,'#include "ov002_core.h"','')
    s=once(s,'int File_Load','void *File_Load')
    s=once(s,'int Texture_Load(int a','int Texture_Load(void *a')
    s=once(s,'Task_Invoke(int a)','Task_Invoke(void *a)')
    s=once(s,'int unused0','void *unused0')
    s=once(s,'int h = File_Load','void *h = File_Load')
    (out/'duel-mini.c').write_text(s)
    s=regs((ov/'func_ov002_022b5590.c').read_text(),[0,0,0])
    s=once(s,'extern int Script_SetPath(int idx, int b);','extern int Script_SetPath(int idx, void *b);')
    if s.count('(int)q')!=6:raise ValueError('path count')
    s=s.replace('(int)q','q')
    s=once(s,'(u32)(gSave[1]<<29)>>29','((u32)gSave[1]<<29)>>29')
    s=once(s,'extern char data_ov002_022d1b7c[];', '''#include <stddef.h>
extern Object data_ov002_022d1b7c;
_Static_assert(offsetof(Object,entries)==0x14+8 && sizeof(Entry)==40 &&
    offsetof(Object,c34)==0xc34+8 && offsetof(Object,d10)==0xd10+8 &&
    sizeof(Object)<=0xd88,"display layout");''')
    s=once(s,'Fill32(0,data_ov002_022d1b7c,0xd74);','Fill32(0,&data_ov002_022d1b7c,0xd88);')
    s=once(s,'extern u32 data_020e0e70[],data_020e5c60[];', 'extern unsigned *duel_script_header(unsigned);')
    s=once(s,'Script_Open(data_020e0e70)','Script_Open(duel_script_header(0))')
    s=once(s,'Script_Open(data_020e5c60)','Script_Open(duel_script_header(1))')
    (out/'duel-display.c').write_text(s+'''
extern void *duel_path_at(unsigned);
extern int Script_GetSharedValue(int);
int duel_display_check(void) {
    Object *p=&data_ov002_022d1b7c;

    Entry *regions[]={p->entries,p->more,p->pair,p->six,p->three,p->two};
    unsigned counts[]={46,10,2,6,3,2},i=0;
    for (int k=0;k<6;k++) for (unsigned j=0;j<counts[k];j++,i++) {
        Entry *e=regions[k]+j;
        if (duel_path_at(i)!=e || e->id!=-1 || e->active || e->value) return 0;
    }
    return p->a && p->b && p->a!=p->b && i==69 && !duel_path_at(69) &&
        Script_GetSharedValue(4)==(gSave[1]&7) && p->c48==1 && p->d10==0;
}
''')
    # Test the board-to-script boundary in isolation. The complete HUD
    # callback is still required by 0229a98c. Never publish this as a provider.
    src=(ov/'func_ov002_022b595c.c').read_text()
    layouts=src[src.index('typedef struct { char pad[42]'):src.index('typedef struct { int obj,idx;')]
    layouts=once(layouts,' Hand hands[2]; char rest[24]; Packed selection;', '')
    loop=src[src.index('    Player *counts=board->players;'):src.index('    self->tick++;')]
    with (out/'duel-display.c').open('a') as f:
        f.write('''
void duel_probe_pile_counts(void) {
    extern struct {int mode,player;} data_ov002_022cd73c;
    extern unsigned char data_ov002_022d1410[];
    int j;
'''+layouts+'''
    _Static_assert(offsetof(Board,players[1].piles[3].count)==0x3de,"pile count");
    Board *board=(Board *)data_ov002_022d1410;
'''+loop+'}\n')
