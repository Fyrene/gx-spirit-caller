#undef NDEBUG
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "game/ov014_core.h"
typedef struct { char path[4][4][PATH_SIZE]; int offsets[4][2], count, ready, callback; } Trace;
static Trace trace;
static CharaMakePlayer owner;
static char *pal[2];
#define gOv014_Player owner
#define gOv014_PlayerPalettes pal
#define MIi_CpuClearFast(v,p,n) memset(p,v,n)
#define Sprite_DoNothing() do {assert(!trace.ready);trace.ready=1;} while(0)
#define Ov014_SendPlayerPalettes send_palette
static void send_palette(void){}
#define VBlank_SetCallback(f) do {assert((f)==send_palette && trace.count==4);trace.callback++;} while(0)
static void load(AnimationBank **a,CellBank **b,CellAnimation **c,int x,int y,int engine,
                 SpriteFiles *files,int ext,int size,void **out) {
    int i=trace.count++;
    assert(i<4 && trace.ready && !pal[0] && !pal[1]);
    assert(a==&owner.parts[i].animationBank && b==&owner.parts[i].cellBank);
    assert(c==&owner.parts[i].sprite && out==owner.parts[i].files);
    assert(engine==ENGINE_MAIN && ext==1 && size==EXTENDED_PALETTE_SIZE);
    trace.ready=0; trace.offsets[i][0]=x; trace.offsets[i][1]=y;
    SpriteFiles f;
    memcpy(&f,files,sizeof f);
    char *paths[]={f.ncer,f.nanr,f.ncgr,f.nclr};
    for(int j=0;j<4;j++) strcpy(trace.path[i][j],paths[j]);
}
#define SpriteSet_Load load
#include "pc/creation/Ov014_InitPlayer.c"
/* EUR */
int main(void){
    /* CHECKS */
    int count=0;
    for(int started=0;started<2;started++)
    for(int h=1;h<=HAIR_KINDS;h++)
    for(int f=1;f<=FACE_KINDS;f++){
        Trace expected;
        CharaMakePlayer old;
        for(int pc=0;pc<2;pc++){
            memset(&trace,0,sizeof trace);
            memset(&owner,0,sizeof owner);
            owner.started=started; owner.face=f; owner.hair=h;
            owner.disk=owner.clothes=5;
            pal[0]=pal[1]=(char *)&owner;
            assert((pc?Ov014_InitPlayer:eur_player)(&owner)==1);
            assert(trace.callback==1 && !trace.ready);
            if(!pc){memcpy(&expected,&trace,sizeof trace);memcpy(&old,&owner,sizeof owner);}
            else assert(!memcmp(&trace,&expected,sizeof trace) && !memcmp(&old,&owner,sizeof owner));
        }
        count++;
    }
    printf("%d player initializations\n",count);
}
