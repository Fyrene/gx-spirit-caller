#include "list_owner.h"
#include <stdio.h>
#include <string.h>
extern void eur_primary(u32,int), eur_secondary(u32,int,void *);
extern void func_ov002_021e311c(u32,int),func_ov002_021e3354(u32,int,void *);
extern void eur_insert(int,u32,int,u32),func_ov002_021e2e80(int,u32,int,u32);
extern PcTrigger data_ov002_022ce588[];
_Static_assert(offsetof(LegacyEvents,reactions.kind)==0x5dc &&
               offsetof(LegacyEvents,reactions.value)==0x5fc,"EUR reaction arrays");
#define CHECK(x) do { if(!(x)){ fprintf(stderr,"pair line %d: %s\n",__LINE__,#x); return 1; } } while(0)
int main(void){
    LegacyEvents *e=&data_ov002_022ce288, before, expected;
    CHECK(e->entries+32==data_ov002_022ce588);
    unsigned pairs=0, inserts=0;
    PcTrigger prev={.id=4507};
    for(int path=0;path<3;path++) for(unsigned n=0;n<=32;n++)
    for(int lp=3000;lp<=3001;lp++) for(unsigned k=0;k<64;k++){
        *e=(LegacyEvents){0};
        unsigned side=k&1;
        data_ov002_022cf16c.players[1-side].lifePoints=lp;
        data_ov002_022cf16c.players[side].lifePoints=6000-lp+1;
        u32 packed=(side<<31)|(k<<25)|((k&2)<<23)|((k&28)<<19)|((31-k%32)<<16)|0x1460;
        int idx=2+k*8;
        e->reactions.count=n;
        for(unsigned j=0;j<n;j++){
            e->reactions.kind[j]=(j==n-1 && k<32)?0x23:0x41+j;
            e->reactions.value[j]=0xcdef0000u+j;
        }
        void *q=path==2?&prev:NULL;
        before=*e;
        if(path) eur_secondary(packed,idx,q); else eur_primary(packed,idx);
        expected=*e;
        *e=before;
        if(path) func_ov002_021e3354(packed,idx,q); else func_ov002_021e311c(packed,idx);
        CHECK(!memcmp(&expected,e,sizeof expected));
        CHECK(e->secondary_count==(path!=0) && e->primary_count==(path==0));
        PcTrigger t=e->entries[path?32:0];
        CHECK(t.id==0x1460 && t.copy==idx && t.side==side);
        CHECK(t.value==(!n?0:((k&12) || lp>3000)?0xcdef0000u:k<32?0xcdef0000u+n-1:0));
        pairs++;
    }
    for(int sec=0;sec<2;sec++) for(unsigned n=0;n<(sec?16u:48u);n++)
    for(unsigned k=0;k<512;k++){
        *e=(LegacyEvents){0};
        if(sec) e->secondary_count=n; else e->primary_count=n;
        memset(e->entries,0xa5,sizeof e->entries);
        u32 word=(k*0x9e370000u)|0x1460;
        int idx=2+k;
        if(n && (k&1)){
            e->entries[n-1].id=0x1460;
            e->entries[n-1].copy=idx;
        }
        before=*e;
        eur_insert(sec,word,idx,~word);
        expected=*e;
        *e=before;
        func_ov002_021e2e80(sec,word,idx,~word);
        CHECK(!memcmp(&expected,e,sizeof expected));
        inserts++;
    }
    printf("%u EUR reaction pairs and %u in-capacity insertions\n",pairs,inserts);
}
