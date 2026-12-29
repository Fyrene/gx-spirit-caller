#include "card_list_storage.h"
#include "game/ov002_card_tables.h"
#include "card.h"
#include "card_storage.h"
#include "game/scene2d.h"
#include <stdio.h>
#include <string.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"%d %s\n",__LINE__,#x); return 1; } } while (0)
#include "battle/ai.h"
#include "replies/selector.h"

extern int Ov002_AiTryMainPhaseOneCards(int),Ov002_AiRunOpeningPlays(void),Ov002_AiTryMonsterReply(int);
extern int Ov002_AiShouldSetBackRow(int,int),Card_IsMonster(int);
extern const PcAiEntry gOv002_AiOpeningPlayRules[67],gOv002_AiMainPhaseOneCards[185],
    gOv002_AiBattleCards[4],gOv002_AiNoAttackCardRules[5],gOv002_AiCardRules[276];
extern int gOv002_AiState[5];
_Static_assert(offsetof(Ov002Duel,turnPlayer)==0x1cec,"turn side");
_Static_assert(offsetof(Ov002Player,slots[5])==0x94,"back row");
_Static_assert(offsetof(Ov002Slot,active)==8 && offsetof(Ov002Slot,flags)==16,"packed state");

/* Record every outgoing table probe. Only the test controls where to stop. */
#include "records.h"
#include "links/reply.h"
#include "list_owner.h"
#include "replies/tests.h"
extern unsigned short gOv002_AiAttackReplyCardIds[61],gOv002_AiDamageStepReplyCards[23];
static PcAiCard *context;
static PcAiEntry prefix[61];
static int temporary;
static unsigned fingerprint(const void *src,int bytes){
    const unsigned char *p=src;
    unsigned h=2166136261u;
    while(bytes--)h=(h^*p++)*16777619u;
    return h;
}
static const PcAiEntry *path[61+202+276];
static int n,side,stop,visits,bad,phase;
static int visit(int p,const PcAiEntry *entry){
    if(p!=side || visits>=n || entry!=path[visits])bad=1;
    return visits++==stop;
}
int Ov002_AiTryActivateCard(int p,const PcAiEntry *entry){return visit(p,entry);}
int Ov002_AiTryReplyCard(int p,const PcAiEntry *entry,PcAiCard *other){
    if(other!=context)bad=1;
    int j=visits-temporary;
    if(j>=0 && j<61 && visits<n && path[visits]==prefix+j){
        if(!entry || entry->card!=prefix[j].card || entry->function!=prefix[j].function)bad=1;
        return visit(p,prefix+j);
    }
    return visit(p,entry);
}
static int stage(int p,int k){
    if(p!=side || gOv002_AiState[2]!=k || k!=phase+1)bad=1;
    phase=k;
    return k==stop;
}
int Ov002_AiTrySetSpellOrTrap(int p){return stage(p,1);}
int Ov002_AiTryEffectsAndFlips(int p){return stage(p,2);}
int Ov002_AiTrySpecialSummon(int p,int arg){if(arg)bad=1;return stage(p,3);}

