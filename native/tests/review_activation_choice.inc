#undef NDEBUG
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "pc/links/activation_ai.c"
#include "pc/resolve/func_ov002_02244554.c"
Ov002Duel gOv002_Duel;
LegacyEvents gOv002_Chain;
int gOv002_AiState,gOv002_Battle[12];
static int seed,record_index;
static PcTrigger trigger,previous;
typedef struct {int n,v[400];} Trace;
static Trace trace;
static int log_call(int a,int b,int c,int d){
    assert(trace.n<=396);
    int args[]={a,b,c,d};memcpy(trace.v+trace.n,args,sizeof args);trace.n+=4;
    return (seed>>((a%4)*2))&3;
}
int Ov002_CountMonsters(int p){return log_call(1,p,0,0);}
int Ov002_CountFittingSlotsOf(void *t,int p){assert(t==&trigger);return log_call(2,p,0,0);}
int Ov002_AiPickEquipTarget(PcTrigger *t,int p,int i,int f){assert(t==&trigger);return log_call(3,p,i,f)-1;}
int Ov002_IsSummonTypeAndAttributeAllowed(int p,int id){return log_call(4,p,id,0);}
int Ov002_CountActiveCards(int id){return log_call(5,id,0,0);}
int Ov002_IsCardEffectNegated(PcTrigger *t){assert(t==&trigger);return log_call(6,0,0,0);}
int Ov002_CountSpellsAndTraps(int p){return log_call(7,p,0,0);}
int Ov002_GetSlotCardId(int p,int i){log_call(8,p,i,0);return gOv002_Duel.players[p].slots[i].card.id;}
int Ov002_AiIsMultipleAttackMonster(int id){return log_call(9,id,0,0);}
int Ov002_CountListableCards(int p,int id,int f){return log_call(10,p,id,f);}
int Ov002_GetCardListArgument(PcTrigger *t){assert(t==&trigger);return log_call(11,0,0,0);}
int Ov002_GetSlotAttack(int p,int i){return 999+log_call(12,p,i,0);}
void Ov002_AiGetMonsterStats(int p,int i,Ov002CardStats *s){
    log_call(13,p,i,0);s->attack=1000+i;s->defense=1002-i;
}
void Ov002_ComputeCardStats(int p,int i,Ov002CardStats *s){Ov002_AiGetMonsterStats(p,i,s);}
int Ov002_AiPrefersDiscard(int id,int a,int b){log_call(14,id,a,b);return id==seed%81;}
int Ov002_CountMonstersInHand(int p){return log_call(15,p,0,0);}
int test_Ov002_AiUsesMagicalBlast(PcAiCard *t,PcAiCard *o){assert(t==&trigger&&!o);return log_call(16,0,0,0);}
int Ov002_GetFittingSlotsInCurrentMode(void *t){assert(t==&trigger);return log_call(17,0,0,0);}
int Ov002_AiPickSlotByScore(int p,unsigned m,int (*f)(int,int)){
    assert(f==Ov002_AiScoreDefenseMinusAttack);return log_call(18,p,m,f(p,2))-1;
}
int Ov002_CountInHandAtOrAboveLevel(int p,int l){return log_call(19,p,l,0);}
void Ov002_ShowPrompt(int p,int m){log_call(20,p,m,0);}
void Ov002_OpenCardList(int p,int n,int id,int a){assert(!a);log_call(21,p,n,id);}
static int key;
int *Ov002_GetChosenListCard(void){log_call(22,key,0,0);return &key;}
int Ov002_GetChosenListArea(void){return log_call(23,0,0,0);}
void Ov002_AddListTarget(struct SelfDE04 *t,int p,int b,int a){assert((void *)t==&trigger);log_call(24,p,b,a);}
int Ov002_GetTargetCopy(struct Node0223def4 *t,int i){assert((void *)t==&trigger);log_call(25,i,0,0);return record_index;}
static int nested(void *t,void *arg){
    assert(t==&trigger && (!arg||arg==&previous));
    log_call(26,trigger.id,!!arg,gOv002_Chain.first_result);
    gOv002_Chain.first_result=7;
    trigger.id=1;trigger.value=seed;
    return seed&1;
}
int pc_chain_dispatch(PcTrigger *t,PcTrigger *arg,int second){assert(second==1);return nested(t,arg);}
#define Ov002_RunEffectChoice nested
/* SOURCES */
int main(void){
    int n=0;
    for(seed=0;seed<512;seed++){
        gOv002_Battle[0]=seed&1;gOv002_Battle[1]=(seed>>1)&1;gOv002_Battle[8]=seed%6;
        for(int p=0;p<2;p++){
            Ov002Player *x=&gOv002_Duel.players[p];
            x->handCount=seed%81;x->deckCount=seed%8;x->lifePoints=4499+seed%3;
            for(int j=0;j<80;j++)x->hand[j].id=j+1;
            for(int j=0;j<11;j++){
                Ov002Slot *v=&x->slots[j];v->active=(seed+j)&1;v->flags=seed>>3;
                v->card.id=seed&(1<<(j%5))?1:0;v->card.index=12;v->card.player=p;
                v->value=seed&4;
            }
        }
        for(int id=0;id<8192;id++){
            trigger=(PcTrigger){.id=id,.side=(seed>>2)&1,.flag14=(seed>>3)&1,.slot=seed%11,.index=24+((seed>>4)&1)};
            trace.n=0;gOv002_AiState=-1;
            int r=eur_ai((struct Self *)&trigger),side=gOv002_AiState;
            Trace t=trace;trace.n=0;gOv002_AiState=-1;
            assert(Ov002_AiAnswerEffectPrompt(&trigger)==r && gOv002_AiState==side);
            assert(t.n==trace.n && !memcmp(t.v,trace.v,t.n*sizeof(int)));n++;
        }
    }
    printf("%d activation choices\n",n);
    n=0;
    for(seed=0;seed<512;seed++)
    for(int stage=0;stage<=4;stage++)
    for(int flags=0;flags<8;flags++){
        record_index=seed%256;gOv002_Duel.records[record_index].id=0x1000+seed;
        PcTrigger *arg=flags&4?&previous:NULL;
        PcTrigger start={.id=0x1935,.side=flags&1,.flag14=(flags>>1)&1};
        key=((seed>>1)<<22)|((seed&1)<<13);
        trigger=start;trace.n=0;gOv002_Chain.first_result=stage;
        int r=eur_copy((struct SelfDE04 *)&trigger,arg),step=gOv002_Chain.first_result;
        PcTrigger expected=trigger;Trace t=trace;
        trigger=start;trace.n=0;gOv002_Chain.first_result=stage;
        assert(pc_call_Ov002_ChooseListCopyThenEffectTargets(&trigger,arg)==r && step==gOv002_Chain.first_result);
        assert(trigger.id==0x1935 && !memcmp(&trigger,&expected,sizeof trigger));
        assert(t.n==trace.n && !memcmp(t.v,trace.v,t.n*sizeof(int)));n++;
    }
    printf("%d nested dispatch pairs\n",n);
}
