"""Offline HUD. Keep the original load order and use native string tables."""
from pathlib import Path

def generate(ov,out,once,regs):
    for suffix in ('31a4','32c8','3434','3448','35d8','303c','5180'):
        s=(ov/f'func_ov002_022b{suffix}.c').read_text()
        if suffix=='303c':
            s=regs(s,[0,0x50])
            s='#define Layer_SetSpriteMapping func_0201d5c0\n'+s
        elif suffix=='5180':
            # CardText_Init just released this slot. A nonzero handle needs
            # the full close path and the third header, not either duel script.
            i=s.index('    if (arg1 != 0) {')
            j=s.index('        {\n            int v = Script_GetSharedValue(0);',s.index('    } else {',i))
            s='#include <stdlib.h>\n#include <stdio.h>\n'+s[:i]+'''    if (arg1 || *obj) {
        fprintf(stderr,"Unbound active card text script\\n");
        abort();
    } else {
'''+s[j:]
        if suffix=='32c8':
            s=once(s,'s8 *data_ov002_022cc92c[];', 'int data_ov002_022cc92c[3];')
            s=once(s,'    void *file; int destination; unsigned int flags;', '    void *file;\n    if ((unsigned)kind>=3) abort();')
            s=once(s,'int File_Exists(void *arg);','int story_file_exists(const char *arg);')
            s=once(s,'File_Exists(name)','story_file_exists(name)')
        if suffix=='3448':
            s=once(s,'int v[6];','const char *v[6];')
            s=once(s,'    a = data_ov002_022ca778;', '    if ((unsigned)kind>=6) abort();\n    a = data_ov002_022ca778;')
        if suffix in ('32c8','3448','35d8'):
            s=s.replace('s8 ','char ').replace('#include <nitro/os_format.h>', '''#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#define OS_SPrintf(dst,...) do { int n=snprintf(dst,sizeof dst,__VA_ARGS__); if (n<0 || n>=(int)sizeof dst) abort(); } while(0)''')
            s=s.replace('(int *)(0x6400000 +','(int *)((uintptr_t)0x6400000 +')
            s=s.replace('OS_SPrintf(name, data_ov002_022ccadc);','OS_SPrintf(name, "%s", data_ov002_022ccadc);')
        if 'Config;' in s:s+='\n_Static_assert(sizeof(Config)==48,"HUD graphics layout");\n'
        (out/f'hud-{suffix}.c').write_text(s)
    manifest=Path('../src/main/bss/data_main_bss.s').read_text()
    if 'gManualSort:\n        .space 0x4\n' not in manifest:raise ValueError('manual sort owner')
    (out/'hud-enable.c').write_text('int gManualSort;\n'+(ov/'func_ov002_0229a414.c').read_text())
