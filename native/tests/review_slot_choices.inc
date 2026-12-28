#undef NDEBUG
#include <assert.h>
#include "pc/prompt_text.c"
#include "pc/resolve/func_ov002_02240f88.c"
Ov002Duel data_ov002_022cf16c;
LegacyEvents data_ov002_022ce288;
static _Alignas(4) char state[0x5ac];
#define data_ov002_022ce288 state
#include "pc/resolve/func_ov002_02229b54.c"
static int step,answer;
static void *current;
static PcTrigger self,prev;
typedef struct {int n,v[20];char text[256];} Trace;
static Trace trace;
static void log_event(int a,int b,int c,int d){
    int args[]={a,b,c,d};assert(trace.n<=16);
    memcpy(trace.v+trace.n,args,sizeof args);trace.n+=4;
}
void func_ov002_0226b258(int p,int i){log_event(1,p,i,0);}
void func_ov002_021ae400(int p,int i){log_event(2,p,i,0);}
int Ov002_IsTargetPicked(void){log_event(3,answer,0,0);return answer;}
u32 Ov002_DestroySlots(void *p,u32 m){assert(p==&self);log_event(4,m,0,0);return 1;}
int Ov002_DestroySlot(void *p,int a,int b){assert(p==&self);log_event(5,a,b,0);return 1;}
#define FILTER(name,id) int name(void *p,int a,int b){(void)p;(void)a;(void)b;return id;}
FILTER(fit_func_ov002_021e96a0,1)
FILTER(fit_func_ov002_021efac8,2)
FILTER(func_ov002_02240ee4,3)
FILTER(func_ov002_02240efc,4)
FILTER(func_ov002_02240f44,5)
unsigned func_ov002_02257750(void *p,PcFit *f){assert(p==&self);return 0x80000000u|f(p,0,0);}
int Ov002_CountSlotsWhere(void *p,PcFit *f){assert(p==&self && f==fit_func_ov002_021e96a0);return answer;}
void Ov002_StartSlotSelection(int p,int id,PcFit *f){
    log_event(6,p,id,f(NULL,0,0));assert(id==0x1696||current==&prev);
}
void Ov002_AddTarget(PcTrigger *p,int a,int b){assert(p==&self);log_event(7,a,b,0);}
PcTrigger *pc_swap_list_owner(PcTrigger *p){void *old=current;current=p;return old;}
void pc_request_text(int p,const char *s){log_event(8,p,0,0);strcpy(trace.text,s);}
char *Card_GetName(int id){assert(id==prev.id);return "A%Z";}
char *DialogText_Get(int i){assert(i==0x8a);return "a%s-z";}
static void Ov002_FormatText(char *out,int i,char *s){assert(i==0x8a);sprintf(out,"a%s-z",s);}
_Noreturn void pc_bad_effect_id(const char *s,unsigned id){(void)s;(void)id;abort();}
_Noreturn void pc_missing_link(const char *s){(void)s;abort();}
/* A */
#undef data_ov002_022ce288
/* B */
int main(void){
    int ids[]={0x1696,0x1327,0x140a,0x1719};
    int n=0;
    for(int k=0;k<4;k++)
    for(int phase=0;phase<5;phase++)
    for(int loc=0;loc<22;loc++)
    for(int v=0;v<(k?8192:65536);v++)
    for(answer=0;answer<2;answer++){
        self=(PcTrigger){.id=ids[k],.location=loc};prev.id=v;
        data_ov002_022cf16c.selectedPlayer=v&1;
        data_ov002_022cf16c.selectedArea=(v>>1)%5;
        data_ov002_022cf16c.selectedIndex=v%7;
        data_ov002_022cf16c.replyValues[0]=v;
        int stage=128-phase;memcpy(state+0x5a8,&stage,4);
        step=data_ov002_022ce288.second_result=phase;
        current=&self;trace=(Trace){0};
        int r=k?eur1(&self,&prev.id):eur0((struct Self *)&self);
        Trace e=trace;void *p=current;current=&self;trace=(Trace){0};
        int t=k?pc_call_func_ov002_02240f88(&self,&prev):pc_call_func_ov002_02229b54(&self);
        assert(r==t && p==current && !memcmp(&trace,&e,sizeof e));
        assert(step==data_ov002_022ce288.second_result);n++;
    }
    printf("%d slot choices\n",n);
}