static int tables(void){
    Ov002Duel *d=&gOv002_Duel;
    int trials=0;
    for(side=0;side<2;side++){
        memset(d,0,sizeof *d);
        d->turnPlayer=side;
        d->turnCount=0x3456;
        d->players[side].slots[4].card.id=0x11f5;
        for(int bank=0;bank<5;bank++){
            n=0;
            if(bank==0)for(int j=0;j<67;j++)path[n++]=gOv002_AiOpeningPlayRules+j;
            if(bank==1)for(int j=0;j<185;j++)path[n++]=gOv002_AiMainPhaseOneCards+j;
            if(bank==2 || bank==3){
                for(int j=0;j<4;j++)path[n++]=gOv002_AiBattleCards+j;
                if(bank==2)for(int j=0;j<5;j++)path[n++]=gOv002_AiNoAttackCardRules+j;
            }
            if(bank==4)for(int j=0;j<276;j++){
                if(Card_IsMonster(gOv002_AiCardRules[j].card))path[n++]=gOv002_AiCardRules+j;
            }
            CHECK(n>0);
            for(stop=-1;stop<n;stop++){
                visits=phase=0;
                gOv002_AiState[2]=0;
                if(!bank){
                    CHECK(Ov002_AiRunOpeningPlays()==(stop<0));
                    CHECK(phase==(stop<0?3:0) && gOv002_AiState[2]==(stop<0?4:0));
                }else if(bank==1)CHECK(Ov002_AiTryMainPhaseOneCards(side)==(stop>=0));
                else if(bank==4)CHECK(Ov002_AiTryMonsterReply(side)==(stop>=0));
                else CHECK(Ov002_AiTryBattleCards(side,bank==3)==(stop>=0));
                CHECK(!bad && visits==(stop<0?n:stop+1));
                trials++;
            }
        }
        for(stop=1;stop<=3;stop++)for(int from=1;from<=stop;from++){
            phase=from-1;
            gOv002_AiState[2]=from;
            CHECK(!Ov002_AiRunOpeningPlays() && !bad && phase==stop && gOv002_AiState[2]==stop);
            trials++;
        }
    }
    printf("%d AI dispatch checks, %d monster rows\n",trials,n);
    return 0;
}
static int rows(void){
    int trials=0;
    Ov002Duel *d=&gOv002_Duel;
    for(int p=0;p<2;p++)for(int mask=0;mask<1024;mask++){
        memset(d,0,sizeof *d);
        Ov002Player *r=d->players+p;
        d->players[p^1].slots[0].card.id=0x11f5;
        int count=0;
        for(int i=0;i<5;i++){
            Ov002Slot *s=r->slots+5+i;
            s->card.id=0x1316;
            s->flags=((mask>>i)&1)<<20;
            s->active=(mask>>(5+i))&1;
            if(!s->active && s->flags)count++;
        }
        CHECK(Ov002_AiShouldSetBackRow(p,0)==0);
        CHECK(Ov002_AiShouldSetBackRow(p,1)==(count<2));
        r->handCount=6;
        r->hand[5].id=0x19a3;
        CHECK(Ov002_AiShouldSetBackRow(p,1)==1);
        r->hand[5].id=0;
        r->handCount=7;
        CHECK(Ov002_AiShouldSetBackRow(p,1)==1);
        r->slots[mask%5].card.id=0x11f5;
        CHECK(Ov002_AiShouldSetBackRow(p,0)==1);
        r->slots[mask%5].active=1;
        CHECK(Ov002_AiShouldSetBackRow(p,0)==0);
        trials+=6;
    }
    printf("%d AI field checks\n",trials);
    return 0;
}
static int replies(void){
    CHECK(duel_records_load("duel-records.bin"));
    CHECK(fingerprint(gOv002_AiDamageStepReplyCards,46)==0x8ad4a9f2);
    CHECK(fingerprint(gOv002_AiAttackReplyCardIds,122)==0xb53cf8d9);
    int trials=0;
    for(side=0;side<2;side++)for(int state=0;state<5;state++)
    for(int branch=0;branch<6;branch++){
        PcAiCard card={.id=branch==4?0x13f9:branch==3?4507:0x1316,.side=side,.flag14=branch==5};
        context=branch?&card:NULL;
        n=0;
        if(branch>=2)for(int j=0;j<93;j++)path[n++]=gOv002_AiChainReplyRules+j;
        PcReactions *r=&gOv002_Chain.reactions;
        r->kind[0]=state?0x10+state:0x12;
        r->count=state!=0;
        temporary=n;
        if(branch!=2){
            int count=state==4?23:state>=2?61:0;
            for(int j=0;j<count;j++){
                prefix[j].card=state==4?gOv002_AiDamageStepReplyCards[j]:gOv002_AiAttackReplyCardIds[j];
                prefix[j].function=state==4?test_Ov002_AiTestDamageStepReply:test_Ov002_AiTestAttackDeclarationReply;
                path[n++]=prefix+j;
            }
            for(int j=0;j<202;j++)path[n++]=gOv002_AiEventReplyCards+j;
            if(!branch)for(int j=0;j<276;j++){
                if(Card_IsMonster(gOv002_AiCardRules[j].card))path[n++]=gOv002_AiCardRules+j;
            }
        }
        for(stop=-1;stop<n;stop++){
            visits=0;
            gOv002_AiState[0]=1-side;
            gOv002_AiState[1]=0x12345678;
            int result=branch<2?Ov002_AiChooseEventReply(side,context):Ov002_AiChooseChainReply(side,context);
            CHECK(!bad && result==(stop>=0) && visits==(stop<0?n:stop+1));
            CHECK(gOv002_AiState[0]==side && gOv002_AiState[1]==0x12345678);
            trials++;
        }
    }
    printf("%d reply checks\n",trials);
    return 0;
}
int main(int argc,char **argv){
    CHECK(argc==2 && card_open_eur(argv[1]));
    DuelCardTables cards={0};
    pc_bind_card_tables(&cards);
    gSave.language=3;
    CardData_Load(gSave.language);
    CHECK(!tables() && !rows() && !replies());
    CardData_Free();
}
