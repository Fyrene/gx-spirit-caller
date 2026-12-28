#include "game/ov008_core.h"
#include <stddef.h>
#include <stdio.h>
#include <string.h>
#define CHECK(x) do { if (!(x)) abort(); } while (0)
_Static_assert(sizeof(Pack)==0x34 && offsetof(PackShop,packs)==0x10 &&
               offsetof(Pack,luck)==0x28,"EUR pack layout");
PackShop gOv008_Shop;
OpeningPage gOv008_OpeningPage;
void eur_draw(u16 *,int);
static int row, rarity, owned, shared, draws;
int Ov008_GetBoughtPack(int n){ CHECK(n==7); return row; }
int Ov008_TakeCopyRarity(int n){ CHECK(n==7); return rarity; }
int Script_SetSharedValue(unsigned key,unsigned value){
    CHECK(key==SHARED_RARITY && shared==-1);
    shared=value;
    return 1;
}
int Card_WasObtained(int id){ return (owned >> (id%10)) & 1; }
int Ov008_ListPackCards(int r,int *out,int kinds){
    CHECK(r==row);
    int count=0;
    for(int i=0;i<6;i++){
        int id=10*(kinds&15)+i;
        if(!(kinds&CARDS_MISSING) || !Card_WasObtained(id)) out[count++]=id;
    }
    out[count]=0;
    return count;
}
int Ov008_Rand(void){
    static const int stream[]={0,0,1,1,2,2,3,4};
    CHECK(draws<8);
    return stream[draws++];
}
int main(void){
    unsigned count=0;
    PackShop expected;
    OpeningPage page;
    u16 first[5],second[5];
    int calls=0;
    for(row=0;row<26;row++) for(rarity=0;rarity<4;rarity++)
    for(owned=0;owned<64;owned++) for(int touched=0;touched<2;touched++)
    for(unsigned luck=0;luck<256;luck++){
        for(int pass=0;pass<2;pass++){
            memset(&gOv008_Shop,0xa5,sizeof expected);
            memset(&gOv008_OpeningPage,0,sizeof page);
            gOv008_OpeningPage.openAllTouched=touched;
            gOv008_Shop.packs[row].luck=0xabcd1200u|luck;
            shared=-1;
            draws=0;
            (pass?Ov008_DealCards:eur_draw)(pass?second:first,7);
            CHECK(shared==(touched?-1:rarity));
            if(!pass){
                memcpy(&expected,&gOv008_Shop,sizeof expected);
                memcpy(&page,&gOv008_OpeningPage,sizeof page);
                calls=draws;
            }
        }
        CHECK(calls==draws && !memcmp(first,second,sizeof first));
        CHECK(!memcmp(&expected,&gOv008_Shop,sizeof expected));
        CHECK(!memcmp(&page,&gOv008_OpeningPage,sizeof page));
        count++;
    }
    printf("shop draws %u\n",count);
}
