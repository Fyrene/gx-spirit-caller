#include "game/ov011_core.h"
#include "card.h"
#include "resources.h"
#include <stdio.h>
#include <stddef.h>
#include <string.h>
#define CHECK(x) do { if(!(x)){fprintf(stderr,"%d %s\n",__LINE__,#x);return 1;} } while(0)
extern void Ov011_InitGrid(WalkGrid *,u32,u32),Ov011_AddGridTiles(WalkGrid *,char *);
extern int pc_create_map_finder(MapWork *);
_Static_assert(sizeof(GridTile)==4 && sizeof(RouteTile)==4 && offsetof(RouteTile,y)==2,"tile words");
static int sheets(void){
    WalkGrid *g=&gOv011_WalkGrid;
    unsigned char table[5][4];
    CHECK(card_overlay_data(11,0x021d3904-0x021c9d60,table,sizeof table));
    Ov011_InitGrid(g,32,32);
    unsigned short all[5][1024];
    for(int k=0;k<5;k++){
        unsigned address;
        memcpy(&address,table[k],4);
        char name[40];
        CHECK(card_overlay_data(11,address-0x021c9d60,name,sizeof name));
        CHECK(memchr(name,0,sizeof name) && !strcmp(name,gOv011_WalkMapPaths.walkMaps[k+1]));
        unsigned char *file=File_Load(name,4,0);
        CHECK(file && card_length(file)>=540+28+2048 && !memcmp(file+540,"BGDT",4));
        memcpy(all[k],file+540+28,sizeof all[k]);
        Task_InvokeLocked(file);
        Ov011_AddGridTiles(g,gOv011_WalkMapPaths.walkMaps[k+1]);
        const int cap[]={1024,2048,4096,4096,8192};
        CHECK(g->count==1024*(k+1) && g->capacity==cap[k]);
        for(int i=0;i<g->count;i++) CHECK(g->tiles[i].colour==(all[i/1024][i%1024]&15));
        for(int i=g->count;i<g->capacity;i++) CHECK(!g->tiles[i].colour);
    }
    for(int k=0;k<5;k++){
        Ov011_LoadWalkGrid(32,32,gOv011_WalkMapPaths.walkMaps[k+1]);
        for(int bit=0;bit<16;bit++){
            Ov011_SetWalkGridColours(1<<bit);
            for(int i=0;i<1024;i++)
                CHECK(Ov011_IsTileBlocked(g,i%32,i/32)==((all[k][i]&15)==bit));
        }
    }
    Ov011_FreeWalkGrid();
    return 0;
}
static int paths(void){
    MapWork *m=&data_ov011_021d4000.work;
    CHECK(pc_create_map_finder(m) && !pc_create_map_finder(m));
    RouteFinder *f=m->pathFinder;
    CHECK(f && f==gOv011_Map.pathFinder && !((uintptr_t)f%_Alignof(RouteFinder)));
    CHECK(duel_block_length(f)==sizeof *f && f->width==32 && f->bucketCount==512);
    for(int i=0;i<512;i++){
        RouteBucket *b=&f->buckets[i];
        CHECK(!b->count && b->capacity==8 && b->nodes);
        for(int j=0;j<8;j++) CHECK(!b->nodes[j]);
    }
    RouteTile samples[256];
    f->search.route=samples;
    for(unsigned hi=0;hi<256;hi++){
        for(unsigned i=0;i<256;i++){
            unsigned short pair[]={(hi<<8)|i,65535-((hi<<8)|i)};
            memcpy(&samples[i],pair,4);
        }
        for(int i=0;i<256;i++){
            int x,y;
            short packed[2];
            memcpy(packed,(char *)samples+i*4,4);
            Ov011_GetPathTile(f,i,&x,&y);
            CHECK(x==packed[0] && y==packed[1]);
        }
    }
    f->search.route=NULL;
    WalkGrid *g=&gOv011_WalkGrid;
    Ov011_InitGrid(g,5,5);
    Ov011_SetWalkGridColours(1);
    g->tiles[0].colour=g->tiles[18].colour=1;
    Ov011_SetPathStart(f,8<<12,8<<12);
    Ov011_SetPathGoal(f,56<<12,56<<12);
    Ov011_FindPath(f);
    CHECK(!Ov011_IsPathFound(f) && !f->search.route);
    g->tiles[6].colour=g->tiles[12].colour=1;
    Ov011_SetPathGoal(f,56<<12,56<<12);
    Ov011_FindPath(f);
    CHECK(Ov011_IsPathFound(f) && Ov011_GetPathTileCount(f)==4);
    for(int i=0;i<4;i++){
        int x,y;
        Ov011_GetPathTile(f,i,&x,&y);
        CHECK(x==i && y==i);
    }
    Ov011_FreeWalkGrid();
    Ov000_FreeSearch(&f->search);
    if(f->search.route) Task_InvokeLocked(f->search.route);
    for(int i=0;i<512;i++) Task_InvokeLocked(f->buckets[i].nodes);
    Task_InvokeLocked(f->buckets);
    Task_InvokeLocked(f);
    m->pathFinder=NULL;
    return 0;
}
#include "review_grid_routes.inc"
#include "review_grid_nodes.inc"
int main(int argc,char **argv){
    CHECK(argc==2 && card_open_eur(argv[1]) && pc_map_tables_load());
    int before=duel_live_bytes(0);
    CHECK(!sheets() && !paths() && !island() && !people() && !zoom() && !nodes() && before==duel_live_bytes(0));
    puts("5 walk maps, 81920 colour checks, 65536 signed pairs, blocked and open paths");
}
