#include "duel_commands.h"
extern void eur_Ov002_QueueHandCardDeparture(int,Ov002CardWord *,int,int,int,int);
extern void Ov002_QueueSetSlotFlag(int,int,int,int),eur_Ov002_QueueSetSlotFlag(int,int,int,int);
static int hand_events(void){
    static const int ids[]={4000,0x14a5,0x16f9,0x1175,0x11bc,0x1653,0x1655,0x1793,0x1794,0x1799,
        0x1185,0x12a2,0x1309,0x13e3,0x1687,0x16f5,0x179a,0x17c5,0x1828,0x1946,0x19fe,
        0x1965,0x1966,0x1968,0x1969,0x1b3e,0x1b3f};
    unsigned hands=0,flags=0,triggered=0;
    Ov002Duel *d=&data_ov002_022cf16c;
    for(int p=0;p<2;p++) for(int own=0;own<2;own++) for(int mode=0;mode<=2;mode++)
    for(int active=0;active<2;active++) for(int bits=0;bits<8;bits++)
    for(unsigned n=0;n<sizeof ids/sizeof *ids;n++){
        unsigned copy=(n*31+bits*7)%127+1;
        int pos=bits&1?0:79;
        for(int pc=0;pc<2;pc++){
            reset();
            d->players[0].lifePoints=d->players[1].lifePoints=8000;
            d->players[p].handCount=pos+1;
            Ov002CardWord *card=&d->players[p].hand[pos];
            *card=(Ov002CardWord){.id=ids[n],.player=own,.index=copy};
            d->records[copy*2+own].id=ids[n];
            d->removeInstead=(bits>>2)&1;
            (pc?Ov002_QueueHandCardDeparture:eur_Ov002_QueueHandCardDeparture)
                (p,card,(bits&1)|((bits&2)<<11),14,active,mode);
            capture(pc?&actual:&expected);
        }
        CHECK(!memcmp(&actual,&expected,sizeof actual));
        CHECK(actual.queue.count && actual.events.reactions.count);
        triggered+=!!actual.events.primary_count;
        hands++;
    }
    for(int p=0;p<2;p++) for(int i=0;i<12;i++)
    for(int bit=0;bit<32;bit++) for(int value=0;value<2;value++) for(int old=0;old<2;old++){
        for(int pc=0;pc<2;pc++){
            reset();
            Ov002Slot *s=&d->players[p].slots[i];
            unsigned mask=1u<<bit;
            unsigned initial=0x5a5aa5a5u&~mask;
            s->flags=initial|((unsigned)old<<bit);
            (pc?Ov002_QueueSetSlotFlag:eur_Ov002_QueueSetSlotFlag)(p,i,bit,value);
            CHECK(s->flags==(initial|((unsigned)value<<bit)));
            CHECK(data_ov002_022ce950.count==(unsigned)(old!=value));
            capture(pc?&actual:&expected);
        }
        CHECK(!memcmp(&actual,&expected,sizeof actual));
        flags++;
    }
    printf("%u hand departures, %u with triggers, %u slot flags\n",hands,triggered,flags);
    return 0;
}
