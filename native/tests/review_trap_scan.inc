#undef NDEBUG
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "battle/move.h"
#define D gOv002_Duel
Ov002Duel D;
/* FIND */
Row gOv002_SavedBattleSlots[2];
int gOv002_Battle[9];
static void check_locations(void){
    assert(Ov002_FindCard(24)==0x1000);
    for(int s=0;s<2;s++)for(int k=12;k<=15;k++){
        memset(&D,0,sizeof D);
        Ov002Player *r=&D.players[s];
        Ov002CardWord *cards[]={r->extra,r->deck,r->grave,r->removed};
        r->extraCount=r->deckCount=r->graveCount=r->removedCount=1;
        cards[k-12]->id=0x1472; cards[k-12]->index=12;
        assert((u16)Ov002_FindCard(24)==(k*256+s));
    }
}
static int mutate,trap,side,zone,wrong,freezone,icon,result;
typedef struct {int n,e[64][6];} Log;
static Log calls;
static int mark(int op,int a,int b,int c,int d,int e){
    int row[]={op,a,b,c,d,e};
    assert(calls.n<64);
    memcpy(calls.e[calls.n++],row,sizeof row);
    return 0;
}
static unsigned observed(void *p,unsigned mask,int kind,int flags){
    u16 fields[3];
    memcpy(fields,p,6);
    mark(1,mask,kind,flags,fields[0]|(fields[1]<<16),fields[2]);
    if(mutate && !flags){
        unsigned char *at=(unsigned char *)&D.players[mask>>16?1:0]+0x40+20*kind;
        u32 v;
        memcpy(&v,at,4); v^=1u<<20; memcpy(at,&v,4);
    }
    return result?mask:0;
}
u32 Ov002_MoveSlotsByEffect(Card021c1e44 *p,u32 m,int k,int f){return observed(p,m,k,f);}
unsigned Card_GetIcon(int id){mark(2,id,0,0,0,0);return icon;}
int Ov002_GetSlotEffectValue(int s,int j,int id){
    mark(3,s,j,id,0,0);
    return (s^wrong)|(zone<<8);
}
int Ov002_IsTrapMonster(int s,int j){
    mark(4,s,j,0,0,0);
    return (s==side && j==trap) || trap==5;
}
int Ov002_FindFreeSpellZone(int s){mark(5,s,0,0,0,0);return freezone;}
void Ov002_QueueAddSlotEffect(int s,int j,u16 id,int k,u16 v){mark(6,s,j,id,k,v);}
void Ov002_QueueRemoveSlotEffect(int s,int j,int id,int k){mark(7,s,j,id,k,0);}
int Ov002_SendSlotToGraveByCardId(int s,int j,int a,u16 b){return mark(8,s,j,a,b,0);}
void Ov002_QueueCommand(u16 s,u16 j,u16 a,u16 b){mark(9,s,j,a,b,0);}
/* FLAGS */
/* SOURCE */
int main(void){
    check_locations();
    int equal=0,different=0;
    for(side=0;side<2;side++)for(trap=0;trap<=5;trap++)
    for(zone=0;zone<=16;zone++)for(int x=0;x<1024;x++)
    for(int z=4;z<=9;z++){
        memset(&D,0,sizeof D);
        D.turnPlayer=x&1; mutate=x&512;
        freezone=z==4?-1:z;
        wrong=x>>1&1; icon=(x&4)?4:2; result=x&8;
        for(int s=0;s<2;s++){
            Ov002Slot *slots=D.players[s].slots;
            for(int j=0;j<5;j++){
                slots[j].card.id=0x1472;
                slots[j].card.index=(x&16)?255:j;
                slots[j].card.player=s^1;
                slots[j].active=(x>>5)&1;
                slots[j].flags=x&64;
            }
            unsigned char *at=(unsigned char *)&D.players[s]+0x30+20*zone;
            u32 v=(x&256)?0xa5baa5a5u:0xa58aa5a5u;
            if(zone>=5) memcpy(at+16,&v,4);
            if(zone>=12){
                v=0xffffe000u | ((x&128)?0x1fffu:0);
                memcpy(at,&v,4);
            }else if(x&128) slots[zone].card.id=1;
        }
        Ov002Duel before=D;
        memset(&calls,0,sizeof calls);
        int a=eur();
        Log log=calls;
        Ov002Duel expected=D; D=before;
        memset(&calls,0,sizeof calls);
        int b=Ov002_RecheckTrapMonsterZones();
        assert(!memcmp(&expected,&D,sizeof D));
        int differs=a!=b || memcmp(&log,&calls,sizeof log);
        assert(!differs);
        if(differs)different++;else equal++;
    }
    printf("trap scan %d matched, %d different\n",equal,different);
}
