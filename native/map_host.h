#ifndef MAP_HOST_H
#define MAP_HOST_H
#ifdef ISLAND_RUNTIME
#define data_ov011_021d4000 host_scene11
#endif
#include "game/ov011_core.h"
/* Both DS labels refer to one object, even when the host adds padding. */
#define gOv011_Map (data_ov011_021d4000.work)
#define gOv011_Allocator (gOv011_Map.allocator)
#undef ISLAND_HIT_MAP_PATH
#define ISLAND_HIT_MAP_PATH gOv011_HitMapPaths[0]
extern volatile u32 host_scroll[2];
extern SystemWork host_system;
#undef SYSTEM_WORK
#define SYSTEM_WORK() (&host_system)
#undef REG_BG0OFS
#undef REG_BG1OFS
#define REG_BG0OFS host_scroll[0]
#define REG_BG1OFS host_scroll[1]
/* The two symbols need not be adjacent in the host executable. */
#undef AREA_WIDTH
#undef AREA_HEIGHT
#define AREA_WIDTH(i) ((i) ? gOv011_AreaHeights.areas[(i)-1][0] : gOv011_AreaWidths.width)
#define AREA_HEIGHT(i) ((i) ? gOv011_AreaHeights.areas[(i)-1][1] : gOv011_AreaHeights.height)
extern MapPoint island_points[AREAS];
extern AreaRoutes island_routes;
extern MapPoint *route_sections[6];
#define gOv011_IslandPositions island_points
#define gOv011_AreaRoutes island_routes
#define gOv011_RouteSections route_sections
#undef FX
#define FX(n) ((int)((unsigned)(n)*4096u))
/* The DS member symbols are addresses inside one People object. Use
 * full-size word arrays for the indexed accesses, including nonzero slots. */
typedef union {
    People state;
    int words[sizeof(People)/sizeof(int)];
    u32 unsigned_words[sizeof(People)/sizeof(u32)];
} HostPeople;
extern HostPeople host_people;
#define gOv011_People (host_people.state)
#define gOv011_PeopleY (host_people.words+__builtin_offsetof(MapPerson,y)/4)
#define gOv011_PeopleIconTiles (host_people.unsigned_words+__builtin_offsetof(MapPerson,iconTiles)/4)
#define gOv011_PeopleIconPalettes (host_people.unsigned_words+__builtin_offsetof(MapPerson,iconPalette)/4)
#endif
