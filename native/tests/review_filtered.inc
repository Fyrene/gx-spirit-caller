/* Hand selection and multi-slot requests share a stored EUR filter ID. */
extern int func_ov002_02275c28(void);
extern unsigned Card_GetIcon(int);
static int filtered_requests(int bound){
    PcMenu *m=pc_menu_state();
    Ov002Duel *d=&data_ov002_022cf16c;
    PcCommandQueue *q=&data_ov002_022ce950;
    Ov002Selection *s=&data_ov002_022cd300;
    int spell=0;
    for(int id=4000;id<bound;id++){
        if(Card_GetType(id)==22 && Card_GetIcon(id)==4){spell=id;break;}
    }
    CHECK(spell && Card_GetType(0x1316)==23);
    for(int p=0;p<2;p++){
        data_ov002_022cd744[p]=0;
        data_ov002_022cd73c.local=p;
        *m=(PcMenu){0};
        *q=(PcCommandQueue){0};
        *d=(Ov002Duel){.requestPlayer=p};
        d->requestValues[1]=4507;
        Ov002Player *r=&d->players[p];
        r->handCount=2;
        r->hand[0].id=4007;
        r->hand[1]=(Ov002CardWord){.id=4507,.index=17,.player=1-p};
        CHECK(!func_ov002_0226bfa8(p,0x16d3) && d->requestState==1);
        CHECK(d->selectionKind==7 && d->selectionFilter==0x0226be44);
        CHECK(!func_ov002_0226be44(p,11,0) && func_ov002_0226be44(p,11,1)==0x800);
        char out[256];
        expand(out,DialogText_Get(0x60),'s',Card_GetName(4507));
        CHECK(!check_tiles(out));
        d->selectedAction=11;
        d->selectionDone=1;
        d->selectedIndex=1;
        CHECK(!func_ov002_0226bfa8(p,0x16d3) && d->replyValues[0]==1 &&
              d->replyValues[1]==35-p);
        CHECK(!func_ov002_0226bfa8(p,0x16d3) && func_ov002_0226bfa8(p,0x16d3));
        CHECK(q->count && q->entries[q->count-1].id==35-p);
        for(int k=0;k<3;k++){
            int n=k==2?2:3;
            *m=(PcMenu){0};
            *q=(PcCommandQueue){0};
            *d=(Ov002Duel){.turnPlayer=1-p};
            *s=(Ov002Selection){.player=p,.card=k==2?0x19c8:0x19a3+k};
            for(int i=0;i<3;i++){
                Ov002Slot *slot=&r->slots[5+2*i];
                slot->active=1;
                slot->card=(Ov002CardWord){.id=k==1?spell:0x1316,.index=5+i,.player=p};
            }
            for(int i=0;i<n;i++){
                CHECK(!func_ov002_02275c28() && s->phase==1 && s->count==i);
                CHECK(d->selectionFilter==0x02275ab4 && d->selectionKind==7);
                CHECK(func_ov002_02275ab4(p,5,2*i)==0x800);
                if(i) CHECK(!func_ov002_02275ab4(p,5,0));
                d->selectedPlayer=p;
                d->selectedArea=5;
                d->selectedIndex=2*i;
                d->selectionDone=1;
                d->selectedAction=11;
                CHECK(!func_ov002_02275c28() && s->list[i]==(p|((5+2*i)<<8)));
            }
            CHECK(s->phase==10 && !func_ov002_02275c28() && s->phase==11 && !s->count);
            CHECK(func_ov002_02275c28()==1);
            int found=0;
            for(unsigned i=0;i<q->count;i++){
                PcCommand c=q->entries[i];
                if(c.number!=0x40) continue;
                CHECK(c.kind==(p|((5+2*found)<<1)) && (c.id&63)==(p|28));
                found++;
            }
            CHECK(found==n);
        }
    }
    *m=(PcMenu){0};
    *q=(PcCommandQueue){0};
    *d=(Ov002Duel){0};
    *s=(Ov002Selection){0};
    data_ov002_022cd73c.local=0;
    return 0;
}

_Static_assert(offsetof(Ov002Duel,selectedPlayer)==0x1d70 &&
    offsetof(Ov002Duel,selectedArea)==0x1d74 && offsetof(Ov002Duel,selectedIndex)==0x1d78 &&
    offsetof(Ov002Duel,requestPlayer)==0x1d94 && offsetof(Ov002Duel,requestState)==0x1d9c &&
    offsetof(Ov002Duel,requestValues[3])==0x1da6 && offsetof(Ov002Duel,replyValues[2])==0x1db4 &&
    sizeof(Ov002Player)==0x868 && offsetof(Ov002Player,slots)==0x30 &&
    sizeof(Ov002Slot)==20 && offsetof(Ov002Slot,active)==8,"request rows");
