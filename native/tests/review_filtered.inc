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
