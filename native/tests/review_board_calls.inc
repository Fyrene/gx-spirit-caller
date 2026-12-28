#define Script_Close observe_Script_Close
#define func_02022b74 observe_func_02022b74
#define CardText_GetState observe_CardText_GetState
#define func_0202c9a0 observe_func_0202c9a0
#define CardText_Init observe_CardText_Init
#define CardText_SetCard observe_CardText_SetCard
#define CardText_TurnPage observe_CardText_TurnPage
#define CardText_Update observe_CardText_Update
#define ScriptObject_SetValue observe_ScriptObject_SetValue
#define func_ov002_022b84c0 observe_func_ov002_022b84c0
#define func_ov002_022b867c observe_func_ov002_022b867c
#define func_ov002_022a1784 observe_func_ov002_022a1784
#include <string.h>
#include "records.h"
#include "pc/card_focus.c"
#include "pc/card_focus_update.c"
#include "pc/board_message.c"
#include "pc/board_request.c"
#define CHECK(x) do{if(!(x)){fprintf(stderr,"%d %s\n",__LINE__,#x);exit(1);}}while(0)
typedef BoardCard Card;
typedef union {Card b;unsigned short raw;} CardValue;
static PcScriptSlot slots[2];
static int calls,flags,selected,changed,closed,located;
static PcCardText state;
static unsigned char request[60];
static void event(int n){calls=10*calls+n;}
int Script_Close(PcScriptSlot *s){CHECK(!closed);closed=s==slots?1:2;CHECK(s==slots+closed-1);return 1;}
int func_ov002_022b867c(char *p,int a,int b,int c,void *dest){
    CHECK(p && !located++);
    int coords[]={a,b,c};
    memcpy(dest,coords,sizeof coords);
    return 1;
}
/* 809c */
#undef I
#undef C
#undef EQ
static int check_requests(void){
    int count=0;
    for(int m=0;m<32;m++)for(int i=0;i<3072;i++){
        _Alignas(16) char raw[0xd60]={0};
        BoardMessage msg={0};
        int side=i&1,kind=(i/2)%3,v=i%7==0?2:(int)((unsigned)i*0x1031527u);
        BoardCard src={side,(i>>3)&31,i&255,3};
        BoardCard cursor[2]={{0,4,91,2},{1,15,113,1}};
        if(i&64)cursor[0]=src;
        memcpy(data_ov002_022d1910+0x90,cursor,4);
        memset(&msg.mode,0xa5,0xd50-0xc54);
        msg.source=src;
        for(int j=0;j<2;j++){
            msg.active[j]=(BoardCard){j,(i&8)?src.slot:4,15,1};
            msg.effects[j]=kind==0?NULL:kind==1?(void *)(intptr_t)-1:slots+j;
        }
        memcpy(raw+0xc54,&msg.mode,0xd50-0xc54);
        memcpy(raw+0xd50,msg.effects,sizeof msg.effects);
        closed=located=0;
        CHECK(request_eur(raw,m,v));
        int a=closed,b=located;
        closed=located=0;
        CHECK(func_ov002_022b809c(&msg,m,v));
        CHECK(a==closed && b==located);
        CHECK(!memcmp(raw+0xc54,&msg.mode,0xd50-0xc54));
        CHECK(!memcmp(raw+0xd50,msg.effects,sizeof msg.effects));
        count++;
    }
    return count;
}
void CardText_Init(int a,int b){CHECK(a==2 && b==3);}
PcCardText *CardText_GetState(void){return &state;}
int func_ov002_022b84c0(void *p,int *x,int *y){
    CHECK(p==&data_ov002_022d1b7c);event(1);*x=0x16000;*y=0x1500;return 1;
}
int func_ov002_022a1784(void *p){CHECK(p==data_ov002_022d11bc);event(2);return flags&2;}
static int capture(void *p){event(3);memcpy(request,p,60);return 1;}
int func_02022b74(Request *r){
    CHECK(!r->sub && !r->callback && !r->arg && !r->data);
    unsigned char normalized[60]={0};
    memcpy(normalized,r,44);
    return capture(normalized);
}
void CardText_SetCard(int n){event(4);selected=n;}
void CardText_TurnPage(void){event(5);}
int CardText_Update(void){event(6);return flags&1;}
int func_0202c9a0(void){event(7);return flags&2?-1:0;}
void ScriptObject_SetValue(void *p,int index,int v){CHECK(p==&state && !index);event(8);changed=v;}
static void card_eur(int *obj,int idx)
/* 52e4 */
static void update_eur(PcCardFocus *p)
/* 53c4 */
int main(void){
    _Static_assert(offsetof(Keys,pressed)==0x54,"page key");
    _Static_assert(offsetof(Request,b)==40,"request prefix");
    CHECK(duel_records_load("duel-records.bin"));
    int count=check_requests(),cards=0;
    slots->count=2;
    slots->entries[1]=(PcScriptEntry){3,&state,NULL};
    for(flags=0;flags<16;flags++){
        state.active=flags&1;
        gKeys.pressed=(flags&4)?0x800:0x7ff;
        for(int id=-1;id<=7040;id++){
            state.id=flags&8?id:42;
            int obj[]={0,7,9};
            PcCardFocus pc={slots,7,9};
            char name[64];
            int len=snprintf(name,sizeof name,data_ov002_022ccbc8,id);
            CHECK(len>0 && len<32);
            calls=0;selected=changed=-5;memset(request,0xff,60);
            card_eur(obj,id);update_eur(&pc);
            unsigned char ref[60];
            memcpy(ref,request,60);
            int a=calls,b=selected,c=changed;
            calls=0;selected=changed=-5;memset(request,0xff,60);
            func_ov002_022b52e4(&pc,id);func_ov002_022b53c4(&pc);
            CHECK(a==calls && b==selected && c==changed && !memcmp(ref,request,60));
            CHECK(pc.texture==obj[1] && pc.palette==obj[2] && pc.script==slots);
            cards++;
        }
    }
    printf("%d requests, %d card selections and updates\n",count,cards);
}
