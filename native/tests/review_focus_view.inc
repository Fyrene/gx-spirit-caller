#include <stdio.h>
#include "pc/focus_layers.c"
#include "pc/script_owner.c"
static int observe_start(PcScriptSlot *);
#define Script_Start(s) observe_start(s)
#include "pc/focus_switch.c"
#define CHECK(x) do{if(!(x)){fprintf(stderr,"%d %s\n",__LINE__,#x);exit(1);}}while(0)
_Alignas(16) unsigned char host_io[8192];
extern unsigned char data_ov002_022d0f2c[];
PcLifeHud data_ov002_022d1af8;
PcCardFocus data_ov002_022d1b64;
int gManualSort,gDepthBufferW;
static unsigned data_020ce380[1];
static PcScriptSlot slot;
static int shared,visible,hud,expected;
static unsigned long long events;
static void event(int n){
    int flag;
    memcpy(&flag,data_ov002_022d0fe4+16,4);
    CHECK(flag==expected && gManualSort==-1 && gDepthBufferW==-1);
    events=events*16+n;
}
int func_0208cf58(void){event(1);return 1;}
void GX_SetBankForBG(int n){CHECK(n==0x60);event(2);}
void GX_SetGraphicsMode(unsigned a,unsigned b,unsigned c){CHECK(a==1 && !b && c==1);event(3);}
void G3X_InitMtxStack(void){event(4);}
void G3X_SetClearColor(int c,int a,short d,int p,int f){
    CHECK(!c && a==31 && d==0x7fff && p==63 && !f);event(5);
}
unsigned *duel_script_header(unsigned index){CHECK(index==80);return data_020ce380;}
void *Script_Open(unsigned *script){CHECK(script==data_020ce380);event(6);return &slot;}
static int observe_start(PcScriptSlot *s){CHECK(s==&slot);event(7);return (Script_Start)(s);}
int Script_Close(PcScriptSlot *s){CHECK(s==&slot);event(8);return 1;}
int Script_GetSharedValue(int i){CHECK(!i);event(9);return shared;}
int Script_SetSharedValue(unsigned i,unsigned n){CHECK(!i);event(10);shared=(int)n;return 1;}
void CardText_SetVisible(int n){event(11);visible=n;}
void func_ov002_022b303c(PcLifeHud *p,int n){CHECK(p==&data_ov002_022d1af8);event(12);hud=n;}
/* b5180 */
/* 9a414 */
static void replay(unsigned seed,int active,int live,int native){
    events=0;
    slot.script=data_020ce380;slot.flag0=1;data_02194340.state=0;
    expected=active;
    hud=visible=gManualSort=gDepthBufferW=-1;
    shared=(int)(seed*0x1031527u);
    data_ov002_022d1b64=(PcCardFocus){live?&slot:NULL,0x17000,0x1500};
    memset(data_ov002_022d0fe4,0xab,40);
    memset(host_io,(unsigned char)seed,sizeof host_io);
    unsigned short ctl=seed,bg2=seed*17,bg3=~seed;
    memcpy(host_io+0x60,&ctl,2);
    memcpy(host_io+12,&bg2,2);
    memcpy(host_io+14,&bg3,2);
    (native?func_ov002_0229a414:eur_9a414)(active);
    CHECK(slot.flag0==!active && data_02194340.state==!!active);
    CHECK(gManualSort==1 && gDepthBufferW==!active && visible==!!active && hud==!active);
    CHECK(data_ov002_022d1b64.script==(active?&slot:NULL));
    CHECK(data_ov002_022d1b64.texture==0x17000 && data_ov002_022d1b64.palette==0x1500);
    CHECK((unsigned)shared==((seed*0x1031527u & ~4u)|(active?4u:0u)));
}
int main(void){
    CHECK((uintptr_t)data_ov002_022d0f2c+0xc8==(uintptr_t)data_ov002_022d0fe4+16);
    unsigned char io[8192],window[40];
    for(unsigned i=0;i<65536;i++)for(int n=0;n<4;n++){
        int flag=n&1?(i&1?1:-1):0;
        replay(i,flag,n>>1,0);
        unsigned long long ref=events;
        memcpy(io,host_io,sizeof io);
        memcpy(window,data_ov002_022d0fe4,40);
        replay(i,flag,n>>1,1);
        CHECK(events==ref && !memcmp(io,host_io,sizeof io));
        CHECK(!memcmp(window,data_ov002_022d0fe4,40));
    }
    puts("262144 solo view switches agree");
}
