extern void eur_Ov002_HandleSlotDepartureEffects(DepartureEvent,Ov002Slot *,int,u32);
extern unsigned short Card_GetIndex(int);
static int departure_effects(void){
    unsigned matches[2]={0},triggers[2]={0},commands[2]={0};
    for(int id=4000;id<7040;id++) for(int m=0;m<40;m++){
        int mapped=Card_GetIndex(id)!=0;
        int p=m&1,owner=(m>>1)&1,slot=(m*3)%10;
        int kind=m<16?14:m<24?15:m<32?13:11;
        for(int pc=0;pc<2;pc++){
            reset();
            Ov002Duel *d=&gOv002_Duel;
            d->phase=(m>>3)&1;
            d->turnPlayer=(m>>2)&1;
            d->players[0].lifePoints=d->players[1].lifePoints=8000;
            Ov002Player *player=&d->players[p];
            Ov002Slot *self=&player->slots[slot];
            self->card=(Ov002CardWord){.id=id,.player=owner,.index=41,.used=m==13};
            self->active=(m>>2)&1;
            self->value=1;
            self->counter=id==0x15bd?p:6;
            self->flags=m&8?0x20:0x2000000;
            if(id==0x164f || id==0x1668){
                self->chain=1;
                d->nodes[1]=(Ov002Node){.pair=id,.value=73,.next=255};
                d->nodes[255]=(Ov002Node){.pair=id,.value=257};
            }
            int key=82+owner;
            d->records[key].id=id;
            gOv002_Battle.sides[1].packed=m&4?key:key+1;
            gOv002_Battle.sides[0].type=1;
            gOv002_Battle.sides[1].type=17;
            gOv002_Battle.unk24=m&4?id:0;
            player->graveCount=(m&4)?110:2;
            player->handCount=(m&8)?80:2;
            player->grave[player->graveCount-1]=(Ov002CardWord){.id=0x18ec,.player=p,.index=5,.used=m&1};
            player->hand[player->handCount-1]=(Ov002CardWord){.id=0x18ec,.player=p,.index=6};
            DepartureEvent event={.b={.id=key,.side=p,.index=slot,.kind=kind,.other=p^(m&1),
                .f15=m%5!=0,.f16=(m>>1)&1,.f17=self->active,.f23=m%7==0}};
            u32 flags=((u32)(m&15)<<19)|(m&16?0x1000:0);
            (pc?Ov002_HandleSlotDepartureEffects:eur_Ov002_HandleSlotDepartureEffects)(event,self,m&1?id:0x1316,flags);
            capture(pc?&actual:&expected);
        }
        if(memcmp(&actual,&expected,sizeof actual)){
            fprintf(stderr,"departure difference id=%x mode=%d\n",id,m);
            return 1;
        }
        matches[mapped]++;
        triggers[mapped]+=actual.events.primary_count!=0;
        commands[mapped]+=actual.queue.count!=0;
    }
    for(int i=0;i<2;i++)
        printf("mapped=%d: %u effect rows, %u primary lists, %u command queues\n",
               i,matches[i],triggers[i],commands[i]);
    CHECK(matches[1]==1459*40 && triggers[1] && commands[1]);
    return 0;
}
