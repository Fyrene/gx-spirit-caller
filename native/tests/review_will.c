/* Observe the four outgoing calls from the canonical Last Will object.
 * EUR 02217374..02217417. This test does not perform the summon. */
#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>
#include <string.h>
#include "../../src/overlay002/ov002_core.h"
_Static_assert(offsetof(struct Ov002Ce288, f_5a8)==0x5a8, "EUR state");
_Alignas(16) char gOv002_Chain[sizeof(struct Ov002Ce288)];
struct PcTrigger;
extern int pc_call_Ov002_ResolveLastWill(struct PcTrigger *);
static int owner, card, calls, state, follow;
static void *record;
#define CHECK(c) do { if (!(c)) { fprintf(stderr,"line %d flags %x phase %x\n",__LINE__,card^0xabcd,state); abort(); } } while (0)
void Ov002_AddPlayerEffect(int p,int id,int a,int b){
    CHECK(!follow && calls==0 && p==owner && id==card && a==1 && !b);
    ++calls;
}
void Ov002_ShowPrompt(int p,int msg){
    CHECK(!follow && calls==1 && p==owner && msg==0xa2);
    ++calls;
}
void Ov002_QueueRemoveSlotEffect(int p,int slot,int id,int zero){
    CHECK(follow && state==128 && calls==0 && p==owner && slot==11 && id==card && !zero);
    ++calls;
}
int Ov002_ResolveSummonFilteredDeckChoice(void *self){
    CHECK(follow && calls==(state==128) && self==record);
    ++calls;
    return card-32768;
}
int main(void){
    static const int phases[]={127,128,129,384};
    unsigned short buf[8]={0xdead,0xbeef,0,0,0xface,0xcafe};
    record=buf+2;
    for(unsigned i=0;i<4;i++){
        state=phases[i];
        memcpy(gOv002_Chain+0x5a8,&state,sizeof(state));
        for(int word=0;word<65536;word++){
            card=word^0xabcd;
            owner=word&1;
            follow=(word&0x3000)==0x2000 && (word&0xfc0)!=0x8c0;
            calls=0;
            buf[2]=card;
            buf[3]=word;
            unsigned short before[8];
            memcpy(before,buf,sizeof(buf));
            int result=pc_call_Ov002_ResolveLastWill(record);
            CHECK(result==(follow?card-32768:0));
            CHECK(calls==(follow?1+(state==128):2));
            CHECK(!memcmp(before,buf,sizeof(buf)));
        }
    }
    puts("Last Will EUR call boundary: 262144 combinations");
}
