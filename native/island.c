#include "room.h"
#include "island.h"
#include "story.h"
#include "game/newgame.h"
#include <stdio.h>
#include <string.h>

static struct {
    char magic[4];
    u16 region[5][512*512],overview[256*256];
    unsigned char picker[256*256],mask[5][1024];
} world;
extern void func_02018ecc(int,int *,int *);
extern void func_02019160(int);
#include "game/system_work.h"

int island_load(void) {
    FILE *f=fopen("island.bin","rb");
    if (!f) return 0;
    int ok=fread(&world,sizeof world,1,f)==1 && !memcmp(world.magic,"MAP1",4);
    fclose(f);
    return ok;
}

static int passable(int area,int x,int y) {
    if ((unsigned)x>=512 || (unsigned)y>=512) return 0;
    return world.mask[area-1][y/16*32+x/16]!=(area==5);
}

static void position(int area,int x,int y) {
    int pair[2]={x*4096,y*4096};
    func_02019160(area);
    memcpy(GetSystemWork()+0x908,pair,sizeof pair);
}

static int clamp(int x,int limit) { return x<0?0:x>limit?limit:x; }

static void land(int area,int *x,int *y) {
    int distance=512*512;
    for (int j=8;j<512;j+=16) for (int i=8;i<512;i+=16) {
        int d=(i-256)*(i-256)+(j-256)*(j-256);
        if (d<distance && passable(area,i,j)) {
            distance=d;
            *x=i; *y=j;
        }
    }
}

void island_tick(Input p) {
    static const char *names[]={"Centre","Ouest","Sud","Est","Nord"};
    int area=((char *)GetSystemWork())[0x8d0]&15,x,y;
    func_02018ecc(0,&x,&y);
    x/=4096; y/=4096;
    if (area<1 || area>5) area=2;
    if (!passable(area,x,y)) land(area,&x,&y);
    if ((p.pressed&2) || (p.touch && p.x>=192 && p.y>=139)) { stage=ROOM; return; }
    if (p.touch && (unsigned)p.x<192 && (unsigned)p.y<192) {
        int id=world.picker[(p.y*4/3)*256+p.x*4/3];
        if (id>0 && id<=5 && area!=id) { area=id; land(area,&x,&y); }
    }
    int dx=!!(p.pressed&16)-!!(p.pressed&32),dy=!!(p.pressed&128)-!!(p.pressed&64);
    for (int i=0;i<8;i++) {
        if (passable(area,x+dx,y)) x+=dx;
        if (passable(area,x,y+dy)) y+=dy;
    }
    position(area,x,y);
    int left=clamp(x-128,256),top=clamp(y-96,320);
    static u16 frame[N*2];
    for (int j=0;j<H;j++) {
        memcpy(frame+j*W,world.region[area-1]+(j+top)*512+left,W*2);
        for (int i=0;i<192;i++) frame[N+j*W+i]=world.overview[j*4/3*256+i*4/3];
    }
    image(0,frame); image(N,frame+N);
    box(x-left-3<0?0:x-left-3,clamp(y-top-3,185),7,7,0x081931);
    box(clamp(x-left-2,251),clamp(y-top-2,187),5,5,0xffc641);
    box(192,H,64,H,0x0b2045);
    label(199,H+14,names[area-1],0xffffff);
    button(194,141,60,44,"Retour",0);
}

int island_test(void) {
    game_tick((Input){.pressed=2});
    game_tick((Input){.touch=1,.x=239,.y=98});
    game_tick((Input){.touch=1,.x=80,.y=116});
    if (stage!=ISLAND) return 43;
    int x,y;
    func_02018ecc(0,&x,&y);
    if (x!=80*4096 || y!=318*4096) return 44;
    for (int i=0;i<8;i++) game_tick((Input){.pressed=16});
    func_02018ecc(0,&x,&y);
    if (x!=95*4096 || y!=318*4096) return 45;
    for (int id=1;id<=5;id++) {
        int i=0;
        while (i<192*192 && world.picker[i/192*4/3*256+i%192*4/3]!=id) i++;
        if (i==192*192) return 46;
        game_tick((Input){.touch=1,.x=i%192,.y=i/192});
        func_02018ecc(0,&x,&y);
        if ((((char *)GetSystemWork())[0x8d0]&15)!=id || !passable(id,x/4096,y/4096)) return 47;
    }
    game_tick((Input){.pressed=2});
    if (stage!=ROOM || !save_slot(story_save_path)) return 48;
    memset(&data_02104f4c,0,sizeof data_02104f4c);
    if (!load_slot(story_save_path)) return 49;
    resume_slot();
    int a,b;
    func_02018ecc(0,&a,&b);
    if (x!=a || y!=b || (((char *)GetSystemWork())[0x8d0]&15)!=5) return 50;
    puts("Island: five regions, west boundary and position reload OK");
    return 0;
}
