#undef NDEBUG
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "battle/move.h"
#define D data_ov002_022cf16c
Ov002Duel D;
/* FIND */
Row gOv002_SavedBattleSlots[2];
int gOv002_Battle[9];
static void check_locations(void){
    for(int s=0;s<2;s++)for(int k=12;k<=15;k++){
        memset(&D,0,sizeof D);
        Ov002Player *r=&D.players[s];
        Ov002CardWord *cards[]={r->extra,r->deck,r->grave,r->removed};
        r->extraCount=r->deckCount=r->graveCount=r->removedCount=1;
        cards[k-12]->id=0x1472; cards[k-12]->index=12;
        assert((u16)Ov002_FindCard(24)==(k*256+s));
    }
}
static int trap,side,zone,wrong,freezone,icon,result;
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
void Ov002_QueueSetSlotFlag(int s,int j,int a,int b){mark(9,s,j,a,b,0);}
/* SOURCE */
int main(void){
    check_locations();
    int equal=0,different=0;
    for(side=0;side<2;side++)for(trap=0;trap<=5;trap++)
    for(zone=0;zone<=15;zone++)for(int x=0;x<256;x++)
    for(int z=4;z<=9;z++){
        memset(&D,0,sizeof D);
        D.turnPlayer=x&1;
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
            if(zone<12 && (x&128)) slots[zone].card.id=1;
        }
        Ov002Duel before=D;
        memset(&calls,0,sizeof calls);
        int a=eur();
        Log log=calls;
        assert(!memcmp(&before,&D,sizeof D));
        memset(&calls,0,sizeof calls);
        int b=func_ov002_022555a4();
        assert(!memcmp(&before,&D,sizeof D));
        int differs=a!=b || memcmp(&log,&calls,sizeof log);
        assert(differs==(zone>=12 && !wrong));
        if(differs)different++;else equal++;
    }
    printf("trap scan %d matched, %d different\n",equal,different);
}
