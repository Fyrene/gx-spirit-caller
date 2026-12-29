/* Compare every byte, including unopened packs and unrelated save fields.
 * The calendar inputs are test-controlled. Both sides use the real RNG. */
#include "day/day.h"
#include <string.h>
#define CHECK(x) do { if(!(x)){fprintf(stderr,"%d %s\n",__LINE__,#x);return 1;} } while(0)
static unsigned day,calendar,calls;
u16 SysWork_GetDay(void){calls=calls*5+1;return day;}
unsigned SysWork_GetTime(void){calls=calls*5+2;return 0x80;}
int SysWork_CheckFirstShip(void){calls=calls*5+3;return calendar&1;}
int SysWork_CheckSecondShip(void){calls=calls*5+4;return calendar&2;}

/* Reference views follow the DS declarations. gSaveState precedes gSave
 * by 16, data_0210593c and gSave_Packs are interior addresses. */
typedef struct { u8 unk,count; u16 pad; u32 words[4]; char rest[8]; } Entry;
static union {
    unsigned char raw[sizeof(Save)];
    struct { char pad[0x156c]; Entry rows[26]; } table;
    struct { char pad[0x156c]; struct { u8 kind,value,increment; char rest[25]; } entries[26]; } plan;
    struct { char pad[0x156c]; struct { u8 state,delay; char pad[18]; u32 start; u8 pad18,flag,pad1a[2]; } timers[26]; } update;
} image;
static struct { unsigned value,flags; } saveHeader;
static struct { unsigned short value,level; } level,delivery;
static struct { unsigned seed; } frame;
static void before(void){
    memcpy(image.raw,&gSave,sizeof gSave);
    memcpy(&saveHeader.value,image.raw+0x938-16,4);
    memcpy(&saveHeader.flags,image.raw+0xa74-16,4);
    memcpy(&level.value,image.raw+0x9f0+0x62,2);
    memcpy(&level.level,image.raw+0x9f0+0xf8,2);
    memcpy(&delivery.level,image.raw+0x9f0+0xa0,2);
    memcpy(&frame.seed,(const char*)&gSharedState+0x38,4);
}

#define gSaveState saveHeader
#define gSharedState frame
#define gSave_Packs image.table.rows
#define PackShop_GetPacksOnSale eur_sale
#define PackShop_SellSome eur_sell
#define PackShop_PlanDelivery eur_plan
#define Pack_DrawRarities eur_draw
#define PackShop_TakeDelivery eur_take
#define Pack_UpdateState eur_update
#include "review_packs_eur.inc"
#undef PackShop_GetPacksOnSale
#undef PackShop_SellSome
#undef PackShop_PlanDelivery
#undef Pack_DrawRarities
#undef PackShop_TakeDelivery
#undef Pack_UpdateState
#undef gSave_Packs
#undef gSharedState
#undef gSaveState

static unsigned trials;
#define COMPARE(reference,native) do { \
    before();calls=0;Runtime_SetRandomSeed(0x87654321);reference; \
    int next=rand();unsigned trace=calls; \
    calls=0;Runtime_SetRandomSeed(0x87654321);native; \
    CHECK(next==rand() && trace==calls); \
    CHECK(!memcmp(image.raw,&gSave,sizeof gSave));trials++; \
} while(0)
int main(void){
    memset(&gSave,0xa5,sizeof gSave);
    gSharedState.frame=0x3456789;
    for(calendar=0;calendar<4;calendar++)
    for(int chapter=0;chapter<=46;chapter++)
    for(int school=0;school<=30;school++){
        gSave.system.chapter=chapter;
        gSave.level=school;
        unsigned a,b;
        COMPARE(a=eur_sale(),b=PackShop_GetPacksOnSale());
        CHECK(a==b);
    }
    printf("%u sale masks\n",trials);
    for(int seed=0;seed<256;seed++){
        gSharedState.frame=(int)(seed*0x1020305u);
        for(int i=0;i<26;i++){
            SavedPack *p=gSave.packs+i;
            p->state=(seed+i)%5;
            p->stock=(seed+3*i)%51;
            p->delivery=0;
        }
        gSave.looks=(seed%3==0?3u:seed%3==1?14u:0u)<<20;
        gSave.spiritStates[2].level=gSave.spiritStates[13].level=(seed/3)%3;
        COMPARE(eur_sell(),PackShop_SellSome());
        COMPARE(eur_plan(),PackShop_PlanDelivery());
        COMPARE(eur_take(),PackShop_TakeDelivery());
    }
    for(int bonus=0;bonus<4;bonus++)
    for(int n=0;n<=26;n++)for(int stock=0;stock<=64;stock++){
        gSharedState.frame=stock*877+n;
        gSave.looks=bonus?14u<<20:0;
        gSave.spiritStates[13].level=bonus?bonus-1:0;
        if(n)gSave.packs[n-1].stock=stock;
        COMPARE(eur_draw(n),Pack_DrawRarities(n));
    }
    for(calendar=0;calendar<4;calendar++)for(int n=0;n<=26;n++)
    for(int state=0;state<5;state++)for(int delta=-1;delta<=29;delta++){
        day=100+delta;
        if(n){
            SavedPack *p=gSave.packs+n-1;
            p->state=state;
            p->stock=3;
            p->firstDay=100;
            p->unk19=0;
        }
        COMPARE(eur_update(n),Pack_UpdateState(n));
    }
    printf("%u pack comparisons\n",trials);
    return 0;
}
