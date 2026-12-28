/* Exercise the archived EUR reader across the five inline words and the
 * 128-word overflow ring. Use distinct neighbours and all high bits. */
#include "list_owner.h"
#include <stddef.h>
#include <stdio.h>
#include <string.h>

struct node { char _pad[8]; u16 arr8[5]; u16 f18; };
extern u16 Ov002_GetTargetSlot(struct node *,int);
extern u16 data_ov002_022ce720[128];
_Static_assert(offsetof(struct node,arr8)==8 && offsetof(struct node,f18)==18,
               "EUR target words");
_Static_assert(offsetof(LegacyEvents,list_ring)==0x498,"022ce720 - 022ce288");
#define CHECK(x) do { if(!(x)) { fprintf(stderr,"target ring: %d\n",__LINE__);return 1; } } while(0)
static unsigned expected(unsigned word)
{
    return (word&1)+256*((word/2)%16);
}
int main(void)
{
    struct node rec={0};
    LegacyEvents *events=&data_ov002_022ce288;
    unsigned checks=0;
    CHECK(&events->list_ring[0]==&data_ov002_022ce720[0]);
    for(unsigned v=0;v<=65535;v++){
        for(unsigned j=0;j<5;j++) rec.arr8[j]=(u16)(v+j);
        for(unsigned j=0;j<5;j++){
            CHECK(Ov002_GetTargetSlot(&rec,j)==expected(v+j));
            checks++;
        }
    }
    for(unsigned pass=0;pass<512;pass++){
        for(unsigned i=0;i<128;i++) events->list_ring[i]=(u16)(128*pass+i);
        rec.f18=(pass*37)%128;
        for(unsigned index=5;index<133;index++){
            unsigned pos=(rec.f18+index-5)%128;
            CHECK(Ov002_GetTargetSlot(&rec,index)==expected(128*pass+pos));
            checks++;
        }
    }
    printf("%u target reads, five inline words and 128 ring positions\n",checks);
    return 0;
}
