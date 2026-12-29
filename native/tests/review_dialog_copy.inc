#undef NDEBUG
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <setjmp.h>
static jmp_buf halt;
#include <stdlib.h>
#define abort() longjmp(halt,1)
#include "request/func_ov002_02269ba0.c"
#include "request/text.c"
#include "request/number.c"
#define duel gOv002_Duel
extern int gOv002_PlayerTypes[];
static int env;
typedef struct {int mode,key,option,state,result,ret;char text[256];} Trace;
static Trace t;
char *DialogText_Get(int i){t.key=i;return i==0x129?"%d or %d":i==0x1ac?"@1ready":"use %s";}
char *Card_GetName(int id){static char name[16];snprintf(name,sizeof name,"card%d",id);return name;}
char *Card_GetTypeName(int n){return n?"@2type":"none";}
char *Card_GetAttributeName(int n){return n?"@3earth":"none";}
void pc_show_prompt_text(int m,const char *s,int o){t.mode=m;t.option=o;strcpy(t.text,s);}
void Ov002_ShowPrompt(int p,int key){t.mode=p;t.key=key;}
int Ov002_AskYesNo(int k){t.key=k;return 0;}
int Ov002_AskFromFourOptions(int a,int b,int c,int d,int e,int f){
    snprintf(t.text,sizeof t.text,"%d/%d/%d/%d/%d/%d",a,b,c,d,e,f);return 0;
}
int Ov002_CountMonsters(int p){return (env>>p)&3;}
int Ov002_GetEffectOptionMessage(int id,int i){return id+i;}
int Ov002_AiHasSpellDiscardCandidate(int p){return p^(env&1);}
int Ov002_AiGuessHandCardKind(int p,int i){return p^(i&1);}
/* SOURCES */
#undef abort
static int confirm(int i,int *answer){
    static struct {int mask,index,total,bits;} selection,*s=&selection;
    if(s->total==2)s->mask=s->total=0;
    s->bits=0xff0002;s->index=i;
    /* CONFIRM */
    return 0;
}
static Trace run(int native,int id,int p,int arg){
    duel.requestState=0;duel.replyValues[0]=0xffff;t=(Trace){0};
    for(int i=0;i<3;i++){
        int r=(native?Ov002_RunCardPromptRequest:original)(p,id,arg);
        t.state=t.state*10+duel.requestState;t.ret=t.ret*10+r;
        if(r){t.result=duel.replyValues[0];return t;}
    }
    assert(0);
}
static int rejected(int arg){
    duel.requestState=1;
    if(setjmp(halt))return 1;
    (void)Ov002_RunCardPromptRequest(0,0x1739,arg);return 0;
}
static struct {int mode; unsigned flags;} stage;
static int recipient,choice,asked;
static int ask_pair(int text,int n){
    assert(text==0x128 && n==2);asked++;return 1;
}
static void observe_request(int side,int selector,u16 id,u16 mask){
    assert(selector==0x12 && id==0x1739 && recipient==-1);
    recipient=side;choice=mask;
}
struct Arg {u16 id;u16 side:1;u16 rest:15;};
/* RESOLVER */
static void sixth_sense(void){
    int pairs=0,duplicates=0;
    for(int side=0;side<2;side++)for(int cpu=0;cpu<2;cpu++)
    for(int i=0;i<6;i++)for(int j=0;j<6;j++){
        struct Arg card={.id=0x1739,.side=side};
        gOv002_PlayerTypes[side]=cpu;
        gOv002_PlayerTypes[1-side]=1-cpu;
        recipient=-1;asked=0;stage.mode=0x80;stage.flags=0;
        duel.dialogResult=0;
        stage.mode=Ov002_ResolveSixthSense(&card);
        assert(stage.mode==0x7f && asked==!cpu);
        if(!cpu){
            int mask=0;
            assert(!confirm(i,&mask) && confirm(j,&mask));
            duel.dialogResult=mask;
        }
        assert(Ov002_ResolveSixthSense(&card)==0x7e);
        assert(recipient==1-side && choice==(int)stage.flags);
        assert(choice==(cpu?0x60:(2<<i)|(2<<j)));
        Trace a=run(0,card.id,recipient,choice), b=run(1,card.id,recipient,choice);
        assert(!memcmp(&a,&b,sizeof a));
        if(cpu){
            assert(a.state==122 && a.ret==1 && a.key==0x129 && !strcmp(a.text,"5 or 6"));
        }else{
            assert(a.state==0 && a.ret==1 && !a.key && !a.result);
            duplicates+=i==j;
        }
        pairs++;
    }
    printf("Sixth Sense %d solo pairs including %d duplicate choices\n",pairs,duplicates);
    assert(pairs==144 && duplicates==12);
    for(int p=0;p<2;p++){
        gOv002_PlayerTypes[p]=1;
        for(int mask=0;mask<=65535;mask++){
            Trace a=run(0,0x1739,p,mask),b=run(1,0x1739,p,mask);
            assert(!memcmp(&a,&b,sizeof a) && !a.state && a.ret==1 && !a.result && !a.key);
        }
    }
}
int main(void){
    sixth_sense();
    int total=0,duplicates=0;
    for(env=0;env<16;env++)for(int p=0;p<2;p++)for(int id=0;id<8192;id++){
        int i=(id+env*67+p)&255;
        duel.records[i].id=id;
        duel.turnPlayer=env&1;duel.dialogResult=env*0x1111;
        duel.players[p].handCount=(env>>1)&1;
        duel.players[p].lifePoints=2999+(env%3);duel.players[1-p].lifePoints=3000;
        gOv002_PlayerTypes[p]=(env>>2)&1;
        int arg=id==0x1739?0x60:env;
        Trace a=run(0,id,p,arg),b=run(1,id,p,arg);
        assert(!memcmp(&a,&b,sizeof a));total++;
        if(id && (a.key==0xe || a.key==0xfa))assert(a.option==i);
        duel.records[i].id=0;
    }
    gOv002_PlayerTypes[0]=0;
    for(int i=0;i<6;i++)for(int j=0;j<6;j++){
        int mask=0;assert(!confirm(i,&mask) && confirm(j,&mask));
        if(i==j){assert(rejected(mask));duplicates++;}
        else {Trace a=run(0,0x1739,0,mask),b=run(1,0x1739,0,mask);
            assert(!memcmp(&a,&b,sizeof a));total++;}
    }
    printf("requests %d paired %d duplicate masks rejected\n",total,duplicates);
}
