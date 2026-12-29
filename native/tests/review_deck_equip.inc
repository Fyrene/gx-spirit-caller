extern int pc_power(PcTrigger *,PcTrigger *);
extern int pc_call_eur_power(PcTrigger *,PcTrigger *);
static int calls,keep;
int pc_call_Ov002_ResolveCollectedPower(PcTrigger *t,PcTrigger *prev){
    int p=1-D.turnPlayer;
    assert(t==E.entries+32 && t->id==0x148d && !prev);
    assert(D.players[p].slots[7].card.id==0x13e3);
    assert(!(D.players[p].slots[7].flags&6));
    assert(calls<4-keep);
    int expected[]={127,127,126,0};
    int result=pass?pc_call_eur_power(t,prev):pc_power(t,prev);
    assert(result==expected[calls+(keep && calls>0)]);
    calls++;
    return result;
}
static void follow(int p,int reverse){
    calls=0;
    worm(p,reverse);
    extern int Ov002_CanActivateCollectedPower(void);
    extern int Ov002_GetSlotLinkKind(int,int,int,int);
    assert(Ov002_CanActivateCollectedPower()==!reverse);
    for(int k=0;k<16 && R.running;k++)tick();
    assert(!R.running);
    D.players[1-p].slots[5]=(Ov002Slot){.card=word(1-p,8,0x148d)};
    assert(!!Ov002_CanActivateSlotAgainstEffect(1-p,1-p,5,NULL)==!reverse);
    if(!reverse){
        assert(!(D.players[p].slots[7].flags&6));
        assert(Ov002_GetSlotLinkKind(1-p,0,p,7)==10);
        D.selectionPlayer=1-p;
        Ov002_RecordSelectedAction(1-p,5,0,3);
        pc_field_effect(NULL);
        drain();
        assert(E.primary_count==1);
        for(int k=0;k<50;k++){
            if(k==6){
                assert(E.chain_step==5 && E.entries[32].id==0x148d);
                Ov002_RecordSelectedAction(keep?1-p:p,keep?0:2,0,11);
            }
            if((E.chain_step==12 || E.chain_step==14) && R.reserved==2)D.dialogResult=0;
            tick();
            if(!E.chain_active&&!E.resolving&&!E.primary_count)break;
        }
        assert(Ov002_GetSlotLinkKind(p,2,p,7)==(keep?0:10));
        assert(Ov002_GetSlotLinkKind(1-p,0,p,7)==(keep?10:0));
    }
    assert(!E.chain_active&&!E.resolving&&!E.primary_count&&!E.secondary_count);
    assert(calls==(reverse?0:4-keep));
    check_frame();
}
int main(int argc,char **argv){
    load_cards(argc,argv);
    (void)complete;
    for(int p=0;p<2;p++)for(int rev=0;rev<2;rev++)for(keep=0;keep<=!rev;keep++){
        pass=0;
        follow(p,rev);
        limit=frames;
        pass=1;
        follow(p,rev);
        assert(frames==limit);
    }
    puts("Collected Power after Needle Worm, both sides and orders");
    return 0;
}
