/* EUR target append and slot filters. Treat trigger bytes as the oracle
 * output format, independent of the host bitfield declarations. */
#include "links/trigger_actions.h"
#include "links/slot_selection.h"
#include <stdio.h>
#include <stddef.h>
#include <string.h>
_Static_assert(sizeof(PcTrigger)==24 && offsetof(PcTrigger,target_slots)==8,"EUR");
_Static_assert(sizeof(((PcTrigger*)0)->target_slots)==10,"five selectable targets");
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"line %d %s\n",__LINE__,#x); return 1; } } while (0)
int main(void){
    PcTrigger t[3];
    unsigned char expected[72];
    Ov002Duel *d=&gOv002_Duel;
    int writes=0,filters=0;
    for(unsigned i=0;i<8;i++)
    for(unsigned copy=0;copy<256;copy++)
    for(unsigned slot=0;slot<11;slot++)
    for(unsigned side=0;side<2;side++){
        d->players[side].slots[slot].card=(Ov002CardWord){.id=5019,.index=copy/2,.player=copy%2};
        unsigned kind=(copy+side+slot)%4;
        d->records[copy].count=kind;
        for(unsigned op=0;op<3;op++){
            for(unsigned k=0;k<72;k++)expected[k]=(unsigned char)(k*17+copy);
            expected[31]=i;
            memcpy(t,expected,sizeof t);
            unsigned value;
            if(op==0){
                value=(copy*257)^slot;
                Ov002_AppendEffectChoice(t+1,value);
            }else if(op==1){
                value=side+2*slot+32*copy+16384*kind;
                Ov002_StoreFieldTargetCopy(t+1,side,slot);
            }else{
                value=side+2*slot+32*(511-copy);
                Ov002_StoreListTargetCopy(t+1,side,slot,511-copy);
            }
            expected[31]++;
            expected[32+2*i]=value&255;
            expected[33+2*i]=value>>8;
            CHECK(!memcmp(t,expected,sizeof t));
            writes++;
        }
    }
    memset(d,0,sizeof *d);
    PcFit *last=pc_slot_filter(0x022423dc),*front=pc_slot_filter(0x02243d28),
          *back=pc_slot_filter(0x02244b08);
    CHECK(last && front && back);
    for(int count=0;count<=5;count++)
    for(int hit=-1;hit<5;hit++)
    for(int owner=0;owner<2;owner++)
    for(int side=0;side<2;side++)
    for(int slot=0;slot<10;slot++)
    for(int occupied=0;occupied<=1;occupied++){
        PcTrigger r={.location=owner,.target_count=0xc5,.target_base=count,.extra=0xdead};
        for(int k=0;k<5;k++)r.target_slots[k]=k==hit?side+256*slot:0xef00+k;
        PcTrigger before=r;
        d->players[side].slots[slot].card.id=occupied?5019:0;
        int other=side!=owner && !occupied && !(hit>=0 && hit<count);
        CHECK(last(&r,side,slot)==(!occupied && slot<5 && (!count || hit!=count-1)));
        CHECK(front(&r,side,slot)==(other && slot<5));
        CHECK(back(&r,side,slot)==(other && slot>=5));
        CHECK(!memcmp(&r,&before,sizeof r));
        filters+=3;
    }
    printf("%d target writes, %d filter calls\n",writes,filters);
}
