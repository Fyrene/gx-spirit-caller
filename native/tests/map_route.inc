#include "game/ov011_core.h"
extern int pc_create_map_finder(MapWork *);
extern void Ov011_InitGrid(WalkGrid *, u32, u32);

static int check_grid(void) {
    int live = duel_live_bytes(0);
    MapWork *map = &data_ov011_021d4000.work;
    REQUIRE(pc_create_map_finder(map) && !pc_create_map_finder(map));
    RouteFinder *f = map->pathFinder;
    REQUIRE(f && f->bucketCount == 512);
    WalkGrid *grid = &gOv011_WalkGrid;
    Ov011_InitGrid(grid, 5, 5);
    Ov011_SetWalkGridColours(1);
    grid->tiles[0].colour = grid->tiles[18].colour = 1;
    Ov011_SetPathStart(f, FX(8), FX(8));
    Ov011_SetPathGoal(f, FX(56), FX(56));
    Ov011_FindPath(f);
    REQUIRE(!Ov011_IsPathFound(f) && !f->search.route);
    grid->tiles[6].colour = grid->tiles[12].colour = 1;
    Ov011_SetPathGoal(f, FX(56), FX(56));
    Ov011_FindPath(f);
    REQUIRE(Ov011_IsPathFound(f) && Ov011_GetPathTileCount(f) == 4);
    for (int i = 0; i < 4; ++i) {
        int x, y;
        Ov011_GetPathTile(f, i, &x, &y);
        REQUIRE(x == i && y == i);
    }
    char *paths[] = {"/Map/Tyuou_ArukiAtari.LZ5bg", "/Map/Nisi_ArukiAtari_2.LZ5bg",
                     "/Map/Minami_ArukiAtari.LZ5bg", "/Map/Higasi_ArukiAtari.LZ5bg",
                     "/Map/Kita_ArukiAtari.LZ5bg"};
    for (int i = 0; i < 5; i++) {
        Ov011_LoadWalkGrid(32, 32, paths[i]);
        Ov011_SetWalkGridColours(i + 1 == AREA_SOUTH ? 9 : 13);
        REQUIRE(grid->count == 1024 && grid->tiles);
        int src = -1, dst = -1;
        unsigned hash = 2166136261u;
        for (int j = 0; j < 1024; ++j) {
            hash = (hash ^ grid->tiles[j].colour) * 16777619u;
            if (Ov011_IsTileBlocked(grid, j % 32, j / 32))
                continue;
            if (src < 0)
                src = j;
            dst = j;
        }
        REQUIRE(src >= 0 && dst > src);
        Ov011_SetPathStart(f, FX(8 + (src % 32) * 16), FX(8 + (src / 32) * 16));
        Ov011_SetPathGoal(f, FX(8 + (dst % 32) * 16), FX(8 + (dst / 32) * 16));
        Ov011_FindPath(f);
        printf("grid %d %08x %d %d %u %d\n", i, hash, src, dst, Ov011_IsPathFound(f),
               Ov011_IsPathFound(f) ? Ov011_GetPathTileCount(f) : 0);
        if (Ov011_IsPathFound(f)) {
            int prev = src;
            for (int k = 0; k < Ov011_GetPathTileCount(f); ++k) {
                int x, y;
                Ov011_GetPathTile(f, k, &x, &y);
                REQUIRE((unsigned)x < 32 && (unsigned)y < 32 && !Ov011_IsTileBlocked(grid, x, y));
                REQUIRE(abs(x - prev % 32) <= 1 && abs(y - prev / 32) <= 1);
                prev = x + y * 32;
            }
            REQUIRE(prev == dst);
        }
    }
    Ov011_FreeWalkGrid();
    REQUIRE(!grid->tiles);
    Ov000_FreeSearch(&f->search);
    if (f->search.route)
        Task_InvokeLocked(f->search.route);
    for (unsigned i = 0; i < f->bucketCount; ++i)
        Task_InvokeLocked(f->buckets[i].nodes);
    Task_InvokeLocked(f->buckets);
    Task_InvokeLocked(f);
    map->pathFinder = NULL;
    REQUIRE(live == duel_live_bytes(0));
    return 0;
}