#include "game/ov002_battle.h"
_Static_assert(offsetof(Ov002Battle,player)==0 && offsetof(Ov002Battle,slot)==28,"attack target");
static int filtered_tributes(void){
    PcMenu *m=pc_menu_state();
    Ov002Duel *d=&data_ov002_022cf16c;
    PcCommandQueue *q=&data_ov002_022ce950;
    static const int cards[]={0x12dc,0x139c,0x142a,0x18b5,0x1516,0x151a,0x1544,0x15f3,0x16df,0x198e};
    static const int filter[]={0x0226c584,0x0226c930,0x0226c5f4,0x0226c5f4,0x0226c7cc,
        0x0226c6a8,0x0226c6a8,0x0226c6a8,0x0226c884,0x0226c708};
    for(int p=0;p<2;p++){
        data_ov002_022cd744[p]=0;
        data_ov002_022cd73c.local=p;
        for(int i=0;i<10;i++){
            *m=(PcMenu){0};
            *d=(Ov002Duel){.requestPlayer=p};
            *q=(PcCommandQueue){0};
            CHECK(!func_ov002_0226c988(p,cards[i],0));
            CHECK(d->selectionKind==7 && d->selectionFilter==filter[i] && d->requestState==1);
            d->selectionDone=1;
            d->selectedAction=0;
            CHECK(!func_ov002_0226c988(p,cards[i],0) && !d->requestState);
            d->requestValues[1]=3;
            *m=(PcMenu){0};
            CHECK(!func_ov002_0226c988(p,cards[i],3));
            if(i==1) CHECK(gOv002_Battle.player==1-p && gOv002_Battle.slot==3);
            d->selectionDone=1;
            d->selectedAction=11;
            d->selectedPlayer=p;
            d->selectedArea=0;
            d->selectedIndex=4;
            d->players[p].slots[4].card=(Ov002CardWord){.id=4002,.index=255,.player=1-p};
            CHECK(!func_ov002_0226c988(p,cards[i],3) && d->requestState==2);
            CHECK(d->replyValues[0]==(p|0x400) && d->replyValues[1]==511-p);
            CHECK(func_ov002_0226c988(p,cards[i],3)==1);
        }
        for(int x=0;x<2;x++) for(int y=0;y<=10;y++) for(int gate=0;gate<4;gate++){
            *d=(Ov002Duel){.requestPlayer=p};
            Ov002Slot *r=&d->players[x].slots[y];
            r->card.id=gate==0?0:gate==1?0x1315:4002;
            r->active=gate==2?0:1;
            CHECK(func_ov002_0226c708(x,y,0)==((x==p && y<5 && gate==3)?0x800:0));
        }
        for(int count=0;count<=2;count++) for(int slot=0;slot<5;slot++){
            *m=(PcMenu){0};
            *d=(Ov002Duel){.requestPlayer=p};
            *q=(PcCommandQueue){0};
            int next=(slot+1)%5;
            d->requestValues[0]=0xffff;
            d->requestValues[1]=count;
            d->replyValues[3]=0x1234;
            CHECK(func_ov002_0226c368(p,0xffff,count)==1);
            for(int i=0;i<5;i++){
                Ov002Slot *r=&d->players[p].slots[i];
                r->active=1;
                r->card=(Ov002CardWord){.id=4002,.player=p,.index=i+1};
            }
            CHECK(!func_ov002_0226c368(p,0xffff,count) && d->requestState==1);
            for(int i=0;i<(count?count:1);i++){
                int k=i?next:slot;
                CHECK(!func_ov002_0226c368(p,0xffff,count) && d->requestState==2);
                CHECK(d->selectionFilter==0x0226c2b8 && func_ov002_0226c2b8(p,k,0)==0x800);
                d->selectionDone=1;
                d->selectedAction=11;
                d->selectedPlayer=p;
                d->selectedIndex=k;
                CHECK(func_ov002_0226c368(p,0xffff,count)==!count);
                CHECK(!func_ov002_0226c2b8(p,k,0) && !d->replyValues[2-p] &&
                      d->replyValues[1+p]==((1<<slot)|(1<<k)) && d->replyValues[3]==0x1234);
                if(!count) CHECK(d->replyValues[0]==(p|(k<<8)));
                else CHECK(!func_ov002_0226c368(p,0xffff,count) &&
                      d->requestState==(i+1<count?1:4));
            }
        }
    }
    *m=(PcMenu){0};
    *q=(PcCommandQueue){0};
    *d=(Ov002Duel){0};
    data_ov002_022cd73c.local=0;
    puts("20 filter entries and cancellations, 176 slot gates, 30 tribute requests");
    return 0;
}

#include "links/ritual.h"
static int ritual_field(void){
    LegacyEvents *e=&data_ov002_022ce288;
    Ov002Duel *d=&data_ov002_022cf16c;
    PcCommandQueue *q=&data_ov002_022ce950;
    for(int p=0;p<2;p++) for(int i=0;i<5;i++){
        *e=(LegacyEvents){.result=0x64,.list_start=127};
        *d=(Ov002Duel){.turnPlayer=p};
        *q=(PcCommandQueue){0};
        PcTrigger t={.id=0x1245,.side=p,.slot=6,.ritual_index=1,.ritual_count=1};
        Ov002Slot *r=&d->players[p].slots[i];
        r->card=(Ov002CardWord){.id=4007,.player=p,.index=2};
        r->active=1;
        d->records[4+p].id=4007;
        e->list_ring[127]=4+p;
        CHECK(pc_resolve_effect(&t,NULL)==0x63);
        int found=0;
        for(unsigned j=0;j<q->count;j++){
            PcCommand c=q->entries[j];
            if(c.number!=(0x46|(p<<15))) continue;
            CHECK(c.kind==i && c.id==14 && c.flags==4+p);
            found++;
        }
        CHECK(found==1 && t.ritual_index==1 && t.ritual_count==1);
    }
    *e=(LegacyEvents){0};
    *d=(Ov002Duel){0};
    *q=(PcCommandQueue){0};
    puts("10 ritual field offerings through the resolver");
    return 0;
}
