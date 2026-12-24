#include "map_host.h"
WalkGrid gOv011_WalkGrid;
WalkMapPaths gOv011_WalkMapPaths;
extern char *walk_path(unsigned);
extern unsigned hit_hash(int);
extern int read_areas(void *);
extern int printf(const char *,...);
extern void Ov011_InitGrid(WalkGrid *,u32,u32);
extern WalkGrid *Ov011_DestructGrid(WalkGrid *);
extern int create_finder(MapWork *,Allocator *);
extern int release_finder(RouteFinder *);
extern unsigned live_hits(void);
extern int puts(const char *);
#define GRID_CHECK(x) do { if (!(x)) {puts(#x); return __LINE__;} } while (0)
int grid_probe(void) {
    MapWork *m=&data_ov011_021d4000.work;
    m->allocator.heap=13;
    GRID_CHECK(create_finder(m,&m->allocator));
    RouteFinder *f=m->pathFinder;
    GRID_CHECK(f && m->allocator.functions==m && f->bucketCount==ROUTE_BUCKETS);
    WalkGrid *grid=&gOv011_WalkGrid;
    Ov011_InitGrid(grid,5,5);
    Ov011_SetWalkGridColours(1);
    grid->tiles[0].colour=grid->tiles[18].colour=1;
    m->view=VIEW_AREA;
    m->playerX=m->playerY=FX(8);
    int target[]={FX(56),FX(56)};
    Ov011_FindPathToPoint(target);
    GRID_CHECK(!m->hasPath && !m->path && !f->isFound && !m->walking);
    GRID_CHECK(m->playerX==FX(8) && m->playerY==FX(8));
    grid->tiles[6].colour=grid->tiles[12].colour=1;
    Ov011_FindPathToPoint(target);
    GRID_CHECK(m->hasPath && m->path && f->isFound && f->search.routeLength==4);
    Ov011_StartWalking();
    unsigned frames=0;
    while (!Ov011_HasArrived()) {
        Ov011_MovePlayer();
        GRID_CHECK(++frames<=128);
    }
    GRID_CHECK(frames && m->playerX==target[0] && m->playerY==target[1]);
    Ov011_EndWalking();
    Ov011_ClearPath();
    Ov000_FreePath(m->path);
    m->path=0;
    MapArea areas[AREAS];
    _Static_assert(sizeof(areas)==570,"EUR map table");
    GRID_CHECK(read_areas(areas));
    for (int i=1;i<=AREAS;i++) {
        gOv011_WalkMapPaths.walkMaps[i]=walk_path(i);
        m->area=m->playerArea=i;
        Ov011_PlacePlayer();
        Ov011_PrepareWalkGrid();
        GRID_CHECK(grid->count==1024 && grid->width==32 && grid->height==32);
        GRID_CHECK(grid->blocked==(i==AREA_SOUTH?9:13));
        unsigned digest=2166136261;
        for (int j=0;j<1024;j++) digest=(digest^grid->tiles[j].colour)*16777619u;
        GRID_CHECK(digest==hit_hash(i+5));
        int goal[]={FX(areas[i-1].entrances[0].x),FX(areas[i-1].entrances[0].y)};
        Ov011_FindPathToPoint(goal);
        GRID_CHECK(f->isFound && m->path && m->hasPath);
        Ov011_StartWalking();
        unsigned n=0;
        while (!Ov011_HasArrived()) {
            Ov011_MovePlayer();
            GRID_CHECK(++n<1024);
        }
        GRID_CHECK(m->playerX==goal[0] && m->playerY==goal[1]);
        printf("EUR walk area %d: %d tiles, %u frames\n",i,f->search.routeLength,n);
        Ov011_EndWalking();
        Ov011_ClearPath();
        Ov000_FreePath(m->path);
        m->path=0;
    }
    Ov011_DestructGrid(grid);
    m->allocator.functions=f;
    GRID_CHECK(release_finder(f));
    GRID_CHECK(!m->pathFinder && !m->allocator.functions && !live_hits());
    puts("cross-unit map, allocator, blocked route, four-tile walk OK");
    return 0;
}
