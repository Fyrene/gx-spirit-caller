#include "map_host.h"
MapScene data_ov011_021d4000;
volatile u32 host_scroll[2];
SystemWork host_system;
extern int puts(const char *);
#define CHECK(test) do { if (!(test)) return __LINE__; } while (0)
extern int open_hits(void);
extern unsigned live_hits(void);
extern unsigned hit_hash(int);
extern int route_probe(void);
extern int grid_probe(void);
int main(void) {
    MapWork *map = &data_ov011_021d4000.work;
    map->view = VIEW_AREA;
    map->area = AREA_WEST;
    map->targetX = 80 << 12;
    map->targetY = 318 << 12;
    Ov011_CentreOnTarget();
    CHECK(host_scroll[0] == (222u << 16) && host_scroll[1] == host_scroll[0]);
    Ov011_KeepIslandScroll();
    CHECK(map->islandScroll.y == 222 << 12);
    CHECK(open_hits());
    const int sizes[] = {2,4,2,4,2,2};
    const int origin[] = {0,0,0,0,0,3};
    for (int i=5;i>=0;i--) {
        map->view = i ? VIEW_AREA : VIEW_ISLAND;
        map->area = i;
        Ov011_LoadHitMap();
        CHECK(live_hits() == 1 && map->hitMapEntrySize == sizes[i]);
        CHECK(Ov011_GetHitMapColour(0,0) == origin[i]);
        if (i==AREA_WEST) CHECK(Ov011_GetHitMapColour(80,318)==6);
        unsigned hash=2166136261u;
        int width=i ? 512 : 256;
        for (int y=0;y<width;y++) for (int x=0;x<width;x++) {
            unsigned colour=Ov011_GetHitMapColour(x,y);
            hash=(hash ^ (colour & (i ? 255u : 15u)))*16777619u;
        }
        CHECK(hash==hit_hash(i));
    }
    Ov011_FreeHitMap();
    CHECK(live_hits()==0);
    Ov011_CentreOnTarget();
    CHECK(host_scroll[0] == (222u << 16) && host_scroll[1] == (64u << 16));
    map->goalStep = 2;
    CHECK(Ov011_GetGoalStep() == 2);
    map->viewTimer = 11;
    Ov011_LeaveArea();
    CHECK(map->busy && !map->viewTimer && map->step == STEP_LEAVE_AREA);
    int failure=route_probe();
    if (failure) return failure;
    if ((failure=grid_probe())) return failure;
    puts("ov011 shared MapWork: scroll, 1376256 hit pixels, goal, leave OK");
    return 0;
}
