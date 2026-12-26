"""Recover the shared timed-vector commands for camera and card objects."""
from pathlib import Path

def generate(main,out,once):
    relocs=Path('../config/eur/arm9/relocs.txt').read_text()
    for address,fn in [('020c6894','02022a80'),('020c6898','02022af4')]:
        if f'from:0x{address} kind:load to:0x{fn} module:main' not in relocs:
            raise ValueError('motion table')
    def source(name):
        return (main/(name+'.c')).read_text()
    move=source('func_02022644')
    update=source('func_0202290c')
    update=update[update.index('int func_0202290c('):]
    update=once(update,'Entry **slot;','void *slot;')
    update=once(update,'entry = *slot;', 'memcpy(&entry,slot,sizeof entry);')
    update=once(update,'state->flags &= ~1;', 'state->flag = 0;')
    move=once(move,'extern void *Script_GetFrame(void);','')
    move=once(move,'extern int func_020225b4(int idx, int *src, int n);','')
    move=once(move,'extern void *func_02022608','extern int *func_02022608')
    move=once(move,'func_020225b4(state->id, (int *)script, 1','pc_store_motion_cursor(state->id, script')
    move=once(move,'extern int (*data_020c6894[])(int, int, State *, Vec *, Vec *);', '''
extern int Vector_Interpolate(int,int,int *,int *,int *);
extern int func_02022af4(int,int,int,int *,int *);
static int interpolate(int a,int b,State *state,Vec *q,Vec *out) {
    return Vector_Interpolate(a,b,(int *)&state->v,(int *)q,(int *)out);
}
static int shake(int a,int b,State *state,Vec *q,Vec *out) {
    (void)state;
    return func_02022af4(a,b,0,(int *)q,(int *)out);
}
static int (*const data_020c6894[])(int,int,State *,Vec *,Vec *)={interpolate,shake};
''')
    s=move+update
    if s.count(' << 4;')!=6 or s.count('data_020c6894[state->mode]')!=2:
        raise ValueError('motion commands')
    s=s.replace(' << 4;', ' * 16;').replace('data_020c6894[state->mode]',
      'if ((unsigned)state->mode>=2) abort();\n            data_020c6894[state->mode]')
    s=once(s,'            func_02022608(state->id, &start);','            if ((unsigned)state->id>=256 || !func_02022608(state->id, &start)) abort();')
    s=once(s,'slot = func_02022608(state->id, &start);','if ((unsigned)state->id>=256) abort();\n    slot = func_02022608(state->id, &start);')
    (out/'script-motion.c').write_text('#include <stdlib.h>\n#include <string.h>\n'+'extern unsigned Script_GetFrame(void);\nextern int pc_store_motion_cursor(int,const void *);\n'+s)
