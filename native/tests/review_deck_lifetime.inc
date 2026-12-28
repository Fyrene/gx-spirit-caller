#define DECK_LIFETIME
#include "tests/review_knight_mill.inc"

static unsigned seed[2];
static int pass,frames,limit;
static struct Frame {
    LegacyEvents events;
    Ov002Duel duel;
    PcCommandQueue queue;
    u32 flags;
} trace[360];
#define Ov002_QueueSendDeckTop pc_deck
#include "pc/trial/Ov002_QueueSendDeckTop.c"
#undef Ov002_QueueSendDeckTop
/* EUR DECK */
void Ov002_QueueSendDeckTop(int p,int n,int other,int flags){
    int first=other?0:7*mills;
    assert(!flags && n==(other?5:7+mills));
    if(!pass)pc_deck(p,n,other,flags);
    else eur_deck(p,n,other,flags);
    assert(E.primary_count==(unsigned)(first+(other?5:7)) && R.count==(unsigned)n);
    for(int j=0;j<n;j++){
        assert(R.kind[j]==28 && (R.value[j]>>16)==seed[p]);
        if(j<7)assert(E.entries[first+j].value==R.value[j]);
    }
}
static void check_frame(void){
    assert(frames<360);
    struct Frame *f=&trace[frames++];
    if(!pass){
        f->events=E; f->duel=D; f->queue=Q; f->flags=data_ov002_022cdc68;
        return;
    }
    assert(frames<=limit && f->flags==data_ov002_022cdc68);
    assert(!memcmp(&f->duel,&D,sizeof D));
    assert(!memcmp(&f->queue,&Q,sizeof Q));
    LegacyEvents copy=E;
    /* Stale records remain after both counts fall. Verify the entire
     * store including these copies, without altering the running duel. */
    for(int j=0;j<48;j++){
        PcTrigger *t=copy.entries+j;
        if(t->kind!=28)continue;
        assert(t->mode==2 && t->slot==14);
        assert((t->value>>16)==seed[t->side]);
        t->value&=65535;
    }
    for(int i=0;i<32;i++){
        if(copy.reactions.kind[i]!=28)continue;
        u32 *word=copy.reactions.value+i;
        assert((*word>>16)==seed[(*word>>9)&1]);
        *word&=65535;
    }
    assert(!memcmp(&f->events,&copy,sizeof copy));
}
static void complete(int p){
    frames=0;
    build(p,2);
    tick();
    assert(E.secondary_count==16 && E.entries[46].id==0x1771 && E.entries[47].id==0x1771);
    for(int i=0;i<300 && (E.chain_active || E.resolving);i++)tick();
    assert(!E.chain_active && !E.resolving && !E.secondary_count && !E.primary_count);
    for(int j=0;j<2;j++){
        assert(D.players[j].lifePoints==11000);
        assert(D.players[j].graveCount==(j==p?14u:7u));
        assert(D.players[j].deckCount==(j==p?26u:33u));
    }
    check_frame();
    assert(frames==266);
}
/* Resume at the Needle Worm resolver. Penguin Knight can return
 * the graveyard to the deck before or after the two placement tests. */
static void worm(int p,int reverse){
    frames=0;mills=0;
    memset(&D,0,sizeof D);memset(&E,0,sizeof E);memset(&Q,0,sizeof Q);
    data_ov002_022cd73c[1]=D.turnPlayer=1-p;
    data_ov002_022cdc68=0;
    D.phase=2;
    D.randomSeed=4;
    data_ov002_022cd744[p]=1;
    data_ov002_022cd744[1-p]=0;
    D.players[0].lifePoints=D.players[1].lifePoints=8000;
    D.players[1-p].slots[0]=(Ov002Slot){.card=word(1-p,1,0x11d8),.active=1};
    int ids[]={0x106d,0x1653,0x13e3,0x12a2,0x1309};
    D.players[p].deckCount=6;
    for(int i=0;i<5;i++)D.players[p].deck[i]=word(p,i+2,ids[reverse?4-i:i]);
    D.players[p].deck[5]=word(p,7,0xfa7);
    PcTrigger t={.id=0x11d8,.mode=1,.side=1-p,.index=3-p};
    E.result=128;
    assert(!pc_resolve_effect(&t,NULL));
    assert(Q.count==1 && Q.entries[0].number==((p<<15)|0x56));
    assert(Q.entries[0].kind==5 && Q.entries[0].flags==1);
    drain();
    assert(E.primary_count==5 && D.players[p].graveCount==5);
    for(int i=0;i<5;i++){
        assert(E.entries[i].id==ids[reverse?4-i:i] && E.entries[i].index==2*(i+2)+p);
    }
    tick();
    for(int i=0;i<160 && (E.chain_active || E.resolving);i++)tick();
    assert(!E.chain_active && !E.resolving && !E.secondary_count && !E.primary_count);
    assert(E.entries[34].id==0x13e3 && E.entries[34].target_count==1);
    assert(E.entries[34].target_slots[0]==(((3-p)<<5)|(1-p)));
    assert(D.players[p].lifePoints==9000 && !D.players[p].graveCount);
    assert(D.players[p].deckCount==(reverse?6u:4u));
    assert(D.players[p].slots[2].card.id==(reverse?0:0x1653));
    assert(D.players[p].slots[7].card.id==(reverse?0:0x13e3));
    check_frame();
    assert(frames==(reverse?75:81));
}
int main(int argc,char **argv){
    load_cards(argc,argv);
    unsigned total=0;
    for(int p=0;p<2;p++){
        seed[0]=seed[1]=0;
        pass=0;
        complete(p);
        limit=frames;
        pass=1;
        for(unsigned hi=0;hi<65536;hi++){
            seed[p]=hi;
            seed[1-p]=p?hi:65535-hi;
            complete(p);
            total++;
        }
        for(int side=0;side<2;side++)for(int bit=0;bit<16;bit++){
            seed[side]=1u<<bit;
            seed[1-side]=0;
            complete(p);
            total++;
        }
    }
    assert(total==131136);
    printf("Deck through 16 links, %u comparisons of %d frames\n",total,limit);
    total=0;
    for(int p=0;p<2;p++)for(int rev=0;rev<2;rev++){
        seed[0]=seed[1]=0;
        pass=0;
        worm(p,rev);
        limit=frames;
        pass=1;
        for(unsigned hi=0;hi<65536;hi++){
            seed[p]=hi;
            worm(p,rev);
            total++;
        }
    }
    assert(total==262144);
    printf("Deck through 5 links, %u comparisons in both orders\n",total);
}
