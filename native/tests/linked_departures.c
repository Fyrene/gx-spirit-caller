/* Reuse the ordinary departure fixture, linking both production objects.
 * Compare the emitted words and transitions with the pre-migration port. */
#define GX_LINKED_DEPARTURES
#include "review_departure_bits.inc"

static void observe(FILE *out, u32 mask) {
    for(int i=0;i<trace.n;i++)
        if(trace.v[i][0]==14 || trace.v[i][0]==22)
            assert(!(trace.v[i][4]&mask));
    assert(fwrite(&trace.n,sizeof trace.n,1,out)==1);
    assert(fwrite(trace.v,sizeof trace.v[0],trace.n,out)==(unsigned)trace.n);
    trace=(Trace){0};
}

int main(int argc,char **argv){
    assert(argc==2);
    FILE *out=fopen(argv[1],"wb");
    assert(out);
    int transitions=0;
    for(int p=0;p<2;p++)for(scenario=0;scenario<256;scenario++){
        Ov002Player *player=&gOv002_Duel.players[p];
        for(int i=0;i<3;i++){
            player->slots[i].value=(scenario>>i)&1;
            player->slots[i].active=(scenario>>(i+1))&1;
            player->slots[i].card.index=i+1;
        }
        PcTrigger t={.side=p,.id=123,.target_slots={2<<5}},prev={0};
        gOv002_Chain=(struct Global){.state=128};pos=0;
        for(int i=0;i<14 && gOv002_Chain.state;i++){
            gOv002_Chain.state=pc_call_Ov002_ResolveMagicalHats(&t,scenario&1?&prev:NULL);
            observe(out,0xfffc0000u);
            assert(fwrite(&t,sizeof t,1,out)==1);
            assert(fwrite(&gOv002_Chain.state,sizeof(int),3,out)==3);
            transitions++;
        }
        assert(!gOv002_Chain.state);
        int ids[]={0x14a5,0x16f9,0x106d,0x1653,0x1655,0x1185,0x12a2,0x1309,0x13e3,0x1687,0x16f5,0x17c5,0x19fe,1};
        player->deckCount=14;
        for(int i=0;i<14;i++)player->deck[i]=(Ov002CardWord){.id=ids[i],.index=i,.player=p};
        Ov002_QueueSendDeckTop(p,scenario%17,scenario&1,(scenario>>1)&1);
        observe(out,0xffff0000u);
    }
    assert(!fclose(out));
    printf("Hats %d transitions, deck 512 departures\n",transitions);
}
