#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <nitro/mi.h>
#include <nitro/std.h>
#include "game/ov005_local.h"
#include "font.h"
#include "resources.h"
#include "display_regs.h"
#include "cell_oam.h"
typedef enum ScreenSize ScreenSize;
typedef enum ColorMode ColorMode;
typedef enum ScreenBase ScreenBase;
typedef enum CharBase CharBase;
typedef enum ExtPalette ExtPalette;
typedef union BgControl BgControl;
/* DRAW */
static int raw_oam(Sprite *out,int cap,PcCellParts c,int a,int *pos,int b,int d){
    if(a||b||d||cap<0)abort();
    int n=c.count<(unsigned)cap?(int)c.count:cap;
    for(int i=0;i<n;i++){
        unsigned short v[3];
        memcpy(v,c.data+6*i,6);
        v[0]=(v[0]&0xff00)|((v[0]+pos[1]/4096)&255);
        v[1]=(v[1]&0xfe00)|((v[1]+pos[0]/4096)&511);
        memcpy(out+i,v,6);
    }
    return n;
}
/* UPDATE */
static FILE *trace;
static int pc,draws,updates;
static void record(const void *p,size_t n){if(n && fwrite(p,n,1,trace)!=1)abort();}
static void draw_rows(TreeList *l){
    /* Unused icons retain their old coordinates. Seed both runs identically. */
    if(l->iconsPerRow)memset(l->icons,0xa5,l->iconsPerRow*(l->height/2+2)*sizeof *l->icons);
    (pc?Ov005_DrawTreeList:eur_draw)(l);
    int n=l->height/2+2;
    record(l->rowAreas,n*sizeof *l->rowAreas);
    record(l->rowIds,n*sizeof *l->rowIds);
    for(int i=0;i<n*l->iconsPerRow;i++){
        ListIcon *icon=l->icons+i;
        int v[]={icon->icon,icon->flags,icon->x,icon->y,icon->unk08};
        record(v,sizeof v);
    }
    for(ListRow *r=l->rows;r->id;r++)record(&r->drawnY,sizeof r->drawnY);
    int page=l->page;record(&page,sizeof page);
    record(host_io+4104,8);
    record(l->tiles[0],32*32*l->width);
    draws++;
}
static int update_rows(TreeList *l,int t,void *manager,void *out){
    Sprite *base=*(Sprite **)out;
    int result=(pc?Ov005_UpdateTreeList:eur_update)(l,t,manager,out);
    int v[]={result,l->y,l->direction,l->timer,l->duration,l->spriteCount};
    record(v,sizeof v);
    for(int i=0;i<l->spriteCount;i++)record(base+i,6);
    updates++;
    return result;
}
#define Ov005_DrawTreeList draw_rows
#define Ov005_UpdateTreeList update_rows
/* TREE */
int main(int argc,char **argv){
    CHECK(argc==4);
    pc=atoi(argv[2]);
    trace=fopen(argv[3],"wb");
    CHECK(trace && !tree_main(2,argv) && !fclose(trace));
    CHECK(draws==392 && updates==400);
    printf("rows %d draws, %d updates\n",draws,updates);
}
