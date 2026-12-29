/* Only the defined EUR ranges. The next node/list entry must be representable. */
#include "duel_setup.h"
#include "card_list_storage.h"
#include <stdio.h>
#include <string.h>
#define CHECK(x) do { if(!(x)){fprintf(stderr,"%d %s\n",__LINE__,#x);return 1;} } while(0)
extern int Ov002_FindFreeEffectNode(int);
extern void Ov002_AppendSlotEffect(int,int,int,int,int),Ov002_AppendCopyEffect(int,int,int,int);
extern Ov002CardWord *Ov002_GetListCardByOrder(int);
extern int Ov002_RunCardListChoiceRequest(int,int);

static Ov002Duel reference;
#define gOv002_Duel reference
#define Ov002_InitPlayerDecks input_ref
#define Ov002_FindFreeEffectNode node_ref
#include "../../src/overlay002/Ov002_InitPlayerDecks.c"
/* The EUR search ignores its sole argument. Mark only that formal. */
#define unused0 unused0 __attribute__((unused))
#include "../../src/overlay002/Ov002_FindFreeEffectNode.c"
#undef unused0
#undef Ov002_FindFreeEffectNode
#undef Ov002_InitPlayerDecks
#undef gOv002_Duel
_Static_assert(offsetof(struct Input,extra)==202 && offsetof(struct Input,deck)==12,"EUR input");
_Static_assert(offsetof(Ov002Player,extra)==0x3a0 && offsetof(Ov002Duel,records)==0x10e4,"EUR deck");
static Ov002Duel *const d=&gOv002_Duel;
static int decks(void){
    PcDuelSetup setup={0};
    for(int side=0;side<2;side++){
        PcDuelDeck *p=setup.decks+side;
        memset(p,0xc3,sizeof *p);
        p->sideCount=15;
        for(int i=0;i<80;i++) p->deck[i]=4100+i+side*200;
        for(int i=0;i<30;i++) p->extra[i]=5100+i+side*200;
    }
    for(int main=0;main<=80;main++) for(int extra=0;extra<=30;extra++){
        memset(d,0x96,sizeof *d);
        memcpy(&reference,d,sizeof reference);
        for(int side=0;side<2;side++){
            PcDuelDeck *p=setup.decks+side;
            p->deckCount=side?80-main:main;
            p->extraCount=side?30-extra:extra;
            struct Input original={0};
            memcpy(&original,(unsigned char *)&setup+20+264*side,264);
            input_ref(side,&original);
            Ov002_InitPlayerDecks(side,p);
            CHECK(!memcmp(d,&reference,sizeof reference));
        }
    }
    return 0;
}
static int nodes(void){
    for(int kind=1;kind<=15;kind++) for(int pos=1;pos<=255;pos++){
        memset(d,0,sizeof *d);
        for(int i=1;i<pos;i++) d->nodes[i].kind=kind;
        d->nodes[pos].unk2=15;
        memcpy(&reference,d,sizeof reference);
        CHECK(Ov002_FindFreeEffectNode(pos)==node_ref(pos) && node_ref(pos)==pos);
        CHECK(!memcmp(d,&reference,sizeof reference));
        if(kind&1){
            Ov002_AppendSlotEffect(pos&1,11,kind,4507,5418);
            CHECK(d->players[pos&1].slots[11].chain==pos);
        } else {
            Ov002_AppendCopyEffect(pos,kind,4507,5418);
            CHECK(d->records[pos].unk2==pos);
        }
        CHECK(d->nodes[pos].pair==4507 && d->nodes[pos].value==5418 && d->nodes[pos].kind==kind);
    }
    return 0;
}
static int tagged(void){
    PcListState *p=&gOv002_CardList;
    CHECK((uintptr_t)gOv002_CardListCards-(uintptr_t)p==16);
    CHECK((uintptr_t)gOv002_CardListAreas-(uintptr_t)p==0x410);
    for(unsigned i=0;i<256;i++){
        unsigned raw=0xc03fc000u|(i<<22)|((i&1)<<13)|(4100+i);
        memcpy(gOv002_CardListCards+i,&raw,4);
        gOv002_CardListAreas[i]=((i%129)<<8)|(255-i);
    }
    for(int n=0;n<256;n++){
        p->count=n;
        for(int key=-1;key<=256;key++){
            int index=key>=0 && key<129 && key<n?key:n;
            CHECK(Ov002_GetListCardByOrder(key)==gOv002_CardListCards+index);
        }
    }
    d->requestState=2;
    const int ids[]={0x14ee,0x15dd,0x1712,0x198e};
    for(int i=0;i<4;i++) for(int n=-1;n<=9;n++){
        d->dialogResult=n;
        int expected=(unsigned)n>7?7:n;
        CHECK(Ov002_RunCardListChoiceRequest(i&1,ids[i])==1 && d->replyValues[0]==expected);
        for(int j=1;j<=expected;j++) CHECK(d->replyValues[j]==2*j+(j&1));
    }
    return 0;
}
#include "review_deal.inc"
int main(void){
    CHECK(!decks() && !nodes() && !tagged());
    CHECK(!deals());
    puts("5022 whole deck states, 3825 free nodes, 66048 list lookups and 44 replies");
    return 0;
}
