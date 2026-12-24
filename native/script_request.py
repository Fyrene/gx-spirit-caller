"""Keep one native request layout across the script owner and its producers."""
def generate(main,out,once):
    src=(main/'func_02022b74.c').read_text()
    a=src.index('typedef struct {\n    char pad[0x74]')
    header=src[:a].replace('void (*callback)(int);','void (*callback)(void *);').replace('int arg;','void *arg;')
    header=once(header,'} Entry;', '} Request;')
    header+='''typedef struct {int type; void *id; int mode;} Query;
typedef struct {Request entries[0x90]; short end,start;} Requests;
extern int func_02022b74(Request *);
extern int func_02022d54(Query *);
'''
    (out/'script-request.h').write_text(header)
    s=src[src.index('extern void Task_Invoke'):]
    s=s.replace('Entry','Request').replace('char *base = gScriptShared;', 'Requests *r=&gScriptShared.queue;')
    if s.count('((Queue *)(base + 0x3400))->')!=12:raise ValueError('queue cursors')
    s=s.replace('((Queue *)(base + 0x3400))->','r->').replace('((Request *)(base + 0x12b4))','r->entries')
    cancel=(main/'func_02022d54.c').read_text()
    cancel=cancel[cancel.index('int func_02022d54('):]
    cancel=once(cancel,'Block *block = &gScriptShared;', 'Requests *block=&gScriptShared.queue;')
    cancel=cancel.replace('gScriptShared.start', 'block->start').replace('gScriptShared.end', 'block->end').replace('Entry *e;', 'Request *e;').replace('e->c','e->callback').replace('e->d','e->arg')
    getter=(main/'func_02022290.c').read_text()
    getter=getter[getter.index('void *func_02022290('):]
    getter=once(getter,'return gScriptShared.handles[i];','if ((unsigned)i>=69) abort(); return gScriptShared.handles[i];')
    return s+cancel+getter+'''
const Request *duel_pending(unsigned i) {
    Requests *r=&gScriptShared.queue;
    unsigned count=(r->end+144-r->start)%144;
    return i<count?&r->entries[(i+r->start)%144]:0;
}
#include <stdio.h>
int duel_pending_matches(unsigned i,void *arg,int a,int b,const char *name) {
    const Request *r=duel_pending(i);
    if (!r) return !arg;
    printf("request %u %x %x %s %d\\n",i,r->a,r->b,(const char *)r->name,r->arg==arg);
    return r->type==0 && r->arg==arg && r->a==a && r->b==b &&
        !strcmp((const char *)r->name,name) && r->callback!=0;
}
'''
