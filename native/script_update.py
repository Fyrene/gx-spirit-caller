"""Use the actual player owner's Slot and Entry, including x64 close callbacks."""
import script_layout,script_draw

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

def player(main,s,once):
    s=once(s,'static int ScriptPlayer_Draw(', 'int ScriptPlayer_Draw(')
    s=once(s,'static int ScriptPlayer_Update(', 'int ScriptPlayer_Update(')
    a=s.index('typedef struct { unsigned type;')
    b=s.index('Player data_02194340',a)
    s=s[:a]+'''#include "pc/script_player.h"
typedef PcScriptPlayer Player;
typedef PcScriptSlot Slot;
typedef PcScriptEntry Entry;
'''+s[b:]
    a=s.index('        case 0: func_02021cbc')
    b=s.index('        }',a)
    s=s[:a]+'''        case 2: func_020240a0(entry->ptr); break;
        case 3: func_020245e8(entry->ptr); break;
        default: fprintf(stderr,"Unbound script object release %u\\n",entry->type); abort();
'''+s[b:]
    a=s.index('        player->state = 0;',s.index('static int Script_Close'))
    b=s.index('    }\n    return 1;',a)
    s=s[:a]+'''        fputs("Unbound final script pool release",stderr); abort();
'''+s[b:]
    return '#include <stdlib.h>\n#include <stdio.h>\n'+s+'\n#include "tests/script_ops.inc"\n'+script_draw.generate(main,once)
