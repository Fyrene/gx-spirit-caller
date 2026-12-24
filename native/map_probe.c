#include "map_host.h"
MapScene data_ov011_021d4000;
volatile u32 host_scroll[2];
SystemWork host_system;
extern int puts(const char *);
#define CHECK(test) do { if (!(test)) return __LINE__; } while (0)
extern int read_west(void *, unsigned);
_Alignas(4) static u8 west[32056];
static u16 entries[32*32];
static u8 tiles[128];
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
    CHECK(read_west(west, sizeof west));
    map->hitMapEntrySize = west[540+10];
    map->hitMap = west + 540 + 28;
    map->hitMapTiles = map->hitMap + 8192;
    CHECK(Ov011_GetHitMapColour(80,318) == 6);
    map->view = VIEW_ISLAND;
    map->hitMap = (u8 *)entries;
    map->hitMapTiles = tiles;
    entries[32+1] = 1;
    tiles[32+4] = 0xa3;
    CHECK(Ov011_GetHitMapColour(9,9) == 10);
    Ov011_CentreOnTarget();
    CHECK(host_scroll[0] == (222u << 16) && host_scroll[1] == (64u << 16));
    map->goalStep = 2;
    CHECK(Ov011_GetGoalStep() == 2);
    map->viewTimer = 11;
    Ov011_LeaveArea();
    CHECK(map->busy && !map->viewTimer && map->step == STEP_LEAVE_AREA);
    puts("ov011 shared MapWork: scroll, hit map, goal, leave OK");
    return 0;
}
