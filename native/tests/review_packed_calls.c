#include "list_owner.h"
#include "command_queue.h"
#include "card.h"
#include "card_storage.h"
#include "game/scene2d.h"
#include <stdio.h>
#include <string.h>
typedef struct { u32 id:13, side:1, pad:8, index:8, rest:2; } Card;
struct State { u16 pad; u16 player:1, rest:15; };
extern int Ov002_ReturnGraveCardToHandOrExtra(struct State *,u32,Card *);
extern void Ov002_CommandSeekMarker(void);
extern PcCommandQueue gOv002_CommandQueue;
#define CHECK(x) do { if(!(x)) { fprintf(stderr,"packed:%d %s\n",__LINE__,#x);return 1; } } while(0)
int main(int argc,char **argv)
{
    CHECK(argc==2 && card_open_eur(argv[1]));
    DuelCardTables cards={0};
    pc_bind_card_tables(&cards);
    gSave.language=3;
    CardData_Load(gSave.language);
    Ov002Duel *d=&gOv002_Duel;
    LegacyEvents *e=&gOv002_Chain;
    PcCommandQueue *q=&gOv002_CommandQueue;
    for(unsigned k=0;k<65536;k++){
        q->current.kind=k;
        q->active=1;
        PcCommandQueue expected=*q;
        expected.active=0;
        Ov002_CommandSeekMarker();
        CHECK(!memcmp(&expected,q,sizeof expected));
    }
    for(unsigned n=0;n<2048;n++){
        memset(d,0,sizeof *d);
        memset(e,0,sizeof *e);
        memset(q,0,sizeof *q);
        unsigned p=(n>>9)&1;
        d->turnPlayer=p;
        struct State state={.player=n>>10};
        Card card={.id=4007,.index=(n>>1)&255,.side=n&1};
        CHECK(Ov002_ReturnGraveCardToHandOrExtra(&state,p,&card)==1);
        CHECK(e->reactions.count==1 && e->reactions.kind[0]==0x1a);
        CHECK(e->reactions.value[0]==(0x400|(n&1023)));
    }
    CardData_Free();
    puts("65536 queue kind controls, 2048 grave return events");
}
