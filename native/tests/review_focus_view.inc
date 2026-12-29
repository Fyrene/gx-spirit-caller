#include <stdio.h>
#include "pc/focus_layers.c"
#include "pc/script_owner.c"
static int observe_start(PcScriptSlot *);
#define Script_Start(s) observe_start(s)
#include "pc/focus_switch.c"
#define CHECK(x) do{if(!(x)){fprintf(stderr,"%d %s\n",__LINE__,#x);exit(1);}}while(0)
_Alignas(16) unsigned char host_io[8192];
extern unsigned char gOv002_DuelScene[];
PcLifeHud gOv002_DuelStatus;
PcCardFocus gOv002_CardTextView;
int gManualSort,gDepthBufferW;
static unsigned gCardTextViewScript[1];
static PcScriptSlot slot;
static int shared,visible,hud,expected;
static unsigned long long events;
static void event(int n){
    int flag;
    memcpy(&flag,gOv002_SubBg3Transform+16,4);
    CHECK(flag==expected && gManualSort==-1 && gDepthBufferW==-1);
    events=events*16+n;
}
int Vram_ResetBgBanks(void){event(1);return 1;}
void GX_SetBankForBG(int n){CHECK(n==0x60);event(2);}
void GX_SetGraphicsMode(unsigned a,unsigned b,unsigned c){CHECK(a==1 && !b && c==1);event(3);}
void G3X_InitMtxStack(void){event(4);}
void G3X_SetClearColor(int c,int a,short d,int p,int f){
    CHECK(!c && a==31 && d==0x7fff && p==63 && !f);event(5);
}
unsigned *duel_script_header(unsigned index){CHECK(index==80);return gCardTextViewScript;}
void *Script_Open(unsigned *script){CHECK(script==gCardTextViewScript);event(6);return &slot;}
static int observe_start(PcScriptSlot *s){CHECK(s==&slot);event(7);return (Script_Start)(s);}
int Script_Close(PcScriptSlot *s){CHECK(s==&slot);event(8);return 1;}
int Script_GetSharedValue(int i){CHECK(!i);event(9);return shared;}
int Script_SetSharedValue(unsigned i,unsigned n){CHECK(!i);event(10);shared=(int)n;return 1;}
void CardText_SetVisible(int n){event(11);visible=n;}
void Ov002_SetDuelStatusVisible(PcLifeHud *p,int n){CHECK(p==&gOv002_DuelStatus);event(12);hud=n;}
/* b5180 */
/* 9a414 */
static void replay(unsigned seed,int active,int live,int native){
    events=0;
    slot.script=gCardTextViewScript;slot.flag0=1;gScriptPlayer.state=0;
    expected=active;
    hud=visible=gManualSort=gDepthBufferW=-1;
    shared=(int)(seed*0x1031527u);
    gOv002_CardTextView=(PcCardFocus){live?&slot:NULL,0x17000,0x1500};
    memset(gOv002_SubBg3Transform,0xab,40);
    memset(host_io,(unsigned char)seed,sizeof host_io);
    unsigned short ctl=seed,bg2=seed*17,bg3=~seed;
    memcpy(host_io+0x60,&ctl,2);
    memcpy(host_io+12,&bg2,2);
    memcpy(host_io+14,&bg3,2);
    (native?Ov002_SetCardTextView:eur_9a414)(active);
    CHECK(slot.flag0==!active && gScriptPlayer.state==!!active);
    CHECK(gManualSort==1 && gDepthBufferW==!active && visible==!!active && hud==!active);
    CHECK(gOv002_CardTextView.script==(active?&slot:NULL));
    CHECK(gOv002_CardTextView.texture==0x17000 && gOv002_CardTextView.palette==0x1500);
    CHECK((unsigned)shared==((seed*0x1031527u & ~4u)|(active?4u:0u)));
}
int main(void){
    CHECK((uintptr_t)gOv002_DuelScene+0xc8==(uintptr_t)gOv002_SubBg3Transform+16);
    unsigned char io[8192],window[40];
    for(unsigned i=0;i<65536;i++)for(int n=0;n<4;n++){
        int flag=n&1?(i&1?1:-1):0;
        replay(i,flag,n>>1,0);
        unsigned long long ref=events;
        memcpy(io,host_io,sizeof io);
        memcpy(window,gOv002_SubBg3Transform,40);
        replay(i,flag,n>>1,1);
        CHECK(events==ref && !memcmp(io,host_io,sizeof io));
        CHECK(!memcmp(window,gOv002_SubBg3Transform,40));
    }
    puts("262144 solo view switches agree");
}
