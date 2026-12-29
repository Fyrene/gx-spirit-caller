/* Capture drawing and state at the same OAM, blending and random boundaries. */
#include "life_hud.h"
#include "game/scene2d.h"
#include "game/ov002_duel.h"
#include "card.h"
#include <nitro/fx_mtx.h>
#include <nitro/g2.h>
#include <nnsys/g2d.h>
#include <stdio.h>
#include <string.h>
#define CHECK(x) do { if(!(x)){fprintf(stderr,"%d %s\n",__LINE__,#x);return 1;} } while(0)
extern int gOv002_DuelInfo[],gRandSeed;
extern u8 gOv002_DuelSpriteOamManager[],host_io[],host_palette[],host_oam[];
extern int rand(void);
extern void G2x_SetPlaneBrightness(volatile u16 *,int,int);
static short gSinCosTable[8192];
#define Sprite ReferenceHudSprite
typedef struct { u32 attr; u16 tile,pad; } Sprite;
typedef struct { int value; } Player;
typedef struct { char pad[0x4c]; Player players[2]; int phase,mode; } State3fbc;
typedef struct {
    int head[2], phase, side, fields[3], progress, rest[11];
    Player players[2];
    int timer, mode;
} State4588;
_Static_assert(offsetof(SharedState,duelType)==0xb88 && offsetof(Ov002Duel,turnCount)==0x1cf0,
               "EUR match and turn globals");
_Static_assert(offsetof(State4588,players)==offsetof(PcLifeHud,change) &&
               offsetof(State3fbc,mode)==offsetof(PcLifeHud,mode) &&
               sizeof(PcLifeHud)==27*4,"life draw fields");
#include <nitro/gx.h>
#include "records.h"
#include "resources.h"
extern int Vram_ResetBgBanks(void),Vram_ResetObjBanks(void),Ov002_IsWaitingForPlayer(int);
extern u8 host_obj_tiles[2][0x40000];
typedef struct { int head[9],value[2],pad[4],timer[2],delta[2]; } State394c;
struct FuncOv002022b36f0Self { char pad[52]; int tbl_a[64]; };
#define DISP (*(volatile unsigned int *)host_io)
#define F(o) (*(int *)(self + (o)))
#include "review_hud_eur.inc"
#undef Sprite

typedef struct {
    PcLifeHud state;
    int rng;
    u8 io[96],pal[8],obj[1024];
} Frame;
static int compare(int kind,int index,PcLifeHud input) {
    Frame pair[2];
    for(int native=0;native<2;native++) {
        Frame *capture=&pair[native];
        PcLifeHud *hud=&capture->state;
        *hud=input;
        gRandSeed=0x5bc7+index;
        memset(host_io,index,96);
        memset(host_palette+0x3f8,index,8);
        memset(host_oam,index,1024);
        NNS_G2dInitOamManagerModule();
        CHECK(NNS_G2dGetNewOamManagerInstance(gOv002_DuelSpriteOamManager,0,128,0,32,0));
        if(native) {
            if(kind==0) Ov002_DrawLifePointChange(hud,index&1);
            if(kind==1) Ov002_DrawPortraitsAndTurn(hud);
            if(kind==2) Ov002_DrawResultBanner(hud);
        } else {
            if(kind==0) static_reference_3fbc((State3fbc *)hud,index&1);
            if(kind==1) static_reference_4588((State4588 *)hud);
            if(kind==2) static_reference_4df0((int *)hud);
        }
        NNS_G2dApplyOamManagerToHW(gOv002_DuelSpriteOamManager);
        capture->rng=gRandSeed;
        memcpy(capture->io,host_io,96);
        memcpy(capture->pal,host_palette+0x3f8,8);
        memcpy(capture->obj,host_oam,1024);
    }
    for(size_t i=0;i<sizeof(Frame);i++) {
        unsigned char a=((unsigned char *)pair)[i],b=((unsigned char *)(pair+1))[i];
        if(a!=b){
            fprintf(stderr,"kind %d input %d byte %zu EUR %u PC %u\n",kind,index,i,a,b);
            return 1;
        }
    }
    return 0;
}
extern void duel_keys_update(unsigned short);
static int latch(void){
    _Static_assert(offsetof(Keys,held)==0x52 && offsetof(Keys,pressed)==0x54,"key word");
    unsigned wrong=0,steps=0;
    for(int mask=0;mask<=0x2fff;mask++) {
        if(mask&0x1000) continue;
        const unsigned short sequence[]={0,mask,mask,mask&0x555,0};
        for(int t=0;t<5;t++){
            duel_keys_update(sequence[t]);
            unsigned short current;
            memcpy(&current,(const char *)&gKeys+0x52,2);
            CHECK(current==sequence[t]);
            PcLifeHud state={.held=-1};
            Ov002_SetDuelStatusVisible(&state,t&1);
            CHECK(state.visible==(t&1));
            wrong+=state.held!=(current==0);
            steps++;
        }
    }
    printf("HUD latch %u differences in %u steps\n",wrong,steps);
    return wrong!=0;
}
#include "review_hud_steps.inc"
int main(int argc,char **argv){
    CHECK(argc==3 && card_open_eur(argv[1]));
    CHECK(card_main_data(0x020bef80,gSinCosTable,sizeof gSinCosTable));
    CHECK(!latch());
    CHECK(duel_records_load("duel-records.bin"));
    gSave.language=1;
    CHECK(!transitions() && !display());
    CHECK(!images(argv[2]));
    const int values[]={0,-1,9,-10,99,-100,999,-1000,8000,-9999,10000,-99999};
    int calls[3]={0};
    for(int phase=0;phase<=256;phase++) for(int mode=0;mode<6;mode++)
    for(int j=0;j<12;j++) for(int side=0;side<4;side++) {
        gOv002_DuelInfo[1]=side>>1;
        PcLifeHud hud={.scale=phase,.mode=mode,.progress=j%5,.first=j%3-1,
            .slide={(phase+17*j)%257},.change={values[j],values[j]}};
        int i=calls[0]++;
        CHECK(!compare(0,i,hud));
        gSharedState.duelType=j%2;
        gOv002_Duel.turnCount=(phase+j)%103;
        CHECK(!compare(1,calls[1]++,hud));
    }
    for(int tick=0;tick<=256;tick++) for(int state=0;state<4;state++){
        PcLifeHud hud={.enabled=state&1,.visible=state>>1,.countdown=tick};
        CHECK(!compare(2,calls[2]++,hud));
    }
    printf("HUD values %d, turn frames %d, countdowns %d\n",calls[0],calls[1],calls[2]);
}
