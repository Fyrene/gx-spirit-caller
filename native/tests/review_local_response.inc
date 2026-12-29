#undef NDEBUG
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "list_owner.h"
#include "reaction_step.h"
#define D gOv002_Duel
#define Q gOv002_Chain.reactions
LegacyEvents gOv002_Chain;
Ov002Duel D;
_Static_assert(offsetof(LegacyEvents,reactions.count)==0x5d4 &&
    offsetof(LegacyEvents,reactions.step)==0x680,"EUR queue");
int gOv002_PlayerTypes[2],gOv002_DuelInfo[2],gOv002_Battle;
unsigned char gOv002_ActionMenu[64];
u32 gOv002_LinkState;
static int scenario,preference;
static char labels[300][8];
static const char *DialogText_Get(int id){assert(id>=0 && id<300);return labels[id];}
static void Ov002_CopyDialogText(void *p,int id){strcpy(p,DialogText_Get(id));}
static void Ov002_AppendDialogText(void *p,int id){strcat(p,id==999?"\n":DialogText_Get(id));}
typedef struct {int n,v[12][5];char text[256];} Log;
static Log events;
static int mark(int op,int a,int b,int c,int d){
    int row[]={op,a,b,c,d};
    assert(events.n<12);
    memcpy(events.v[events.n++],row,sizeof row);
    return 0;
}
void pc_show_prompt_text(int mode,const char *s,int bits){
    mark(1,mode,bits,0,0);
    strcpy(events.text,s);
}
static void Ov002_AskForReply(char *s,unsigned bits){
    int mode=2;
    /* GATE */
    pc_show_prompt_text(mode,s,bits);
}
int Ov002_DecideDuelWinner(void){mark(2,0,0,0,0);return scenario==63;}
int Ov002_HasEventReply(int p,int f){
    mark(3,p,f,0,0);return (scenario&1) && (!f || (scenario&2));
}
int Ov002_AiChooseEventReply(int p,PcTrigger *t){assert(!t);mark(4,p,0,0,0);return scenario&4;}
void Ov002_StartLocalSelection(int x){mark(5,x,0,0,0);}
void Ov002_OpenCardList(int p,int a,int b,int c){mark(6,p,a,b,c);}
int Card_IsMonster(int id){mark(7,id,0,0,0);return id&1;}
void Ov002_ActivateSelectedHandMonster(int x){mark(8,x,0,0,0);}
void Ov002_PlaceSelectedSpellOrTrap(int x,int y,void *z){assert(!z);mark(9,x,y,0,0);}
void Ov002_ChooseAreaAction(int a,int b,int c){mark(10,a,b,c,0);}
void Ov002_ActivateSelectedFieldCard(int a){mark(11,a,0,0,0);}
/* SOURCE */
static int count;
static void check(void){
    PcReactions before=Q;
    Ov002Duel prev=D;
    events=(Log){0};
    int a=eur();
    PcReactions expected=Q;
    Ov002Duel after=D;
    Log log=events;
    Q=before; D=prev; events=(Log){0};
    assert(Ov002_RunEventReplies()==a);
    assert(!memcmp(&log,&events,sizeof log));
    assert(!memcmp(&Q,&expected,sizeof Q));
    assert(!memcmp(&D,&after,sizeof D));
    count++;
}
int main(void){
    for(int i=0;i<300;i++)sprintf(labels[i],"T%d",i);
    for(preference=0;preference<5;preference++){
        memset(gOv002_ActionMenu,0x33,64);
        memcpy(gOv002_ActionMenu+0x38,&preference,4);
        for(int p=0;p<2;p++)for(int ai=0;ai<2;ai++)
        for(int kind=0;kind<=34;kind++)for(scenario=0;scenario<64;scenario++){
            gOv002_PlayerTypes[p]=ai;
            gOv002_PlayerTypes[1-p]=1-ai;
            gOv002_DuelInfo[1]=(scenario>>2)&1;
            gOv002_Battle=scenario>>5;
            for(int path=0;path<8;path++){
                D.turnPlayer=(scenario>>3)&1;D.dialogResult=1;
                D.selectionDone=(scenario>>4)&1;D.selectedAction=(scenario>>2)&3;
                D.selectedArea=scenario&15;D.selectedPlayer=p^1;D.selectedId=4500+(scenario>>5);
                Q=(PcReactions){.count=kind?1:0,.step=(int[]){0,1,5,2,10,11,30,50}[path],
                    .kind={kind},.player=p,.running=1,.result=1};
                Q.value[0]=scenario==1?0:(scenario*0x91807a31u);
                check();
                if(Q.running && Q.step==2)check();
                if(Q.running && (Q.step==50 || Q.step==5))check();
            }
        }
    }
    printf("%d solo response steps\n",count);
}
