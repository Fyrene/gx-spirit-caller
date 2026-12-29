#include "game/ov011_core.h"
#include "resources.h"
#include "card.h"
#include "display_regs.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define CHECK(x) do { if(!(x)){fprintf(stderr,"%d %s\n",__LINE__,#x);exit(1);} }while(0)
extern int CellAnimation_GetFrameCount(CellAnimation *);
extern int gLayerSpriteMappings[2];
/* Sprite */
static void *emit(int engine,CellAnimation *s,int *xy,int a,int d,void *m,int order,int pri,
                  int pic,int pal,int mode,int mosaic){
    EurSprite part={0};
    part.mode=mode;
    return SpriteList_AddAnimation(engine,s,xy,a,d,m,order,pri,pic,pal,part.mode,mosaic);
}
/* Radar */
static void radar(void){
    int before=duel_live_bytes(0), trials=0;
    SpriteFiles files=gOv011_MapFiles.files[FILES_RADAR];
    SpriteFiles paths={.nanr=files.nanr,.ncer=files.ncer};
    AnimationBank *banks[2];
    CellBank *cells[2];
    void *loaded[2][2];
    CellAnimation *views[2][5]={{0}};
    for(int k=0;k<2;k++)
        pc_load_cell_set(&banks[k],&cells[k],views[k],5,0,0,ENGINE_MAIN,&paths,0,0,loaded[k]);
    SpriteList_Create(1);
    gLayerSpriteMappings[0]=2;
    int matrix[4]={4096,0,0,4096};
    for(int i=0;i<5;i++){
        CHECK(views[0][i] && views[1][i]);
        int frames=CellAnimation_GetFrameCount(views[0][i]);
        CHECK(frames>0);
        for(int tick=0;tick<frames+256;tick++){
            int xy[]={((tick%257)-1)*4096,((tick%200)-4)*4096};
            int mode=i==ANIMATION_ARROW?0x2000:0;
            int frame=tick<frames?tick:FRAME_RUNNING;
            unsigned char oam[2048];
            for(int pass=0;pass<2;pass++){
                memcpy(gOv011_RadarSprites,views[pass],sizeof views[pass]);
                memset(host_oam,0x55,sizeof oam);
                SpriteList_Clear(1);
                (pass?Ov011_AddRadarSprites:eur_radar)(i,frame,2,26,xy,mode,mode?matrix:NULL);
                SpriteList_Send(1);
                if(!pass)memcpy(oam,host_oam,sizeof oam);
                else CHECK(!memcmp(oam,host_oam,sizeof oam));
            }
            CellAnimation *a=views[0][i], *b=views[1][i];
            CHECK(a->cell==b->cell && a->control.active==b->control.active &&
                  a->control.time==b->control.time && a->control.backwards==b->control.backwards);
            trials++;
        }
    }
    SpriteList_Free(1);
    memset(gOv011_RadarSprites,0,sizeof views[0]);
    for(int k=0;k<2;k++)SpriteSet_Free(banks[k],views[k],loaded[k]);
    CHECK(duel_live_bytes(0)==before);
    printf("radar %d frame pairs\n",trials);
}
typedef struct { int f_18,f_1c; } Heap;
static Heap arena;
typedef struct { int group,live; } Entry;
static Entry entries[6];
static int nextGroup;
static int Heap_GetBlockGroup(void *p){return ((Entry *)p)->group;}
static void drop(void *h,void *p){
    CHECK(h==&arena && ((Entry *)p)->live);
    ((Entry *)p)->live=0;
}
/* FreeIfGroup */
static void visit(int id,void (*cb)(void *,void *,int),int group){
    CHECK(id==7 && group==nextGroup++);
    for(int i=0;i<6;i++)if(entries[i].live)cb(&entries[i],&arena,group);
}
/* FreeGroups */
static void groups(void){
    for(int code=0;code<4096;code++){
        unsigned char *p[6];
        arena=(Heap){6,7};
        for(int i=0;i<6;i++){
            int group=(code>>(2*i))&3;
            entries[i]=(Entry){group,1};
            p[i]=Memory_AllocForGroup(1<<i,i&1?-4:4,group);
            memset(p[i],0x41+i,1<<i);
            if(i&1)duel_retain(p[i]);
        }
        nextGroup=0;
        eur_free();
        CHECK(nextGroup==3);
        Memory_FreeGroups();
        Memory_FreeGroups();
        int remaining=0,bytes=0;
        for(int i=0;i<6;i++)if(entries[i].live){
            CHECK(entries[i].group==3 && duel_block_length(p[i])==(size_t)(1<<i));
            for(int j=0;j<(1<<i);j++)CHECK(p[i][j]==0x41+i);
            remaining++;
            bytes+=1<<i;
        }
        CHECK(remaining==arena.f_18 && duel_live_bytes(3)==bytes);
        for(int i=0;i<3;i++)CHECK(!duel_live_bytes(i));
        duel_release_group(3);
    }
    puts("4096 heap mixtures");
}
int main(int argc,char **argv){
    groups();
    CHECK(argc==2 && card_open_eur(argv[1]));
    radar();
}
