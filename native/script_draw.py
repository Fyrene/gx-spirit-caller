"""Use the same native Player and Slot views for drawing and updating."""
def generate(main,once):
    s=(main/'Script_DrawAll.c').read_text()
    s=s[s.index('int Script_DrawAll('):]
    s=s.replace('State *s','Player *s').replace('Record *r','Slot *r')
    for a,b in [('s->index','s->current'),('s->records','s->slots'),('r->active','r->script'),
                ('r->disabled','r->flag0'),('e->kind','e->type'),('e->value','e->ptr')]:
        s=s.replace(a,b)
    a=s.index('                case 4:')
    b=s.index('                }',a)
    s=s[:a]+'''                default: fprintf(stderr,"Unbound draw kind %u\\n",e->type); abort();
'''+s[b:]
    post=(main/'func_020285bc.c').read_text()
    post=post[post.index('int func_02028754('):post.index('Entry *func_02028790(')]
    post=post.replace('SpriteList_Send','func_02005e20').replace('SpriteList_Clear','func_02005ca0')
    end=(main/'func_02021c28.c').read_text()
    return '''
extern void func_0208e890(void),func_02005e20(int),func_02005ca0(int);
extern int func_0202455c(void),func_02023a68(void *),func_020242d4(void *),func_02025678(void *);
'''+post+end+s
