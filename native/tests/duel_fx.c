#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include "nnsys/g2d.h"
#include "nitro/fx_mtx.h"
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"failure line %d\n",__LINE__); return 1; } } while (0)
extern int duel_records_load(const char *);
extern void Ov002_PrepareCardRotations(void);
short gSinCosTable_QuarterTurn[2], gSinCosTable_Deg270[2];
extern int gOv002_CardRotationAffines[2];
extern char gOv002_BoardOamManager[28];
extern unsigned char host_oam[2048];
typedef struct { short v[12]; } Big;
typedef struct { unsigned short v[4]; } Small;
typedef struct { char pad[0x68]; short v[16]; } Obj;
Big gDefaultLightDirections;
Small gScriptLightColours;
extern int Script_ResetLights(Obj *);
struct M43 { int m[12]; };
extern int MTX_Inverse43(struct M43 *,struct M43 *);
extern void MTX_Concat43(struct M43 *,struct M43 *,struct M43 *);
extern void MTX_RotY33_(int *,int,int);
extern void MTX_RotZ33_(int *,int,int);
extern void MTX_ScaleApply22(int *,int *,int,int);
extern void FX_InvAsync(unsigned);
extern long long FX_GetDivResultFx64c(void);
#include <nitro/mi.h>
extern void SpriteList_HideAll(int);
typedef struct { void *first,*second; } Buffers;
extern Buffers gSpriteQueues;
extern unsigned long long _u32_div_f(unsigned,unsigned);
static int check_memory(void) {
    uint32_t words[258]={0};
    gSpriteQueues=(Buffers){words+1,(void *)0x07000400};
    SpriteList_HideAll(1);
    SpriteList_HideAll(2);
    CHECK(!words[0] && !words[257]);
    for (int i=1;i<=256;i++) CHECK(words[i]==0xc0);
    CHECK(!memcmp(host_oam+1024,words+1,1024));
    MI_CpuFill8(words+1,0x55,1024);
    MIi_CpuClear16(0x1234,words+2,2);
    CHECK(words[1]==0x55555555 && words[2]==0x55551234);
    MIi_CpuCopyFast(words+1,(void *)0x06600000,1024);
    MIi_CpuClearFast(0,words+1,1024);
    MIi_CpuCopy16((void *)0x06600000,words+1,6);
    CHECK(words[1]==0x55555555 && words[2]==0x1234 && !words[3]);
    CHECK(_u32_div_f(0xffffffff,4)==0x33fffffffULL);
    gSpriteQueues=(Buffers){0};
    return 0;
}
extern int check_duel_storage(void);
extern int check_fit_tables(void);
/* Cross-check overlapping BSS labels using the original command callers.
 * 022d1410+618 and 022d1910+118 address the same pair of board fields. */
