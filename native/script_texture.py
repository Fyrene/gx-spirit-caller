"""The original texture queue uses three aliases of the same manager.
Keep the bit-packed VRAM addresses, widen only references to CPU storage."""
def generate(main,out,once):
    def read(name):return (main/(name+'.c')).read_text()
    def body(code):
        name='func_020'+code
        s=read(name)
        i=s.index(name+'(')
        return s[s.rfind('\n',0,i)+1:]
    s=read('TextureVram_Init')
    a=s.index('typedef struct {')
    b=s.index('int TextureVram_Init')
    s=s[:a]+'''
#include <nitro/gx_load.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "pc/script-model.h"
extern void DC_FlushRange(const void *,unsigned);
typedef Dst_0200b250 Query;
typedef DestEntry_0200b2f4 Other;
typedef struct Node Node;
struct Node {
    Node *next,*prev;
    const char *value;
    union { struct { u32 used:1,locked:1,skip:1,refs:9,addr:20; }; u32 key; };
    u32 size;
};
typedef struct {u32 start,end;} Range;
typedef struct {
    void *item; int kind; Context *ctx;
    u32 skip:1, offset:22, middle:6, clear:1, mode:1, alloc:1;
    const char *source; u32 size;
} Entry;
typedef struct {
    Node pools[5][64];
    Node *heads[3],*special,*other;
    union {
        struct { u32 mode,size,capacity,middle,end,reserved[2],arg,flags,source,length; };
        struct { u32 count; Range ranges[3],palette,compressed; };
    };
    Entry entries[256];
    u16 head,tail,countQ;
} State;
typedef State Globals;
State data_0218cbc8;
_Static_assert(offsetof(State,arg)==offsetof(State,palette) &&
    offsetof(State,source)==offsetof(State,compressed) &&
    offsetof(State,size)==offsetof(State,ranges),"texture range aliases");
unsigned duel_texture_word(unsigned i) {
    State *g=&data_0218cbc8;
    unsigned values[]={g->mode,g->size,g->capacity,g->middle,g->end,g->arg,g->flags,g->source,g->length};
    if (i>=9) abort();
    return values[i];
}
'''+s[b:]
    s=once(s,'Fill32(0, s, 0x3148);','Fill32(0, s, sizeof *s);')
    s=once(s,'data_0218dbc8.mode = 1;', 's->mode = 1;')
    s+=body('0fa90').replace('Node_0200fa90','Node')
    t=body('0fb18').replace('Table_0200fb18','State').replace('Node_0200fb18','Node').replace('Query_0200fb18','Query')
    s+=t.replace('t->list','t->special').replace('t->buckets','t->heads').replace('n->f8','n->value').replace('q->f8','q->w8').replace('q->type','q->a')
    t=body('0fd1c').replace('Node_0200fd1c','Node').replace('Query_0200fd1c','Other')
    s+=t.replace('data_0218dbc8.head','data_0218cbc8.other').replace('n->f8','n->value').replace('n->key','n->addr')
    t=read('func_0200fdfc')
    t=t[t.index('static inline int findRange'):]
    t=once(t,'int value;', 'const char *value;')
    t=once(t,'Fill32(0,node,20);','Fill32(0,node,sizeof *node);')
    t=t.replace('q->addr','q->w18').replace('q->size','q->wc').replace('q->type','q->a').replace('q->value','q->w8')
    t=t.replace('other->addr','other->f8').replace('other->size','other->f4').replace('other->value','other->f0')
    s+=t.replace('func_02010eb4(); for (;;) {}','abort();')
    t=body('101b4').replace('g->list','g->special').replace('g->special.','g->compressed.').replace('g->buckets','g->heads')
    s+=t.replace('q->type','q->a').replace('q->size','q->wc').replace('[i][0]','[i].start').replace('[i][1]','[i].end')
    t=body('10354').replace('Query *q','Other *q').replace('data_0218dbc8.head','data_0218cbc8.other')
    s+=t.replace('g->start','g->palette.start').replace('g->end','g->palette.end').replace('q->size','q->f4')
    t=body('10408').replace('Arg *arg','Context *arg').replace('u32 start = entry->start','const char *start = entry->start')
    t=t.replace('entry->arg','entry->ctx').replace('entry->end','entry->clear').replace('next->end','next->clear')
    t=t.replace('->index','->tail').replace('data_0218cbc8.index','data_0218cbc8.tail')
    t=t.replace(' g->count',' g->countQ').replace('data_0218cbc8.count','data_0218cbc8.countQ')
    t=t.replace('arg->count','arg->refs').replace('arg->dirty','arg->active')
    t=t.replace('->last','->alloc').replace('->special','->mode')
    t=t.replace('q->start2','q->w10').replace('q->size2','q->w14').replace('q->start','q->w8').replace('q->size','q->wc').replace('q->type','q->a')
    t=once(t,'u32 *p = entry->item; entry->start = p[0]; entry->size = p[1];','Other *p = entry->item; entry->start = p->f0; entry->size = p->f4;')
    t=t.replace('->start','->source').replace('0x18);','sizeof(Entry));')
    t=once(t,'    Fill32(0, entry, sizeof(Entry));','''    unsigned length=kind?((Other *)item)->f4:((Query *)item)->wc;
    unsigned chunks=(length+0x3fff)/0x4000;
    if (!chunks) chunks=1;
    if (!kind && ((Query *)item)->a==5) chunks++;
    if (chunks+g->countQ>=256 || (!flag && chunks+arg->refs>31)) return 0;
    Fill32(0, entry, sizeof(Entry));''')
    s+=t
    t=body('1083c').replace('Arg *arg','Context *arg').replace('Item *item','Query *item').replace('Query_0200fd1c','Other')
    t=t.replace('item->q.f8','item->w8').replace('&item->q','item').replace('arg->items2','arg->others')
    t=t.replace('arg->count2','arg->model.f28').replace('arg->count','arg->model.f24')
    t=t.replace('Node_0200fb18','Node').replace('Node_0200fd1c','Node')
    s+=t.replace('arg->items','arg->model.f18').replace('arg->others','arg->model.f1c')
    t=body('10a98').replace('int key','Context *key').replace('e->key','e->ctx')
    t+=body('10b08').replace('Item *item','Query *item').replace('Query_0200fb18','Query').replace('Query_0200fd1c','Other')
    t=t.replace('Node_0200fb18','Node').replace('Node_0200fd1c','Node')
    t=t.replace('data_0218fcc8.count','data_0218cbc8.countQ').replace('data_0218fcc8.','data_0218cbc8.')
    t=t.replace('g->u.ring.q.count','g->countQ').replace('g->u.ring.q.','g->').replace('g->u.entries','g->entries')
    t=t.replace('item->addr','item->w18').replace('func_02010eb4(); for (;;) {}','abort();')
    s+=t
    # List_Unlink calls the first link prev. In the texture chain this
    # is the forward edge. Its second link is the backward edge.
    t=body('0fbd4').replace('Table_0200fbd4','State').replace('Node_0200fbd4','Node').replace('Query_0200fbd4','Query')
    s+=t.replace('t->list','t->special').replace('t->buckets','t->heads').replace('n->f8','n->value').replace('q->f8','q->w8').replace('q->type','q->a')
    t=body('0fd84').replace('int *arg','Other *arg').replace('*(Node **)(&data_0218dbc8 + 0x910)','data_0218cbc8.other')
    s+=t.replace('int k = arg[0]', 'const char *k = arg->f0').replace('n->key','n->value')
    t=read('List_Unlink')
    t=t[t.index('int List_Unlink('):].replace('list_node_t','Node').replace('List_Unlink','texture_unlink')
    s+='static '+t.replace('->prev','->forward').replace('->next','->prev').replace('->forward','->next')
    t=body('10040').replace('q->type','q->a').replace('q->addr','q->w18').replace('q->size','q->wc')
    t=t.replace('g->buckets','g->heads').replace('g->list','g->special').replace('node->link.prev','node->next')
    t=t.replace('List_Unlink(&node->link)','texture_unlink(node)').replace('node, 0x14','node, sizeof *node')
    s+=t.replace('func_02010eb4();','abort();').replace('                for (;;) {}','')
    t=body('109a8').replace('struct Arg','Context').replace('struct Item1','Query').replace('struct Item2','Other').replace('int result =','Node *result =')
    for old,new in [('18','model.f18'),('1c','model.f1c'),('24','model.f24'),('28','model.f28'),('26c','mask'),('270','mask2')]:
        t=t.replace('arg0->field_'+old,'arg0->'+new)
    s+=t.replace('item->field_8','item->w8').replace('item->field_0','item->f0')
    s+='#include "../script_texture.inc"\n'
    return s.replace('ctx->items','((Query *)ctx->model.f18)').replace('ctx->others','((Other *)ctx->model.f1c)')
