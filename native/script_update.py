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
    s=once(s,'unsigned rest : 31;', 'unsigned events : 1; unsigned rest : 30;')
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
    u=(main/'Script_UpdateAll.c').read_text()
    u=u[u.index('int Script_UpdateAll('):]
    u=once(u,'Manager *base','Player *base')
    u=once(u,'Group *g;', 'Slot *g;')
    u=once(u,'g->active', 'g->script')
    u=once(u,'s->pc = (unsigned int *)event[2];','s->pc = (unsigned *)duel_command_ref(event+2); if (!s->pc) abort();')
    u=u.replace('base->index','base->current').replace('base->groups','base->slots')
    u=u.replace('g->flags.flag0','g->flag0').replace('g->flags.flag1','g->events').replace('g->requests','g->unk8')
    u=u.replace('e->kind','e->type').replace('e->script.state','e->ptr').replace('e->script.obj','e->ptr').replace('e->script.context','e->ptr')
    u=u.replace('(int *)g','g').replace('(Arg0202142c *)g','g')
    a=u.index('                    case 4:')
    b=u.index('                    }',a)
    u=u[:a]+'''                    default: fprintf(stderr,"Unbound script kind %u\\n",e->type); abort();
'''+u[b:]
    # Keep all eight groups in the real player. Expose the loop body
    # separately for isolated lifecycle tests of a particular live effect.
    start=u.index('    for (base->current = 0;')
    end=u.index('        g = &base->slots')
    tail=u.index('    }\n    Script_CountFrame();')
    u=u[:start].replace('int Script_UpdateAll(Player *base)', 'static void update_slot(Player *base)')+u[end:tail]+"""
}
int duel_probe_effect(void *slot) {
    Player *p=&data_02194340;
    int saved=p->current;
    for (int i=0;i<8;i++) if (slot==&p->slots[i] && p->slots[i].script) {
        p->current=i;
        update_slot(p);
        p->current=saved;
        return 1;
    }
    return 0;
}
int Script_UpdateAll(Player *base) {
"""+u[start:end]+'        update_slot(base);\n'+u[tail:]
    return '#include <stdlib.h>\n#include <stdio.h>\n'+s+'''
extern int Script_CountFrame(void), ScriptObject_RunCommand(void *);
extern int ScriptObject_ReadOperand(void *,int,int), ScriptObject_Compare(void *,unsigned,int,int);
extern int func_0202359c(void *),func_020240bc(void *),func_02024630(void *);
extern const void *duel_command_ref(const void *);
typedef struct {'''+script_layout.prefix()+'''} State;
int duel_active_scripts(void) {return data_02194340.users;}
'''+u+script_draw.generate(main,once)