extern void Ov002_CommandStartDuel(void),Ov002_CommandShowAttackSelection(void);
extern unsigned char gOv002_CommandQueue[],gOv002_DuelScene[],gOv002_SubBg3Transform[];
extern unsigned char gOv002_BoardView[],data_ov002_022d1910[],gOv002_CardInfo[];
extern int gOv002_DuelBanner[],gOv002_DuelEffects[];
static int read_word(const unsigned char *p) { int x; memcpy(&x,p,4); return x; }
static int check_screen_commands(void) {
    unsigned char *command=gOv002_CommandQueue;
    int active=31;
    memset(command,0,0x814);
    memcpy(command+0x80c,&active,4);
    Ov002_CommandStartDuel();
    CHECK(read_word(command+0x810)==1 && read_word(command+0x80c)==31);
    CHECK(read_word(gOv002_DuelScene+0xdc)==0x2a30);
    CHECK(read_word(gOv002_SubBg3Transform+0x24)==0x2a30);
    gOv002_DuelBanner[0]=1;
    Ov002_CommandStartDuel();
    CHECK(read_word(command+0x80c)==31);
    gOv002_DuelBanner[0]=0;
    gOv002_DuelEffects[0xc54/4]=0x1a;
    Ov002_CommandStartDuel();
    CHECK(read_word(command+0x80c)==31);
    gOv002_DuelEffects[0xc54/4]=0;
    Ov002_CommandStartDuel();
    CHECK(!read_word(command+0x80c));
    for (int side=0;side<2;side++) {
        command[1]=side<<7;
        memcpy(command+0x80c,&active,4);
        Ov002_CommandShowAttackSelection();
        CHECK(!read_word(command+0x80c));
        CHECK(read_word(gOv002_BoardView+0x628)==side);
        CHECK(read_word(gOv002_BoardView+0x620)==1);
        CHECK(read_word(gOv002_BoardView+0x62c)==-1);
        CHECK(read_word(data_ov002_022d1910+0x118)==-1);
        CHECK(read_word(data_ov002_022d1910+0x11c)==-1);
        CHECK(read_word(gOv002_CardInfo+0x20)==1);
        CHECK((read_word(data_ov002_022d1910+0xec)&65535)==65535);
    }
    puts("Original duel commands 1, 9 and 36, busy gates, both sides and shared BSS OK");
    return 0;
}
#include "duel_transfers.h"
extern int check_gfd(void),check_g3(void),check_camera(void);
int main(void) {
    extern int check_pools(void); CHECK(check_pools());
    extern int check_lists(void); CHECK(check_lists());
    CHECK(check_camera()==0);
    extern int check_commands(void);
    CHECK(check_commands()==0);
    CHECK(check_g3()==0);
    CHECK(check_gfd()==0);
    CHECK(check_transfers()==0);
    CHECK(check_memory()==0);
    CHECK(check_duel_storage()==0);
    CHECK(check_screen_commands()==0);
    extern int load_card_views(void); CHECK(load_card_views());
    CHECK(check_fit_tables()==0);
    extern int check_card_views(void);
    CHECK(check_card_views());
    extern int check_card_query(void); CHECK(check_card_query());
    extern int release_card_views(void); CHECK(release_card_views());
    extern int check_duel_entry(void); CHECK(check_duel_entry());
    static short trig[8192];
    CHECK(duel_records_load("build/duel-records.bin"));
    FILE *f=fopen("build/duel-fx.bin","rb");
    CHECK(f && fread(trig,sizeof trig,1,f) && fread(&gDefaultLightDirections,24,1,f)
            && fread(&gScriptLightColours,8,1,f) && fgetc(f)==EOF);
    fclose(f);
    memcpy(gSinCosTable_QuarterTurn,trig+2048,4);
    memcpy(gSinCosTable_Deg270,trig+6144,4);
    NNS_G2dInitOamManagerModule();
    for (int screen=0;screen<2;screen++) {
        void *m=gOv002_BoardOamManager;
        CHECK(NNS_G2dGetNewOamManagerInstance(m,0,128,0,2,screen));
        Ov002_PrepareCardRotations();
        CHECK(gOv002_CardRotationAffines[0]==0 && gOv002_CardRotationAffines[1]==1);
        int zero[4]={0};
        CHECK(NNS_G2dEntryOamManagerAffine(m,zero)==0xfffe);
        NNS_G2dApplyOamManagerToHW(m);
        const short expect[]={0,256,-256,0,0,-256,256,0};
        for (int i=0;i<8;i++)
            CHECK(!memcmp(host_oam+1024*screen+8*i+6,&expect[i],2));
    }
    Obj o={0};
    CHECK(Script_ResetLights(&o)==1);
    for (int i=0;i<4;i++) {
        for (int j=0;j<3;j++)
            CHECK(o.v[4*i+j]==(gDefaultLightDirections.v[3*i+j]>0 ? 2365 : -2365));
        CHECK(o.v[4*i+3]==gScriptLightColours.v[i]);
    }
    for (int i=0;i<4096;i++) {
        int s=trig[2*i],c=trig[2*i+1],scaled[4],y[9],z[9];
        struct Mtx22 a;
        MTX_Rot22_(&a,s,c);
        MTX_ScaleApply22(a.m,scaled,8192,4096);
        MTX_RotY33_(y,s,c);
        MTX_RotZ33_(z,s,c);
        CHECK(y[0]==c && y[2]==-s && y[4]==4096 && y[6]==s && y[8]==c);
        CHECK(!y[1] && !y[3] && !y[5] && !y[7]);
        CHECK(scaled[0]==2*z[0] && scaled[1]==2*z[1] && scaled[2]==z[3] && scaled[3]==z[4]);
        CHECK(z[8]==4096 && !z[2] && !z[5] && !z[6] && !z[7]);
    }
    struct M43 a={{8192,0,0,0,-4096,0,0,0,4096,8192,4096,-4096}},inv=a;
    CHECK(MTX_Inverse43(&inv,&inv)==0);
    MTX_Concat43(&a,&inv,&inv);
    for (int i=0;i<12;i++) CHECK(inv.m[i]==(i<9 && !(i%4) ? 4096 : 0));
    FX_InvAsync((unsigned)-8192);
    CHECK(FX_GetDivResultFx64c()==-2147483648LL);
    puts("EUR duel storage, 1706 lookups, four slot callbacks and two command 54 callers on both sides OK");
    puts("EUR duel: 2 OAM banks, 4096 rotations, inverse and four lights OK");
    return 0;
}
