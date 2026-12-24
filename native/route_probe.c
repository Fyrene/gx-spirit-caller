#include "map_host.h"
HostPeople host_people;
extern int open_people(CellAnimation **);
extern int check_people(unsigned);
MapPoint island_points[AREAS];
AreaRoutes island_routes;
MapPoint *route_sections[6];
extern int read_routes(void *, void *, void *);
extern unsigned live_hits(void);
extern int printf(const char *, ...);
#define REQUIRE(x) do { if (!(x)) return __LINE__; } while (0)
int route_probe(void) {
    MapWork *map=&gOv011_Map;
    MapPoint sections[6][6];
    static MapPoint padded[6][7];
    _Static_assert(sizeof(MapPoint)==4 && sizeof(AreaRoutes)==125, "EUR route ABI");
    REQUIRE(read_routes(island_points,&island_routes,sections));
    /* Ov011_FindPathToArea reads x before testing point >= 0 on a reverse
     * leg. Keep the look-behind inside the allocation, including leg 0. */
    for (int i=0;i<6;i++) {
        route_sections[i]=padded[i]+1;
        for (int j=0;j<6;j++) route_sections[i][j]=sections[i][j];
    }
    for (int i=0;i<PEOPLE;i++) {
        Ov011_SetPersonPosition(i, FX(i), FX(i+1));
        Ov011_SetPersonIcon(i, i+7, i+12);
        MapPerson *p=&gOv011_People.people[i];
        REQUIRE(p->x==FX(i) && p->y==FX(i+1));
        REQUIRE(p->iconTiles==(unsigned)i+7 && p->iconPalette==(unsigned)i+12);
    }
    Ov011_ClearPeople();
    REQUIRE(open_people(map->personSprites));
    unsigned ticks=0;
    int exact=0;
    for (int from=1;from<=AREAS;from++) for (int to=1;to<=AREAS;to++) {
        if (from==to) continue;
        map->playerArea=from;
        map->area=to;
        map->view=VIEW_ISLAND;
        Ov011_PlacePlayer();
        Ov011_FindPathToArea(to);
        REQUIRE(map->hasPath && map->path && live_hits()==2);
        Vec3 first,last;
        Ov000_GetPathPoint(&first,map->path,0);
        Ov000_GetPathPoint(&last,map->path,PATH_END);
        REQUIRE(first.x==map->playerX && first.y==map->playerY);
        REQUIRE(last.x==FX(island_points[to-1].x) && last.y==FX(island_points[to-1].y));
        int length=Ov000_GetPathLength(map->path,0,PATH_END,128);
        if (length==map->pathLength) exact++;
        REQUIRE(from>to || length==map->pathLength);
        REQUIRE(length>=map->pathLength-1 && length<=map->pathLength+1);
        Ov011_StartWalking();
        REQUIRE(map->playerArea==to && !Ov011_HasArrived());
        unsigned frames=0;
        while (!Ov011_HasArrived()) {
            int t=map->pathTime;
            Ov011_MovePlayer();
            REQUIRE(++frames<=512 && map->pathTime>t && map->pathTime<=PATH_END);
            REQUIRE(map->playerX==gOv011_People.people[0].x);
            REQUIRE(map->playerY==gOv011_People.people[0].y);
            REQUIRE(check_people(++ticks));
        }
        REQUIRE(map->playerX==last.x && map->playerY==last.y);
        Ov011_EndWalking();
        Ov011_ClearPath();
        REQUIRE(Ov011_HasArrived() && Ov011_IsNotWalking());
        Ov000_FreePath(map->path);
        map->path=0;
        REQUIRE(!live_hits());
    }
    printf("walking and shared animation: %u frames\n",ticks);
    printf("island routes: 20 endpoints, %d/20 lengths match EUR table\n",exact);
    return 0;
}
