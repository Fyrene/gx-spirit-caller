extern void eur_Ov002_QueueDependentDepartures(Ov002Slot *,int,int,int);
static int linked_departures(void){
    const int ids[]={0x12be,0x137d,0x16a2,0x1768,0x17b7,0x1a36,0x1a42,0x1a7e,0x1a9b,0x1b65,
        0x17bf,0x1366,0x1880,0x1881,0x19d7,0x12d3,0x15e6,0x1625,0x1468,0x1497,0x1498,0x1499,
        0x149a,0x17ad,0x17ae,0x17af,0x150e,0x1a2b,0x1a2c,0x1a2d,0x1a2e,0x1a7c,0x1a95,4000};
    unsigned tests=0,produced=0,multiple=0;
    for(unsigned n=0;n<sizeof ids/sizeof *ids;n++) for(int p=0;p<2;p++)
    for(int pos=0;pos<11;pos++) for(int t=0;t<32;t++){
        int mode=((t&7)<<1)|((t&8)?0x400000:0)|((t&16)?0x1000000:0);
        for(int pc=0;pc<2;pc++){
            reset();
            Ov002Duel *d=&data_ov002_022cf16c;
            d->turnPlayer=t&1;
            d->players[0].lifePoints=d->players[1].lifePoints=8000;
            d->leavingSlots=1u<<(16*p+pos);
            Ov002Slot *self=&d->players[p].slots[pos];
            self->card=(Ov002CardWord){.id=ids[n],.index=4,.player=p};
            self->chain=1;
            self->active=(t>>1)&1;
            self->flags=(t&4)?64:0;
            Ov002Slot *other=&d->players[1-p].slots[2];
            other->card=(Ov002CardWord){.id=t&8?0x19ed:4507,.index=6,.player=1-p};
            other->active=1;
            other->chain=2;
            d->nodes[2]=(Ov002Node){.kind=10,.pair=pos*256+p};
            d->nodes[1]=(Ov002Node){.kind=t%16,.pair=2*256+1-p,.next=t&16?255:0};
            d->nodes[255]=(Ov002Node){.kind=10,.pair=5*256+1-p};
            d->players[1-p].slots[5].card=(Ov002CardWord){.id=4000,.index=7,.player=1-p};
            if(pos>=5){
                int neighbor=pos==5?9:5;
                Ov002Slot *back=&d->players[p].slots[neighbor];
                back->active=1;
                back->card=(Ov002CardWord){.id=n<23?0x1468:0x17af,.index=8,.player=p};
                d->players[p].slots[3].card.id=0x17c7;
                d->players[p].slots[3].active=1;
            }
            (pc?Ov002_QueueDependentDepartures:eur_Ov002_QueueDependentDepartures)(self,p,pos,mode);
            capture(pc?&actual:&expected);
        }
        CHECK(!memcmp(&actual,&expected,sizeof actual));
        produced+=actual.queue.count>0;
        multiple+=actual.queue.count>1;
        tests++;
    }
    CHECK(multiple && multiple<produced && produced<tests);
    printf("%u dependent departures, %u queues with commands, %u multiple\n",tests,produced,multiple);
    return 0;
}
