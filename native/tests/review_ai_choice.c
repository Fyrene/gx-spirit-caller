/* Distinct EUR words, including both direct attack windows and shared battle aliases. */
#include "attack/choice.h"
#include <stdio.h>
#include <string.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"%d %s\n",__LINE__,#x); return 1; } } while (0)

extern Ov002BattleCard gOv002_BattleSides[];
extern Ov002BattleDamage gOv002_BattleDamage[];
_Static_assert(sizeof(Ov002Battle)==0x130 && sizeof(Ov002BattleCard)==0x38 &&
               sizeof(Ov002BattleDamage)==0x14 && sizeof(int)==4,"battle stride");
_Static_assert(offsetof(Ov002Duel,players[1].slots[4].active)==0x868+4*20+0x38 &&
               sizeof(((Ov002Slot *)0)->active)==2,"target slot");
static void stamp(void *p,size_t size,int start)
{
    for(size_t off=0;off<size;off+=4){
        int value=start+(int)off;
        memcpy((char *)p+off,&value,4);
    }
}
int main(void)
{
    stamp(&gOv002_AiState_BattleStats,sizeof gOv002_AiState_BattleStats,0x14);
    stamp(&gOv002_AiState_AttackPrediction,sizeof gOv002_AiState_AttackPrediction,0x1f8);
    stamp(&gOv002_Battle,sizeof gOv002_Battle,0);
    for(int p=0;p<2;p++){
        for(int i=0;i<=5;i++){
            int b=p*0xdc+i*0x2c;
            const Ov002CardStats *s=pc_battle_stats(p,i);
            CHECK(s->id==b+0x14 && s->kind==b+0x18 && s->flags==(unsigned)b+0x20 &&
                   s->unk10==b+0x24 && s->attack==b+0x28 && s->defense==b+0x2c &&
                   s->baseAttack==b+0x30 && s->baseDefense==b+0x34);
        }
        const Ov002BattleCard *c=&gOv002_BattleSides[p];
        const Ov002BattleDamage *d=&gOv002_BattleDamage[p];
        CHECK(c==&gOv002_Battle.sides[p] && d==&gOv002_Battle.damage[p]);
        CHECK(c->atk==0x48+p*0x38 && c->destroy==0x58+p*0x38 && c->unk30==0x5c+p*0x38);
        CHECK(d->amount==0x9c+(unsigned)p*20 && d->target==0xa8+p*20);
    }
    AttackChoice r=gOv002_AiState_AttackPrediction;
    CHECK(r.direct==0x1f8 && r.result==0x1fc && r.source==0x200 && r.target==0x204 &&
           r.lose_source==0x208 && r.lose_target==0x20c && r.own_damage==0x210 && r.opponent_damage==0x214);
    puts("12 stat windows, two battle sides and damage records, eight choice words");
}
