#include "chapter_state.h"
#include "game/ov011_core.h"
#include "card.h"
#include <stdlib.h>
#include <stddef.h>
#include <string.h>
#include "map_schedule.h"

_Static_assert(offsetof(SystemWork, day) == 0x8d4 && offsetof(SystemWork, openPlaces) == 0x8f4 &&
               offsetof(SystemWork, mapMarks) == 0x8fc && offsetof(SystemWork, playerX) == 0x908,
               "SystemWork save layout");
_Static_assert(offsetof(SystemWork, chapter) + 12 == offsetof(Save, system.chapter) &&
               offsetof(SystemWork, spiritDuel) + 12 == 0x938, "EUR story continuation");
People gOv011_People;
MapArea gOv011_Areas[AREAS];
u8 pc_map_zero_picture[AREAS];
MapPoint gOv011_IslandPositions[AREAS], gOv011_RouteSections[6][6];
AreaRoutes gOv011_AreaRoutes;
u8 gOv011_SpotTexts[1 + AREAS], gOv011_PlaceTexts[1 + AREAS];

_Static_assert(sizeof(MapArea) == 114 && offsetof(MapArea, centres) == 42 &&
               offsetof(MapArea, entrances) == 82, "EUR area record");
_Static_assert(sizeof(MapPoint) == 4 && sizeof(AreaRoutes) == 125, "EUR routes");
_Static_assert(sizeof(DuelistRecord) == 24, "EUR duelist record");

/* Little-endian EUR overlay 11. The interval has no host pointers.
 * The relative offsets are local to this reader. */
int pc_map_tables_load(void) {
    enum { begin = 0x3034, end = 0x3591 };
    unsigned char data[end - begin];
    if (!pc_load_schedule() || !card_overlay_data(11, 0x92d4, data, sizeof data))
        return 0;
    MapArea areas[AREAS];
    memcpy(areas, data + (0x334a - begin), sizeof areas);
    for (int i = 0; i < AREAS; ++i)
        if (areas[i].count > AREA_PLACES)
            return 0;
    AreaRoutes routes;
    memcpy(&routes, data + (0x323c - begin), sizeof routes);
    for (int i = 0; i < AREAS; ++i)
        for (int j = 0; j < AREAS; ++j) {
            const signed char *s = routes.sections[i][j];
            if (s[ROUTE_SECTIONS - 1])
                return 0;
            for (int k = 0; k < ROUTE_SECTIONS && s[k]; ++k)
                if (s[k] < -6 || s[k] > 6)
                    return 0;
        }
    MapPoint sections[6][6];
    memcpy(sections, data + (0x32ba - begin), sizeof sections);
    for (int i = 0; i < 6; ++i) {
        int n = 0;
        while (n < 6 && sections[i][n].x != -1)
            ++n;
        if (n < 2 || n == 6)
            return 0;
    }
    /* Spot zero reads the byte immediately before each EUR picture row.
     * For the first row that is the high byte of the final NorthFiles
     * pointer (021d3184 -> 021d3a80), never a byte of a host pointer. */
    for (int i = 0; i < AREAS; ++i)
        pc_map_zero_picture[i] = data[0x3187 - begin + i * AREA_SPOTS];
    gOv011_AreaRoutes = routes;
    memcpy(gOv011_Areas, areas, sizeof areas);
    memcpy(gOv011_RouteSections, sections, sizeof sections);
    memcpy(gOv011_IslandPositions, data, sizeof gOv011_IslandPositions);
    memcpy(gOv011_SpotTexts, data + (0x3583 - begin), sizeof gOv011_SpotTexts);
    memcpy(gOv011_PlaceTexts, data + (0x358b - begin), sizeof gOv011_PlaceTexts);
    return 1;
}

extern int Duelist_GetPerson(int);
DuelistRecord *Duelist_GetState(int id) {
    int person = Duelist_GetPerson(id);
    if (person < 1 || person > 86)
        abort();
    return (DuelistRecord *)((char *)GetSystemWork() + (person - 1) * sizeof(DuelistRecord));
}

/* One shared record for scene coordinates, clock, marks and place flags.
 * The player does not have a duelist entry before the start of the array. */
void Duelist_SetPosition(int duelist, int x, int y) {
    if (duelist == 0) {
        SYSTEM_WORK()->playerX = x;
        SYSTEM_WORK()->playerY = y;
    } else {
        DuelistRecord *state = Duelist_GetState(duelist);
        state->x = x;
        state->y = y;
    }
}
void SysWork_SetArea(int area) { SYSTEM_WORK()->area = area; }
void Duelist_GetPosition(int duelist, int *x, int *y) {
    if (!duelist) {
        *x = SYSTEM_WORK()->playerX;
        *y = SYSTEM_WORK()->playerY;
    } else {
        const DuelistRecord *state = Duelist_GetState(duelist);
        *x = state->x;
        *y = state->y;
    }
}

u32 Duelist_GetArea(int duelist) {
    return duelist ? Duelist_GetState(duelist)->area : SYSTEM_WORK()->area;
}
int SysWork_GetPartOfDay(void) { return Time_GetPartOfDay(SysWork_GetTime()); }
int SysWork_GetWeekdayAfter(int days) {
    int y = days + SysWork_GetDay();
    return y % 7;
}
int SysWork_HasMapMark(int event) {
    if (event < 1 || event > 8)
        abort();
    return SYSTEM_WORK()->mapMarks & (1u << (event - 1));
}
extern int MapPlace_GetBitMask(int number);
u32 MapPlace_IsOpen(int number) {
    return SYSTEM_WORK()->openPlaces & MapPlace_GetBitMask(number);
}
