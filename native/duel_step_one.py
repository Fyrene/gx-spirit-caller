"""Bind the verified start of step one. Never signal step completion until
the full function, including gameplay initialization, has run."""
def generate(main,ov,out,once,regs):
    init=(main/'CardText_Init.c').read_text()
    init=once(init,'extern State gCardText;', 'State gCardText;\n_Static_assert(sizeof(State)==0x70,"card text storage");')
    (out/'duel-card-text.c').write_text(init)
    s=regs((main/'CardText_SetVisible.c').read_text(),[0]*3+[0x1000]*3)
    s=s.replace('extern int Layer_Get','extern void *Layer_Get').replace('extern void *Layer_GetPlaneBit','extern int Layer_GetPlaneBit')
    s=once(s,'if (!gCardText.active) return;', 'if (!gCardText.active) return; if (!active) __builtin_trap();')
    s=once(s,'void CardText_SetVisible(int active) {','static inline __attribute__((always_inline)) void set_visible(int active) {')
    (out/'duel-card-visible.c').write_text(s+'''
#include <stdio.h>
#include <stdlib.h>
void CardText_SetVisible(int active) {
    if (active) { fprintf(stderr,"Unbound visible card text\\n"); abort(); }
    set_visible(0);
}
''')
    s=(main/'Card_LoadSmallPicture.c').read_text()
    s=once(s,'extern int Task_PostLocked(void *arg0','extern void *Task_PostLocked(int arg0')
    s=once(s,'(void *)Task_PostLocked((void *)size','Task_PostLocked(size')
    s=once(s,'    FS_OpenFile(&file, data_020c6aa0);','    if (!FS_OpenFile(&file, data_020c6aa0)) abort();')
    s=once(s,'    File_Read(&file, buf, size);','    if (File_Read(&file, buf, size)!=size) abort();')
    (out/'duel-thumbnail.c').write_text('#include <stdlib.h>\n'+s)
    s=(ov/'func_ov002_0229d01c.c').read_text()
    s=once(s,'int Card_LoadSmallPicture','void *Card_LoadSmallPicture')
    s=once(s,'Task_Invoke(int handle)','Task_Invoke(void *handle)')
    from duel_graphics import packed,board
    s=packed(s,once,'local','handle')
    board(ov,out,once)
    s+=(ov/'func_ov002_0229d09c.c').read_text().replace('int a,','void *a,')
    s=once(s,'void *a, int unused1','void *a, void *unused1')
    (out/'duel-upload-mini.c').write_text(s)
    s=(ov/'func_ov002_0229a7e8.c').read_text()
    import effect_slots
    effect_slots.generate(main,ov,out,once)
    s=once(s,'int a,b; } Pair_ov002_022bdb18;', 'void *a; int b; } Pair_ov002_022bdb18;')
    s=once(s,'func_ov002_0229d09c(int a,int unused1','func_ov002_0229d09c(void *a,void *unused1')
    s=once(s,'(int)data_ov002_022d1014,(int)data_ov002_022d1af8','data_ov002_022d1014,data_ov002_022d1af8')
    s=once(s,'    void *task;', '    extern int duel_script_data_load(const char *);\n    if (!duel_script_data_load("duel-commands.bin")) abort();')
    s=once(s,'    func_ov002_022b5590(data_ov002_022d1b7c);','''    func_ov002_022b5590(data_ov002_022d1b7c);
    extern int duel_display_check(void);
    if (!duel_display_check()) abort();''')
    s=once(s,'    func_ov002_0229f57c(data_ov002_022d11bc);','''    extern int duel_menu_layout(void);
    if (!duel_menu_layout()) abort();
    func_ov002_0229f57c(data_ov002_022d11bc);''')
    start='    if(gSharedState.mode==3) {'
    end='    else func_ov002_021ae89c();'
    s=once(s,s[s.index(start):s.index(end)+len(end)],r'''    if(gSharedState.mode==3 || gSharedState.mode==2) {
        fprintf(stderr,"Unbound duel mode %d\n",gSharedState.mode);
        return 0;
    }
    for(int side=0;side<2;side++) {
        unsigned counts[3];
        __builtin_memcpy(counts,data_ov002_022cd73c+20+264*side,12);
        if (!counts[0] || counts[0]>80 || counts[2]>30) {
            fprintf(stderr,"Missing or invalid deck for side %d\n",side);
            return 0;
        }
    }
    if (func_ov002_021ae89c()!=1) abort();''')
    s=once(s,'func_0208e2f4(u16 *','func_0208e2f4(volatile u16 *')
    s=regs(s,[0x50,0x1050])
    import duel_field
    duel_field.generate(ov,out,once,regs)
    s=once(s,'func_ov002_022a57b8(void *p,int a','func_ov002_022a57b8(int *p,unsigned a')
    s=once(s,'    gSharedState.f2c=0;', '''    extern int trigger_failed(void);
    if (trigger_failed()) return 0;
    gSharedState.f2c=0;''')
    (out/'duel-init-next.c').write_text('#include <stdio.h>\n#include <stdlib.h>\n'+s)
