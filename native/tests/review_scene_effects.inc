#undef NDEBUG
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "states.h"
#include "views.h"
/* TYPES */
static Pair slots[16];
static int hud;
PcBoardEffects gOv002_SpriteEffects;
PcLifeHud gOv002_DuelStatus;
_Alignas(4) static char gOv002_BoardView[16];
static Obj obj;
static BoardTerrain terrain;
typedef struct {int n,v[80];} Trace;
static Trace trace;
static int log_call(int a,int b,int c,int d){
    assert(trace.n<=76);
    int args[]={a,b,c,d};
    memcpy(trace.v+trace.n,args,sizeof args);trace.n+=4;return 0;
}
#define Sound_SetVolume(a,b,c) log_call(1,a,b,c)
#define Sound_PlayEffect(a,b,c,d) log_call(2,a,b,(c)*2+(d))
#define Sound_FadeOut(a,b) log_call(3,a,b,0)
#define Script_SetSharedValue(a,b) log_call(4,a,b,0)
#define pc_board_music() 37
#define Ov002_GetFieldSpellSound(x) (((x)&1)?19:0)
const BoardTerrain *Ov002_FindFieldSpellEntry(int id){
    log_call(5,id,0,0);
    return id==2?NULL:&terrain;
}
static void log_effect(void *p,int id,int flags,int *a,int *b){
    assert(p==slots||p==gOv002_SpriteEffects.slots);
    log_call(6,id,flags,0);
    if(a)log_call(7,a[0],a[1],a[2]);
    if(b)log_call(8,b[0],b[1],b[2]);
}
#define Ov002_StartSpriteEffect log_effect
static void *Ov002_FetchBoardCardEntry(char *p,int a,int b,int c){
    assert(p==gOv002_BoardView);log_call(9,a,b,c);return p;
}
static int Ov002_GetDuelEffectPosition(char *p,int a,int b,int c,int *out){
    assert(p);out[0]=a-7;out[1]=b;out[2]=c-67;return log_call(10,a,b,c);
}
static void *Script_FindObject(void *p,int a,int b){
    assert(p==&obj);log_call(11,a,b,0);return p;
}
static void ScriptObject_SetValue(void *p,int i,int v){
    assert(p==&obj);log_call(12,i,v,0);
}
static int gOv002_DuelInfo[2],options;
static BoardPopup popup={.camera={-7,1,88,-6,5,4}};
#define Script_GetSharedValue(x) (options&2)
#define Card_IsToon(x) (!!(options&4))
#define Ov002_GetSummonView(p,id,z,a,b) (log_call(13,id,a,b),options&1?&popup:NULL)
#define Ov002_GetCardViewInfo(p,id,z,a,b) log_call(14,id,a,b)
/* SOURCES */
_Static_assert(offsetof(State,c54)==0xc54 && offsetof(State,d30)==0xd30,"EUR state");
static int summon(char *p){return eur_popup((State *)p);}
int main(void){
    int (*ref[])(char *)={eur_bb294,eur_bc4fc,eur_bca80,summon};
    int (*pc[])(BoardMessage *)={Ov002_UpdateSlotLinkEffect,Ov002_UpdateFieldSpellEffect,Ov002_UpdateExodiaEffect,Ov002_UpdateSummonEffect};
    for(int k=0;k<4;k++){
        int n=0;
        for(int step=0;step<7;step++)
        for(int timer=0;timer<=(k==3?80:301);timer++)
        for(int i=0;i<(k==3?480:64);i++){
            int id=k==3?65:k==0?0x39:0x15;
            memset(slots,0,sizeof slots);
            memset(&gOv002_SpriteEffects,0,sizeof gOv002_SpriteEffects);
            slots[i%16]=(Pair){!(i&16),id+(i>>5)};
            gOv002_SpriteEffects.slots[i%16]=(BoardEffect){i&16?NULL:&obj,id+(i>>5)};
            terrain.idx=i&1?65535:7;
            BoardMessage m={.step=step,.timer=timer,.mode=7,.enabled=1,.flag=i>>2,.other=i&8,.card_id=i%4};
            m.scripts[0]=&obj;
            if(k==3){
                int ids[]={0x129e,0x1386,0x1387,0x1388,0x154b,0x19a3,0x19a4,0x19a5,0xfe0,1};
                options=i%8;m.hasPopup=i%2;m.value=(i/8)%3;m.modelId=ids[(i/24)%10];
                m.selected.side=i/240;m.selected.slot=i%5;m.selected.index=timer;
                gOv002_DuelInfo[1]=timer&1;
                gOv002_BoardView[0]=i&1;
                memcpy(gOv002_BoardView+12,&m.modelId,4);
            }
            unsigned short src=timer*71+i,dst=src*51+3;
            memcpy(&m.source,&src,2);memcpy(&m.destination,&dst,2);
            gOv002_BoardView[11]=(i&1)?(char)128:0;
            hud=gOv002_DuelStatus.visible=i&1;
            _Alignas(8) char raw[0xd38];
            memcpy(raw,(char *)&m+8,sizeof raw);
            memcpy(raw,&m.scripts[0],8);
            trace=(Trace){0};
            int r=ref[k](raw);Trace expected=trace;trace=(Trace){0};
            assert(pc[k](&m)==r && hud==gOv002_DuelStatus.visible);
            assert(!memcmp(raw+8,(char *)&m+16,sizeof raw-8));
            assert(!memcmp(&trace,&expected,sizeof trace));n++;
        }
        printf("%d pairs for effect %d\n",n,k);
    }
}
