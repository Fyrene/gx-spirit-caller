/* Overlay 2's native command buffer. The original drawing commands are
 * synchronous here. Wireless and puzzle modes have separate entry points. */
typedef struct { u16 f0,f2,f4,f6; } Entry;
typedef struct {
    u16 f0,f2,f4,f6;
    Entry entries[256];
    u32 count;
    int active;
    union { int next, phase; };
    int other;
    Ov002CardWord card;
} CommandBuffer;
_Static_assert(sizeof(CommandBuffer)==0x81c,"EUR command buffer");
#define queue (*(CommandBuffer *)(void *)gOv002_CommandQueue)
static struct { int busy,special; } flags;
static int controllers[]={0,1};
struct Packed { u16 player:1,kind:5,index:8,flag14:1,flag15:1; };
extern void func_ov002_021d479c(u16,u16,u16,u16);
extern void func_ov002_021d0f48(void);
extern void Ov002_CommandWaitForTurnDisplay(void);
void func_ov002_021d109c(void);
void func_ov002_021d05a4(void);
void Ov002_StoreCommandStub(void *entry) { (void)entry; }
static int last_event;
void Ov002_StartScreenCommand(int cmd,int player,int value,int detail) {
    (void)player; (void)value; (void)detail;
    last_event=cmd;
}
int func_ov002_0229c7f8(int command) { (void)command; return 0; }
static int Ov002_IsCardVisible(int player,int zone,int index) {
    (void)index;
    return zone==11 && (player==0 || (duel.players[player].slots[11].flags&2));
}
static void func_ov002_021c9b2c(int player,int kind,int extra) {
    (void)player; (void)kind; (void)extra;
    duel.recheckField=1;
}
static void func_ov002_021d48f4(void) {
    duel.recheckField=1;
    switch (queue.f0&0xfff) {
    case 1: func_ov002_021d0f48(); break;
    case 2: Ov002_CommandWaitForTurnDisplay(); break;
    case 4: func_ov002_021d109c(); break;
    case 85: func_ov002_021d05a4(); break;
    default: queue.active=0; break;
    }
}

extern int func_0202df78(int,int);
extern int Ov002_HasCompleteDestinyBoard(int);
extern int func_ov002_021bbf50(int);

static int func_ov002_021c3ae4(int side,int id) {
    Ov002Player *p=&duel.players[side];
    int count=0;
    for (unsigned i=0;i<p->handCount;i++) count+=func_0202df78(p->hand[i].id,id);
    return count;
}
int func_ov002_021bac38(int side,int id) {
    for (int i=5;i<=10;i++) {
        Ov002Slot *s=&duel.players[side].slots[i];
        if (s->active && s->card.id==id) return i;
    }
    return -1;
}
int func_ov002_021bae7c(int side,int id,int except) {
    int pos=func_ov002_021bac38(side,id);
    return pos>=0 && pos!=except;
}
static int Ov002_SlotHasEffectKind(int side,int pos,int id,int field) {
    int index=duel.players[side].slots[pos].chain;
    while (index) {
        Ov002Node *n=&duel.nodes[index];
        if (n->kind<6 && n->kind==field && n->pair==id) return 1;
        index=n->next;
    }
    return 0;
}
