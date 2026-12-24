#ifndef MAP_HOST_H
#define MAP_HOST_H
#include "game/ov011_core.h"
/* Both DS labels refer to one object, even when the host adds padding. */
#define gOv011_Map (data_ov011_021d4000.work)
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
#endif
