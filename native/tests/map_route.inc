#include "game/ov011_core.h"
#include "scene_allocator.h"
#include "story_window.inc"
extern int pc_create_map_finder(MapWork *);
extern void Ov011_InitGrid(WalkGrid *, u32, u32);

static int follow_map_path(MapWork *map, Vec3 end) {
    int time = Ov011_GetPathTime();
    REQUIRE(time > 0);
    int previous = SysWork_GetTime();
    Ov011_StartWalking();
    Ov011_ScrollToPlayer();
    int frames = 0;
    while (!Ov011_HasArrived()) {
        int before = map->pathTime;
        Ov011_MovePlayer();
        Ov011_UpdateScroll();
        REQUIRE(map->pathTime > before && ++frames <= 512);
        REQUIRE(map->playerX == gOv011_People.people[0].x && map->playerY == gOv011_People.people[0].y);
    }
    REQUIRE(map->pathTime == PATH_END && map->playerX == end.x && map->playerY == end.y);
    Ov011_EndWalking();
    Ov011_SpendPathTime();
    REQUIRE((int)SysWork_GetTime() == (previous + time > 255 ? 255 : previous + time));
    printf("walk %d %d %d %d\n", map->view, map->area, frames, time);
    return 0;
}

static int check_grid(void) {
    int live = duel_live_bytes(0);
    MapWork *map = &data_ov011_021d4000.work;
    REQUIRE(Ov011_InitMap() == 1);
    REQUIRE(gOv000_Fade.step == 255 && Ov000_IsFadeOver() && !gOv000_Fade.out);
    Ov000_FadeOut(0, 0);
    REQUIRE(gOv000_Fade.step == 255 && Ov000_IsFadeOver() && gOv000_Fade.out);
    Ov000_FadeIn(0, 0);
    REQUIRE(gOv000_Screens.states[0].brightness == -16);
    REQUIRE(map->highlight == 255 && map->playerArea == AREA_CENTRE && !map->path);
    REQUIRE(map->playerX == FX(gOv011_IslandPositions[0].x) && map->playerY == FX(gOv011_IslandPositions[0].y));
    REQUIRE(map->scroll.y == FX(25) && REG_VIEWPORT == 0xbfff0000u && !(REG_POWCNT1 & LCD_SWAP));
    REQUIRE((REG_DISPCNT & SPRITE_MAPPING_MASK) == SPRITE_MAPPING_1D_128K);
    REQUIRE((REG_DB_DISPCNT & SPRITE_MAPPING_MASK) == SPRITE_MAPPING_1D_128K);
    REQUIRE(!check_story_window());
    void *allocation = scene_allocate(&gOv011_Allocator, 32);
    REQUIRE(allocation && map->allocator.alignment == 4);
    scene_release(&map->allocator, allocation);
    SpriteList_Free(ENGINE_MAIN);
    SpriteList_Free(ENGINE_SUB);
    REQUIRE(!card_overlay_data(11, 0xa29f, map, 2));
    REQUIRE(!card_overlay_data(24, 0, map, 1));
    Ov011_ClearPeople();
    for (int i = 0; i < PEOPLE; ++i) {
        REQUIRE(Ov011_AddPerson() == i);
        Ov011_SetPersonIcon(i, 64 * i, 32 * i);
        Ov011_SetPersonPosition(i, FX(20 + i), FX(80 - i));
        MapPerson *person = &gOv011_People.people[i];
        REQUIRE(person->x == FX(20 + i) && person->y == FX(80 - i));
        REQUIRE(person->iconTiles == (u32)i * 64 && person->iconPalette == (u32)i * 32);
        REQUIRE(person->addFigure == Ov011_AddPersonSprites && person->addEvent == Ov011_AddEventSprites);
    }
    REQUIRE(Ov011_AddPerson() == -1);
    Ov011_SortPeople();
    for (int i = 0; i < PEOPLE; ++i)
        REQUIRE(gOv011_People.people[i].order == (u32)i + 18);
    SpriteList_Create(ENGINE_MAIN);
    pc_load_cell_set(&gOv011_PersonAnimations, &gOv011_PersonCells, gOv011_PersonSprites,
        4, 0, 0, ENGINE_MAIN, &gOv011_MapFiles.files[FILES_PERSON], 0, 64, gOv011_PersonLoaded);
    pc_load_cell_set(&gOv011_EventAnimations, &gOv011_EventCells, gOv011_EventSprites,
        1, 0xdd80, 0x160, ENGINE_MAIN, &gOv011_MapFiles.files[FILES_EVENT], 0, 64, gOv011_EventLoaded);
    Ov011_SetPersonKind(1, SLOT_EVENT);
    for (int i = 2; i < PEOPLE; ++i)
        Ov011_SetPersonAnimation(i, FIGURE_DUELIST);
    CellAnimation *appear = gOv011_PersonSprites[FIGURE_APPEARS];
    REQUIRE(CellAnimation_GetFrameCount(appear) > 1);
    CellAnimation_SetFrame(appear, CellAnimation_GetFrameCount(appear) - 1);
    REQUIRE(Ov011_IsPersonAnimationOver(FIGURE_APPEARS));
    Ov011_RestartPersonAnimation(FIGURE_APPEARS);
    REQUIRE(!Ov011_IsPersonAnimationOver(FIGURE_APPEARS) && !CellAnimation_GetFrame(appear));
    for (int frame = 0; frame < 2; ++frame) {
        SpriteList_Clear(ENGINE_MAIN);
        Ov011_DrawPeople();
        SpriteList_Send(ENGINE_MAIN);
        REQUIRE((host_oam[1] & 2) == 0 && gOv011_People.people[2].blink == (unsigned)(1 - frame));
    }
    const void *sounds = func_02006c0c("sound/ds_data_hed.sdat", 4, 0);
    REQUIRE(sounds && pc_sound_open(sounds, card_length(sounds), observer()));
    pc_load_cell_set(&gOv011_RadarAnimations, &gOv011_RadarCells, gOv011_RadarSprites,
        5, 0x4000, 0x60, ENGINE_MAIN, &gOv011_MapFiles.files[FILES_RADAR], 0, 96, gOv011_RadarLoaded);
    map->area = AREA_CENTRE;
    map->view = VIEW_AREA;
    for (int i = 1; i < PEOPLE; ++i)
        Ov011_SetPersonPresent(i, i == 2);
    Ov011_SetPersonFound(2, 0);
    Ov011_SetPersonPosition(2, FX(120), FX(80));
    Ov011_SetTarget(FX(45), FX(80));
    Ov011_UpdateRadar();
    REQUIRE(map->signal == SIGNAL_WEAK && map->targetSlot == 2 && map->targetDistance == 75);
    REQUIRE(Sound_GetStatus(SOUND_SEARCH) && observed_pitch == 256 && pitch_frames == 1);
    SpriteList_Clear(ENGINE_MAIN);
    Ov011_DrawRadar();
    SpriteList_Send(ENGINE_MAIN);
    int16_t matrix[4];
    for (int i = 0; i < 4; ++i)
        memcpy(matrix + i, host_oam + 6 + 8 * i, 2);
    REQUIRE(matrix[0] == (COSINE((u16)(map->arrowAngle + 0x4000)) >> 4));
    REQUIRE(matrix[1] == (SINE((u16)(map->arrowAngle + 0x4000)) >> 4));
    REQUIRE(matrix[2] == (-SINE((u16)(map->arrowAngle + 0x4000)) >> 4) && matrix[3] == matrix[0]);
    Ov011_SetTarget(FX(85), FX(80));
    Ov011_UpdateRadar();
    REQUIRE(map->signal == SIGNAL_STRONG && !map->searchTimer);
    Ov011_SetTarget(FX(119), FX(80));
    for (int i = 1; i < SEARCH_FRAMES; ++i) {
        Ov011_UpdateRadar();
        REQUIRE(!Ov011_IsPersonFound(2) && map->searchTimer == (unsigned)i);
    }
    Ov011_UpdateRadar();
    REQUIRE(Ov011_IsPersonFound(2) && !map->searchTimer && !Sound_GetStatus(SOUND_SEARCH));
    SpriteSet_Free(gOv011_RadarAnimations, gOv011_RadarSprites, gOv011_RadarLoaded);
    pc_sound_close();
    SpriteSet_Free(gOv011_PersonAnimations, gOv011_PersonSprites, gOv011_PersonLoaded);
    SpriteSet_Free(gOv011_EventAnimations, gOv011_EventSprites, gOv011_EventLoaded);
    SpriteList_Free(ENGINE_MAIN);
    Ov011_ClearPeople();
    REQUIRE(Duelist_GetState(0x49) == Duelist_GetState(0x2d));
    SystemWork saved = *SYSTEM_WORK();
    SystemWork *sys = SYSTEM_WORK();
    sys->day = 12;
    sys->mapMarks = 0x24;
    REQUIRE(SysWork_GetWeekday() == 5);
    REQUIRE(SysWork_GetNextMapMark(1) == 3 && SysWork_GetNextMapMark(4) == 6);
    REQUIRE(SysWork_GetNextMapMark(7) == 0);
    StoryEvent_SetTrigger(6);
    REQUIRE(SCRIPT_WORK()->trigger == 6);
    Duelist_SetPosition(0, 32, 80);
    REQUIRE(sys->playerX == 32 && sys->playerY == 80);
    Duelist_SetPosition(0x49, 42, 90);
    REQUIRE(Duelist_GetState(0x2d)->x == 42 && Duelist_GetState(0x2d)->y == 90);
    {
        int x, y;
        Duelist_GetPosition(0, &x, &y);
        REQUIRE(x == 32 && y == 80);
        Duelist_GetPosition(0x2d, &x, &y);
        REQUIRE(x == 42 && y == 90);
        DuelistRecord *alias = Duelist_GetState(0x49);
        unsigned saved = alias->location;
        alias->location = 0x81;
        REQUIRE(Duelist_GetArea(0x2d) == 0x81);
        alias->location = saved;
    }
    sys->openPlaces = 0x7fff;
    for (int time = 0; time <= 255; ++time) {
        sys->time = time;
        REQUIRE(SysWork_GetTimeSlot() == time / 16);
        REQUIRE(SysWork_GetPartOfDay() == (time < 144 ? DAY : time < 192 ? EVENING : NIGHT));
        REQUIRE(MapPlace_GetOpenNow() == (time < 192 ? 0x777f : 0x7fff));
    }
    REQUIRE(MapPlace_IsOpen(NUMBER_SHIP_1) && MapPlace_IsOpen(NUMBER_SHIP_2));
    for (int area = 1; area <= AREAS; ++area) {
        map->area = area;
        MapArea *record = &gOv011_Areas[area - 1];
        SysWork_SetArea(area);
        REQUIRE(Duelist_GetArea(0) == (u32)area);
        REQUIRE(sys->area == (u32)area && sys->time == 255);
        Ov011_FindOpenPlaces(area);
        REQUIRE(map->openPlaces == (1u << record->count) - 1);
        for (int i = 0; i < record->count; ++i) {
            int x, y, ex, ey;
            Ov011_GetSlotPosition(PLACE_SLOT + i, &x, &y);
            Ov011_GetSlotEntrance(PLACE_SLOT + i, &ex, &ey);
            int tx, ty, number = PLACE_NUMBER + record->places[i];
            REQUIRE(Ov011_FindPlaceByNumber(number) == i);
            REQUIRE(Ov011_FindPlaceByColour(record->colours[i]) == i);
            REQUIRE(Ov011_GetPlaceTarget(number, &tx, &ty) == record->colours[i]);
            REQUIRE(x == tx && y == ty);
            printf("place %d %d %d %d %d %d %d\n", area, i, Ov011_GetSlotPlace(PLACE_SLOT + i),
                   x >> 12, y >> 12, ex >> 12, ey >> 12);
        }
    }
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
    SpriteList_Create(ENGINE_MAIN);
    map->view = VIEW_AREA;
    for (int area = 1; area <= AREAS; ++area) {
        map->area = area;
        Ov011_FindOpenPlaces(area);
        Ov011_LoadPlaceSprites(area);
        REQUIRE(map->placeLoaded[0] && map->placeLoaded[1] && gOv011_PlaceSprites[0]);
        REQUIRE(map->placeCells && map->placeAnimations);
        SpriteList_Clear(ENGINE_MAIN);
        map->step = STEP_READY;
        map->touchedPlace = gOv011_Areas[area - 1].colours[0];
        Ov011_UpdatePlaces();
        REQUIRE(map->touchedPlace == gOv011_Areas[area - 1].colours[0]);
        SpriteList_Send(ENGINE_MAIN);
    }
    SpriteList_Free(ENGINE_MAIN);
    *sys = saved;
    map->touchedPlace = 0;
    SpriteSet_Free(map->placeAnimations, map->placeSprites, map->placeLoaded);
    REQUIRE(!map->placeLoaded[0] && !map->placeLoaded[1] && !map->placeSprites[0]);
    map->placeAnimations = NULL;
    map->placeCells = NULL;
    for (int area = 0; area <= AREAS; ++area) {
        map->view = area ? VIEW_AREA : VIEW_ISLAND;
        map->area = area;
        Ov011_LoadHitMap();
        REQUIRE(map->hitMapFile && map->hitMap && map->hitMapTiles);
        unsigned hash = 2166136261u;
        for (int y = 0; y < 8 * AREA_HEIGHT(area); ++y)
            for (int x = 0; x < 8 * AREA_WIDTH(area); ++x)
                hash = (hash ^ Ov011_GetHitMapColour(x, y)) * 16777619u;
        printf("hit %d %08x\n", area, hash);
        if (area) {
            int out_area, out_spot;
            static const int counts[] = {0, 4, 7, 10, 4, 3};
            int seen = 0;
            for (int y = 0; y < 8 * AREA_HEIGHT(area); ++y) {
                for (int x = 0; x < 8 * AREA_WIDTH(area); ++x) {
                    int spot = Ov011_GetHitMapColour(x, y) & 15;
                    if (!spot || (seen & (1 << spot)))
                        continue;
                    seen |= 1 << spot;
                    map->playerX = FX(x);
                    map->playerY = FX(y);
                    int picture = Ov011_GetPlayerPicture(&out_area, &out_spot);
                    REQUIRE(out_area == area && out_spot == spot);
                    printf("picture %d %d %d\n", area, spot, picture);
                }
            }
            REQUIRE(seen == (2 << counts[area]) - 2);
            static const int colours[][4] = {{0}, {17,18}, {17,18,22}, {17,18,19}, {17,18,34}, {17,33}};
            for (int i = 0; colours[area][i]; ++i) {
                map->touchedPlace = colours[area][i];
                int pic = Ov011_GetPlayerPicture(&out_area, &out_spot);
                REQUIRE(out_area == area && out_spot == colours[area][i]);
                printf("building %d %d %d\n", area, out_spot, pic);
            }
            map->touchedPlace = 0;
        }
        if (area)
            for (int spot = 1; spot <= 10; ++spot)
                if (SPOT_PATH(area, spot))
                    REQUIRE(File_Exists(SPOT_PATH(area, spot)));
    }
    Ov011_FreeHitMap();
    REQUIRE(!map->hitMapFile && !map->hitMap && !map->hitMapTiles);
    Ov011_FreeHitMap();
    map->view = VIEW_ISLAND;
    pc_load_cell_set(&gOv011_PersonAnimations, &gOv011_PersonCells, gOv011_PersonSprites,
        4, 0, 0, ENGINE_MAIN, &gOv011_MapFiles.files[FILES_PERSON], 0, 64, gOv011_PersonLoaded);
    for (int from = 1; from <= AREAS; ++from) {
        map->playerArea = from;
        for (int to = 1; to <= AREAS; ++to) {
            map->area = to;
            map->playerArea = from;
            sys->time = 0;
            Ov011_PlacePlayer();
            Ov011_ClearPath();
            Ov011_FindPathToArea(to);
            REQUIRE(Ov011_HasPath() == (from != to));
            if (from == to)
                continue;
            Vec3 start, end;
            REQUIRE(map->path && map->path->count >= 2 && map->path->count <= 32);
            Ov000_GetPathPoint(&start, map->path, 0);
            Ov000_GetPathPoint(&end, map->path, PATH_END);
            REQUIRE(start.x == FX(gOv011_IslandPositions[from - 1].x));
            REQUIRE(start.y == FX(gOv011_IslandPositions[from - 1].y));
            REQUIRE(end.x == FX(gOv011_IslandPositions[to - 1].x));
            REQUIRE(end.y == FX(gOv011_IslandPositions[to - 1].y));
            printf("island %d %d %d", from, to, Ov011_GetPathLength());
            for (int j = 0; j < map->path->count; ++j) {
                const Vec3 *v = &map->path->points[j].position;
                printf(" %d %d", v->x >> 12, v->y >> 12);
            }
            puts("");
            REQUIRE(!follow_map_path(map, end));
        }
    }
    map->view = VIEW_AREA;
    for (int i = 0; i < 5; i++) {
        map->area = i + 1;
        Ov011_PrepareWalkGrid();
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
            map->playerX = FX(8 + (src % 32) * 16);
            map->playerY = FX(8 + (src / 32) * 16);
            int goal[] = {FX(8 + (dst % 32) * 16), FX(8 + (dst / 32) * 16)};
            Ov011_FindPathToPoint(goal);
            REQUIRE(Ov011_HasPath() && Ov011_GetPathLength() > 0);
            Vec3 end;
            Ov000_GetPathPoint(&end, map->path, PATH_END);
            REQUIRE(end.x == goal[0] && end.y == goal[1]);
            sys->time = 0;
            REQUIRE(!follow_map_path(map, end));
        }
    }
    Ov011_FreeWalkGrid();
    SpriteSet_Free(gOv011_PersonAnimations, gOv011_PersonSprites, gOv011_PersonLoaded);
    *sys = saved;
    Ov000_FreePath(map->path);
    map->path = NULL;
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
