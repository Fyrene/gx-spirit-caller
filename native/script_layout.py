"""Common ScriptObject state used by camera, lighting and card command readers."""
from pathlib import Path
import re

def prefix(timer='timer'):
    # Source of truth is the complete declaration in ScriptObject_RunCommand.
    src=Path('../src/main/ScriptObject_RunCommand.c').read_text()
    fields=src.split('typedef struct {',1)[1].split('} State;',1)[0]
    if 'unsigned *active[4];' not in fields or 'unsigned *stack[4];' not in fields:
        raise ValueError('event and return stacks')
    return fields.replace('int timer;',f'int {timer};').replace('char pad[0x40];','short values[32];')

def generate(main,out,once):
    s=(main/'ScriptObject_RunCommand.c').read_text()
    s=once(s,'char pad[0x40];','short values[32];')
    s=once(s,'} State;', '''} State;
_Static_assert(offsetof(State,values)==12 && offsetof(State,active)==80 &&
    offsetof(State,stack)==112 && sizeof(State)==144,"script layout");
extern const void *duel_command_ref(const void *);
static unsigned *target(const unsigned *address) {
    unsigned *result=(unsigned *)duel_command_ref(address);
    if (!result) { fprintf(stderr,"Unresolved script target\\n"); abort(); }
    return result;
}''')
    # FE and F9/2 replace all running objects. Do not dispatch without release.
    s,n=re.subn(r'func_020214ac\(0, [^;]*\);','{ fputs("Unbound script replacement",stderr); abort(); }',s)
    if n!=2:raise ValueError('replacement sites')
    s,n=re.subn(r'\(unsigned \*\)s->pc\[([^\]]+)\]',r'target(&s->pc[\1])',s)
    if n!=5:raise ValueError(('script jumps',n))
    s=s.replace('s->stack[i] = s->pc +','if (i==4) abort();\n            s->stack[i] = s->pc +')
    s=once(s,'s->pc = s->stack[i];','if (i<0) abort();\n            s->pc = s->stack[i];')
    (out/'script-command.c').write_text('#include <stdint.h>\n#include <stddef.h>\n#include <stdlib.h>\n#include <stdio.h>\n'+s)
    s=(main/'ScriptObject_GetValue.c').read_text()
    s=once(s,'return p[4];','if ((unsigned)i>=32) abort(); return p[(sizeof(void *)+4)/2];')
    (out/'script-read.c').write_text('#include <stdlib.h>\n'+s)
    s=(main/'ScriptObject_Calculate.c').read_text()
    if s.count('value << 8')!=2:raise ValueError('trigonometric commands')
    (out/'script-math.c').write_text(s.replace('value << 8','(unsigned)value << 8'))

def request(main,once):
    s=(main/'func_020215ec.c').read_text()
    return once(s[s.index('int func_020215ec('):],'slot->flags','slot->unk8')
