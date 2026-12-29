/* Feed packed EUR player rows, including a changing grave bound. */
#include "game/ov002_duel.h"
#include <stddef.h>
#include <stdio.h>
#include <string.h>
#define CHECK(x) do { if(!(x)){fprintf(stderr,"%d %s\n",__LINE__,#x);return 1;} } while(0)
extern int Ov002_CountInDeck(int,int),Ov002_CountUnusedInGraveWithoutPlayerEffect(int,int);
extern int Ov002_CountInGraveWhere(int,int (*)(int)),Ov002_AiCountEnabledMonstersByTest(int,int (*)(int));
#define Card_HasSameName reference_name
#include "../../src/main/Card_HasSameName.c"
_Static_assert(sizeof(Ov002Player)==0x868 && sizeof(Ov002CardWord)==4,"row stride");
_Static_assert(offsetof(Ov002Player,deck)==0x260 && offsetof(Ov002Player,grave)==0x418,"piles");
_Static_assert(offsetof(Ov002Player,slots)==0x30 && sizeof(Ov002Slot)==20,"field");
_Static_assert(sizeof(Ov002Node)==8 && offsetof(Ov002Duel,nodes)==0x14e4,"effects");
static void put(unsigned offset, unsigned word){
    memcpy((unsigned char *)&gOv002_Duel+offset,&word,4);
}
static int seen[112],calls;
static unsigned limit,replacement;
static int visit(int id){
    if(calls<112) seen[calls]=id;
    if(++calls==1 && limit) put(limit,replacement);
    return id&1?-7:0;
}
static int piles(unsigned side){
    unsigned base=(side&1)*0x868;
    for(int n=0;n<=80;n++){
        put(base+0x10,n);
        int expected=0;
        for(int i=0;i<80;i++){
            int id=i%3==0?0xfa6:i%3==1?0xfa7:4507;
            put(base+0x260+i*4,0xffffe000u|id);
            if(i<n) expected+=reference_name(id,0xfa6);
        }
        CHECK(Ov002_CountInDeck(side,0xfa6)==expected);
        CHECK(Ov002_CountInDeck(side,4507)==n-expected);
    }
    for(int i=0;i<110;i++) put(base+0x418+i*4,0xffffe000u|(4100+i));
    for(unsigned n=0;n<=110;n++) for(unsigned to=0;to<=110;to++){
        put(base+0x14,n);
        limit=base+0x14; replacement=to; calls=0;
        int visits=n?(to?(int)to:1):0;
        CHECK(Ov002_CountInGraveWhere(side,visit)==visits/2);
        CHECK(calls==visits);
        for(int i=0;i<calls;i++) CHECK(seen[i]==4100+i);
    }
    limit=0;
    put(base+0x30+11*20+8,1u<<16);
    put(0x14e4+8,4507|(6u<<16));
    put(0x14e4+16,4507|(5u<<16));
    for(unsigned key=0;key<512;key++){
        put(0x14e4+12,((key+1)%512)|(2u<<16));
        put(0x14e4+20,key);
        int count=0;
        for(unsigned n=0;n<=110;n++){
            if(n){
                unsigned copy=(key+n%3)%512;
                unsigned id=n%7?4507:5418,used=n%5==0;
                unsigned packed=id|((copy&1)<<13)|(used<<21)|((copy>>1)<<22)|0xc01fc000u;
                put(base+0x418+4*(n-1),packed);
                count+=id==4507 && !used && copy!=key;
            }
            put(base+0x14,n);
            CHECK(Ov002_CountUnusedInGraveWithoutPlayerEffect(side,4507)==count);
        }
    }
    return 0;
}
static int field(unsigned side){
    unsigned first=(side&1)*0x868+0x30;
    for(int i=0;i<5;i++) put(first+20*i,4507+i);
    for(unsigned h=0;h<=65535;h++) for(unsigned mask=0;mask<8;mask++){
        int ids[5],n=0,total=0;
        for(unsigned i=0;i<5;i++){
            unsigned active=(h+3*i)&65535;
            unsigned bits=(mask+i)%8;
            put(first+20*i+8,active);
            put(first+20*i+16,((bits&4)<<4)|((bits&3)<<1));
            if(active && (active!=1 || !bits)){
                ids[n++]=4507+i;
                total+=(4507+i)&1;
            }
        }
        calls=0;
        CHECK(Ov002_AiCountEnabledMonstersByTest(side,visit)==total && calls==n);
        CHECK(!memcmp(ids,seen,n*sizeof *ids));
    }
    return 0;
}
int main(void){
    for(unsigned side=0;side<4;side++){
        memset(&gOv002_Duel,0,sizeof gOv002_Duel);
        CHECK(!piles(side));
        CHECK(!field(side));
    }
    puts("648 deck counts, 49284 callback bounds, 227328 grave chains, 2097152 field scans");
    return 0;
}
