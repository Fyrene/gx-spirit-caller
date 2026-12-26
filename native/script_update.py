"""Use the actual player owner's Slot and Entry, including x64 close callbacks."""
import script_layout

def camera(main,once):
    s=(main/'func_0202359c.c').read_text()
    s=once(s,'u32 *pc; int timer; char pad[0x60];',script_layout.prefix())
    s=once(s,'char pad[0xca]', 'char pad[0xf2]')
    a=s.index('            Screen_Reset();')
    b=s.index('        case 0x21:',a)
    s=s[:a]+'''            fputs("Unbound camera VRAM reset",stderr); abort();
'''+s[b:]
    s=s.replace(' << 4;', ' * 16;')
    s=once(s,'        }\n        if(o->pc != start)', '''        default: fprintf(stderr,"Unbound camera command %08x\\n",*o->pc); abort();
        }
        if(o->pc != start)''')
    return '#include <stdio.h>\n#include <stdlib.h>\n'+s
