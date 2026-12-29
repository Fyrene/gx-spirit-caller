#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "menu/menu.h"
#include "game/scene2d.h"
#include "records.h"
#define CHECK(x) do{if(!(x)){fprintf(stderr,"%d %s\n",__LINE__,#x);exit(1);}}while(0)
extern u16 gOv002_SpiritLevelExpThresholds[67];
static struct {int state;} field;
static int busy_word,seed;
static struct {int count,args[512];} calls;
static void event(int a,int b){
    CHECK(calls.count<=510);
    calls.args[calls.count++]=a;calls.args[calls.count++]=b;
}
static int amount(int kind){event(1,kind);return kind<4||kind==117||((kind+seed)%13==0)?9:0;}
static int row(int i,int kind){CHECK(i>=0 && i<96);event(100+i,kind);return 1+((seed+kind)&1);}
static int Link_GetKind(void){return 0;}
static int wifi(void){return 0;}
static int Ov002_IsDuelBannerActive(int *p){CHECK(p==&field.state);event(2,0);return seed%31==1;}
static void Ov002_StartDuelBannerMode(void *p,int n,int i){CHECK(p==&field && !i);event(3,n);}
static void unlock_title(int id){event(4,id);}
static int Ov002_GetSpiritCardId(int n){return 4000+n;}
static void Card_Give(int id,int n){CHECK(n==1);event(5,id);}
static unsigned Player_GetNextLevelExp(int level){return 1000*(level+1);}
#define Touch_IsPressed() (seed&4)
static int effect(int a,int b,int c,int d){CHECK(b==-1 && !c && d==1);event(6,a);return 1;}
#define Sound_PlayEffect effect
/* EUR */
/* PC */
static int observed[4],n;
static void Ov002_MarkDuelBonusSeen(int arg){CHECK(n<4);observed[n++]=arg;}
static void close_rows(PcMenu *s,int pc){
    if(pc){
        /* FINISH */
    }else{
        int i;
        /* CLOSE */
    }
}
int main(void){
    _Static_assert(offsetof(State,rows)==0x94 && offsetof(PcMenu,icons)==0xa0 &&
                   offsetof(State,stage)==offsetof(PcMenu,total) &&
                   offsetof(RawSave,ranks)==0xa80 && sizeof(Rank)==8,"EUR layout");
    CHECK(duel_records_load("duel-records.bin"));
    int runs=0,continued=0,stages[]={0,1,2,3,4,50,115,116,117,118};
    for(int partner_id=0;partner_id<=16;partner_id++)for(int k=0;k<10;k++)
    for(seed=0;seed<4096;seed++){
        int stage=stages[k];
        PcMenu p={.total=stage,.index=seed%4,.count=stage==118?92:seed%91,.f54=seed%17==0,
                  .f50=(stage==1||stage==117||(stage==2 && partner_id))?seed%10:0,.f58=97};
        p.scroll=p.count>6?p.count*16-104:0;
        p.f2c=p.scroll;
        if(stage==118){p.scroll=2*(seed%684);p.f2c=2*((seed*317)%684);}
        else if(seed%11==3)p.scroll=0;
        for(int i=0;i<p.count;i++)p.icons[i]=(i+1)|((i%3==2)?0x8000:0);
        State e={0};
        memcpy(&e,&p,0x5c);memcpy(e.rows,p.icons,sizeof e.rows);
        gSharedState.frame=seed%3?24:23;gKeys.pressed=seed&1;
        gSave.looks=partner_id<<20;gSave.level=seed%100;
        gSave.experience=Player_GetNextLevelExp(gSave.level)-1-(seed%2);
        gSave.points=99994+seed%9;
        if(partner_id){
            SavedSpirit *r=gSave.spiritStates+partner_id-1;
            r->level=seed%3;
            int lim=gOv002_SpiritLevelExpThresholds[partner_id*4+r->level];
            r->points=lim?lim-1:0;
        }
        memcpy(&raw,&gSave,sizeof raw);
        busy_word=seed%5;memset(&calls,0,sizeof calls);eur_step(&e);
        int busy=busy_word;
        unsigned char ref[sizeof calls];memcpy(ref,&calls,sizeof ref);
        busy_word=seed%5;memset(&calls,0,sizeof calls);Ov002_UpdateDuelResults(&p);
        CHECK(!memcmp(ref,&calls,sizeof ref) && busy==busy_word);
        CHECK(!memcmp(&e,&p,0x5c) && !memcmp(e.rows,p.icons,sizeof e.rows));
        CHECK(!memcmp(&raw,&gSave,sizeof raw));
        if(stage<118 && p.count && (p.icons[p.count-1]&0x8000) && p.count>seed%91)continued++;
        runs++;
    }
    CHECK(continued);
    /* Observe arguments only. Never invoke the bit setter with a continuation. */
    PcMenu end={.mode=11,.count=2,.icons={1,0x8001}};
    close_rows(&end,0);CHECK(n==2 && observed[0]==-3 && observed[1]==32765);
    n=0;close_rows(&end,1);CHECK(n==2 && observed[0]==-3 && observed[1]==32765);
    printf("%d payout frames, %d added continuation rows\n",runs,continued);
}
