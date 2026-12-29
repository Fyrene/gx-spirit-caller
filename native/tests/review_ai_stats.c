/* Compare the two native AI stat readers and their consumers with EUR C. */
#include "list_owner.h"
#include "card.h"
#include "card_storage.h"
#include "game/scene2d.h"
#include <stdio.h>
#include <string.h>

#include "attack/stats.h"
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"%d %s\n",__LINE__,#x); return 1; } } while (0)
extern void eur_visible(int,int,int *);
extern void eur_hidden(int,int,int *);
extern void eur_maxima(int,int *,int *,int);
extern int eur_match(int,int,int);
extern int Ov002_AiGetHighestEligibleAttack(int,int,int);
extern int Ov002_CanAttack(int,int,int);
extern int eur_scan(int,int,int);
extern int Ov002_AiGetHighestCachedAttackExcept(int,int,int);
extern int Ov002_AiPredictRemovalByEffect(int,int,int);
extern void Ov002_AiGetHighestAttackAndDefense(int,int *,int *,int);

int main(int argc,char **argv){
    CHECK(argc==2 && card_open_eur(argv[1]));
    DuelCardTables cards={0};
    pc_bind_card_tables(&cards);
    gSave.language=3;
    CardData_Load(gSave.language);
    Ov002Duel *d=&gOv002_Duel;
    int rows=0,scans=0,match=0;
    const int ids[]={4507,4007,4021,5418,4008};
    for(int view=0;view<2;view++)
    for(int lp=999;lp<=1000;lp++)
    for(unsigned layout=0;layout<32;layout++)
    for(int hidden=0;hidden<4;hidden++){
        memset(d,0,sizeof *d);
        AttackStatsBank expected;
        memset(&expected,0xa5,sizeof expected);
        gOv002_AiState_BattleStats=expected;
        for(int p=0;p<2;p++){
            d->players[p].lifePoints=lp;
            for(int i=0;i<5;i++){
                Ov002Slot *s=&d->players[p].slots[i];
                if(((layout>>i)&1)==(unsigned)p)continue;
                s->card=(Ov002CardWord){.id=ids[(i+p)%5],.index=i,.player=p};
                s->active=hidden&1;
                s->flags=(hidden>>1)<<8;
            }
        }
        for(int p=0;p<2;p++)for(int i=0;i<5;i++){
            Ov002Slot *s=&d->players[p].slots[i];
            if(!s->card.id)continue;
            int words[11];
            memset(words,0xa5,sizeof words);
            if(p==view)eur_visible(p,i,words);
            else eur_hidden(p,i,words);
            CHECK(s->active==(hidden&1));
            memcpy(&expected.cards[p][i],words,sizeof words);
        }
        Ov002_AiCacheBattleStats(view);
        CHECK(gOv002_AiState==view && !memcmp(&expected,&gOv002_AiState_BattleStats,sizeof expected));
        rows++;
        for(int p=0;p<2;p++){
            for(int i=0;i<5;i++)
                if(d->players[p].slots[i].card.id)CHECK(d->players[p].slots[i].active==(hidden&1));
            for(int mode=0;mode<2;mode++){
                int a,b,c,e;
                eur_maxima(p,&a,&b,mode);
                Ov002_AiGetHighestAttackAndDefense(p,&c,&e,mode);
                CHECK(a==c && b==e);
                for(int skip=-1;skip<5;skip++){
                    CHECK(eur_scan(p,skip,mode)==Ov002_AiGetHighestCachedAttackExcept(p,skip,mode));
                    int high=-1;
                    if(!mode) high=eur_scan(p,skip,1);
                    else for(int j=0;j<5;j++){
                        if(j==skip || !(d->players[p].slots[j].card.id))continue;
                        if(Ov002_CanAttack(p,j,1) && expected.cards[p][j].attack>high)
                            high=expected.cards[p][j].attack;
                    }
                    CHECK(Ov002_AiGetHighestEligibleAttack(p,skip,mode)==high);
                    scans++;
                }
            }
        }
    }
    const int sources[]={0x1524,0x15e0,0x17d7,0x17d8,0x1823,0x1829,0x17df,0x1963,0x1752,0x18f3,0x19c2,4507};
    memset(d,0,sizeof *d);
    for(int p=0;p<2;p++)for(int i=0;i<5;i++)for(int j=0;j<5;j++)
    for(int k=0;k<12;k++)for(int v=0;v<32;v++){
        Ov002Slot *s=&d->players[p].slots[i],*t=&d->players[1-p].slots[j];
        s->card.id=sources[k];
        s->counter=8;
        t->active=v&1;
        t->value=v&2;
        Ov002CardStats *st=&gOv002_AiState_BattleStats.cards[1-p][j];
        st->unk10=3+!!(v&4);
        st->defense=1999+!!(v&8);
        st->flags=(v&16)?8:4;
        CHECK(eur_match(p,i,j)==Ov002_AiPredictRemovalByEffect(p,i,j));
        match++;
    }
    CardData_Free();
    printf("%d banks, %d scans, %d attack predicates\n",rows,scans,match);
}
