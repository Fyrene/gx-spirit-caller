/* Standalone x64 MapWork. Only the contiguous pointer-free ranges travel
 * between this object and the older event modules' byte-addressed view. */
#include "map_host.h"
#include <stddef.h>
extern int trigger_missing(const char *);
extern void *map_view(void);
extern unsigned char host_io[];
extern unsigned long long card_length(const void *);
extern const char *map_resource(unsigned);
extern int read_island_points(void *);
extern void island_report(int,int,int,int,int,int);
extern int trigger_failed(void);
static void unavailable_menu(int size) {
    (void)size;
    trigger_missing("Ov000_LoadMenuGraphicsOnBg0");
}
#define Ov000_LoadMenuGraphicsOnBg0 unavailable_menu
extern void func_ov000_021b284c(void);
#define Ov000_PlayPlaceMusic func_ov000_021b284c
extern void *func_02006c0c(const char *,int,int);
extern int func_0201e5b8(BackgroundLoad *);
extern u8 *func_0201d710(void *);
extern void *func_0201d6f8(void *);
extern int func_0201d6b4(void *);
extern void func_ov000_021ab4ec(int,int),func_ov000_021ace4c(unsigned),func_ov000_021af338(unsigned);
extern int func_ov000_021ad3e8(void),func_ov000_021b142c(void);
MapScene host_scene11;
static HostPeople persons;
Story host_view_story;
static MapPoint points[AREAS];
static char *hits[1+AREAS]={"Map/Area_Atari.LZ5bg"};
#define host_people persons
#define gOv011_Buttons host_scene11.work.buttons
#define data_ov000_021c75c4 host_view_story.window
#define gOv000_Story host_view_story
#define island_points points
#define gOv011_HitMapPaths hits
#undef ISLAND_BACKGROUND_PATH
#define ISLAND_BACKGROUND_PATH ((char *)map_resource(0))
#undef SYSTEM_WORK
#define SYSTEM_WORK() ((SystemWork *)GetSystemWork())
#undef REG_BG0OFS
#undef REG_BG1OFS
#define REG_BG0OFS (*(volatile u32 *)(host_io+16))
#define REG_BG1OFS (*(volatile u32 *)(host_io+20))
#define Ov000_HidePlanes func_ov000_021ab4ec
#define Ov000_SetWindowStyle func_ov000_021ace4c
#define Ov000_SetMenuPlanes func_ov000_021af338
#define Ov000_OpenWindow func_ov000_021ad3e8
#define Ov000_IsScriptDone func_ov000_021b142c
#define GraphicsFile_GetBackgroundTiles func_0201d710
#define GraphicsFile_GetMap func_0201d6f8
#define GraphicsFile_GetMapEntrySize func_0201d6b4
#define File_Load func_02006c0c

int GraphicsLoad_Init(BackgroundLoad *b) {
    *b=(BackgroundLoad){.width=32,.height=32};
    return 0;
}
int GraphicsLoad_Run(BackgroundLoad *b) {
    if (!b->file || !func_0201e5b8(b)) return trigger_missing("island BGDT");
    return 1;
}
/* The DS map word also accepts a RAM destination. Carry that pointer
 * separately on x64 to preserve every shared descriptor field offset. */
int GraphicsLoad_Map(BackgroundLoad *b,u16 *output,size_t cells) {
    extern int upload_text_map(const BackgroundLoad *,u16 *,size_t);
    if (!b->file || !output || !upload_text_map(b,output,cells))
        return trigger_missing("BGDT to RAM");
    return 1;
}
#include "../src/overlay011/gOv011_AreaWidths.c"
#include "../src/overlay000/Ov000_ClearButtonChosen.c"
#include "../src/overlay000/Ov000_SetButtonState.c"
#include "../src/overlay000/Ov000_SetMenuLoader.c"
#include "../src/overlay000/Ov000_IsPenOnButton.c"

#include "../src/overlay011/gOv011_AreaDistances.c"
#define NNS_G2dTickCellAnimation map_tick
#include "island_calls.h"
#include "people_calls.h"
#define gOv011_ButtonSprites (gOv011_Map.buttonSprites)
#include "build/map_buttons.inc"
#undef gOv011_NextAreas
#include "../src/overlay011/ov011_map_tables.c"
static int bind_buttons(MapWork *map) {
    int i;
    Ov000Button *button;
    for (i=0;i<8;i++) {
        map->buttonSprites[i]=map_animation(1,i);
        if (!map->buttonSprites[i]) return 0;
    }
#include "build/map_controls.inc"
    return 1;
}
#include "../src/overlay011/Ov011_AnimatePeople.c"
#include "../src/overlay011/gOv011_SpotPictures.c"
extern void func_ov000_021af560(int,int,int);
extern unsigned func_0201b6e4(int);
#define Ov000_SetBackground func_ov000_021af560
#define MapPlace_IsOpen func_0201b6e4
#undef SPOT_PICTURE
#define SPOT_PICTURE(area,spot) gOv011_SpotPictures[(area)-1][(spot)-1]
static u8 place_pictures[1+AREAS][AREA_PLACES];
_Static_assert(sizeof(place_pictures)==48 && sizeof(gOv011_SpotPictures)==80,"EUR picture rows");
extern int load_picture_tables(void *,const void *,void *,void *,void *);
#undef PLACE_PICTURE
#define PLACE_PICTURE(area,index) place_pictures[area][index]
#include "../src/overlay011/ov011_places.c"
#include "../src/overlay011/ov011_picture.c"
#include "../src/overlay011/ov011_pen.c"
#pragma clang attribute push (__attribute__((always_inline)), apply_to=function)
#undef PLACE_X
#undef PLACE_Y
#undef PLACE_COLOUR
#define PLACE_X(a,i) native_areas[a].centres[i].x
#define PLACE_Y(a,i) native_areas[a].centres[i].y
#define PLACE_COLOUR(a,i) native_areas[a].colours[i]
#define gOv011_Target ((Point){gOv011_Map.targetX,gOv011_Map.targetY})
#define gOv011_RadarSprites (gOv011_Map.radarSprites)
extern u16 map_atan2_index(int,int);
extern int func_02018b48(void),func_02036590(unsigned,int);
#define FX_Atan2Idx map_atan2_index
#define SysWork_GetNextScene func_02018b48
extern int effect_begin(int,int,int,int),effect_stop(unsigned,int);
extern void effect_step(void);
// The radar polls the lifetime of single-instrument effects.
#undef Sound_PlayEffect
#define Sound_PlayEffect effect_begin
#define Sound_FadeOut effect_stop
#include "../src/overlay011/ov011_radar.c"
#undef Sound_PlayEffect
#define Sound_PlayEffect func_02037208
#undef Sound_FadeOut
#define Sound_FadeOut func_02036590
#include "../src/overlay011/ov011_goal.c"
#include "build/map_input.inc"
#include "../src/overlay011/ov011_time_bar.c"
static char *backgrounds[AREAS+1];
#define gOv011_BackgroundPaths backgrounds
extern const short data_ov011_021d300c[10];
static MapPoint entrances[AREAS];
#define gOv011_AreaEntrances entrances
_Static_assert(sizeof entrances==sizeof data_ov011_021d300c,"EUR area entrances");
extern void func_ov000_021ad660(int),func_ov000_021b18c8(int);
#define Ov000_LoadMenuGraphics func_ov000_021ad660
#define Ov000_PlayLoopSound func_ov000_021b18c8

#undef SPOT_PATH
#define SPOT_PATH(area,spot) spot_path(area,spot)
extern void Ov000_DropRestOfText(void),Ov000_SetPortraitsTalking(int,int);
#include "../src/overlay011/Ov011_ShowChoiceText.c"
/* Both releases in the choice unit follow GraphicsLoad_Run. The hit
 * map unit only releases its own previous File_Load result. */
extern void card_release_file(void *);
#define Task_Invoke card_release_file
#include "../src/overlay011/ov011_choice.c"
#undef Task_Invoke
#undef Ov011_FindPathToSlot
#undef Ov011_ShowPicture
#define G2x_SetBGyAffine_ island_affine
#include "../src/overlay011/ov011_highlight.c"
#undef G2x_SetBGyAffine_
#define Task_InvokeLocked card_release_file
#include "../src/overlay011/ov011_hit_map.c"
#undef Task_InvokeLocked
extern void grid_release(void *);
#define Task_InvokeLocked grid_release
extern void *native_random_state(void);
typedef __typeof__(data_02102c64) NativeRandom;
#define data_02102c64 (*(NativeRandom *)native_random_state())
#include "../src/overlay011/ov011_walk_grid.c"
#undef Task_InvokeLocked
#include "../src/overlay011/ov011_path.c"
#define gOv011_AreaPlaces ((const u8 (*)[sizeof(MapArea)])((const u8 *)area_storage+offsetof(MapArea,places)))
#include "../src/overlay011/ov011_people.c"
extern void func_02019160(int);
#define SysWork_SetArea func_02019160
#include "../src/overlay011/ov011_place_people.c"
/* ov011:021d33bc is the second 0x72-byte entry at 021d334a. */
_Static_assert((AREA_WEST-1)*sizeof(MapArea)==0x021d33bc-0x021d334a,"west area");
#define gOv011_WestArea native_areas[AREA_WEST-1]
#include "../src/overlay011/ov011_player.c"
#include "../src/overlay011/ov011_scroll.c"
/* The legacy Background keeps three 32-bit handles at its start. */
static Background background_fields(void) {
    Background b={0};
    extern unsigned char legacy_background[] __asm__("data_ov000_021c7594");
    unsigned bits;
    __builtin_memcpy(&bits,legacy_background+0x24,4);
    b.nextPicture=(bits>>13)&255;
    return b;
}
#define data_ov000_021c7594 background_fields()
#include "../src/overlay011/ov011_sound.c"
#undef data_ov000_021c7594
extern int func_ov000_021af3f0(void);
#define Ov000_ShowWindow func_ov000_021af3f0
#include "../src/overlay011/ov011_window.c"

/* Both views use the upstream switch. Each entry validates its resources
 * before the original routine swaps any pointer-bearing state. */
#include "../src/overlay011/ov011_view.c"

#pragma clang attribute pop
#define SPAN(a,b) (offsetof(MapWork,b)-offsetof(MapWork,a))
_Static_assert(SPAN(scroll,islandScroll)==12 && sizeof(Vec3)==12,"camera ABI");
_Static_assert(SPAN(pathTime,view)==0x264-0x218 && SPAN(view,viewTimer)==0x288-0x264,"scalar ABI");
static void transfer(int publish) {
    unsigned char *raw=map_view();
    MapWork *m=&host_scene11.work;
    unsigned char *camera=(unsigned char *)m+offsetof(MapWork,scroll);
    unsigned char *fields=(unsigned char *)m+offsetof(MapWork,pathTime);
    if (publish) {
        __builtin_memcpy(raw+0x1fc,camera,24);
        __builtin_memcpy(raw+0x218,fields,0x28c-0x218);
    } else {
        __builtin_memcpy(camera,raw+0x1fc,24);
        __builtin_memcpy(fields,raw+0x218,0x28c-0x218);
    }
}
/* Check both indexing conventions against all EUR area records on load.
 * This runs before an area owns any visible UI. Restore the active ID. */
static int check_area_colours(void) {
    MapWork *m=&gOv011_Map;
    unsigned old=m->area;
    int ok=1;
    for (unsigned i=0;i<AREAS && ok;i++) {
        MapArea *a=&native_areas[i];
        m->area=i+1;
        if (a->count>AREA_PLACES) { ok=0; break; }
        for (int j=0;j<a->count;j++) {
            if (!a->colours[j] || Ov011_FindPlaceByColour(a->colours[j])!=j ||
                !PLACE_PICTURE(i+1,j)) { ok=0; break; }
        }
        if (Ov011_FindPlaceByColour(0)!=-1) ok=0;
    }
    m->area=old;
    return ok;
}
/* The legacy caller tests for success, whereas upstream returns void. */
int func_ov011_021cabbc(int part,int immediate) {
    transfer(0);
    MapWork *m=&gOv011_Map;
    if (!m->area || m->area>AREAS || part<CURRENT_PART || part>NIGHT)
        return trigger_missing("area picture parameters");
    if (m->touchedPlace) {
        int index=Ov011_FindPlaceByColour(m->touchedPlace);
        if (index<0 || index>=AREA_PLACES) return trigger_missing("unknown place colour");
    } else if (!m->highlight || m->highlight>AREA_SPOTS) {
        return trigger_missing("spot picture index");
    }
    Ov011_ShowPictureAt(part,immediate);
    return !trigger_failed();
}
extern int prepare_grid_owner(MapWork *,Allocator *,char *);
extern void area_report(int,int,int,int,int,unsigned long long);
/* EUR uses both 16- and 32-bit hit entries. The tile ID is in the
 * first halfword. Validate the actual stride and all tile references. */
static int valid_area_hit(void *file) {
    if (!file || card_length(file)<64) return 0;
    int stride=GraphicsFile_GetMapEntrySize(file);
    const u8 *map=GraphicsFile_GetMap(file), *tiles=GraphicsFile_GetBackgroundTiles(file);
    if ((stride!=2 && stride!=4) || !map || !tiles || tiles!=map+4096*stride) return 0;
    unsigned long long bytes=card_length(file);
    for (int i=0;i<4096;i++) {
        u16 entry;
        __builtin_memcpy(&entry,map+i*stride,2);
        if ((tiles-(const u8 *)file)+64u*((entry&1023)+1)>bytes) return 0;
    }
    return 1;
}
static void open_area(MapWork *m) {
    unsigned a=m->area;
    if (m->view!=VIEW_ISLAND || !a || a>AREAS || m->playerArea!=a ||
        !m->pathFinder || !read_spot_paths(spot_paths) || Ov011_IsScriptOver()) {
        trigger_missing("area entry state or paths");
        return;
    }
    __builtin_memcpy(entrances,data_ov011_021d300c,sizeof entrances);
    backgrounds[a]=map_region_path(a,0);
    hits[a]=map_region_path(a,1);
    char *walk=map_region_path(a,6);
    if (!File_Load(backgrounds[a],4,0) || !valid_area_hit(File_Load(hits[a],4,0)) ||
        !prepare_grid_owner(m,&m->allocator,walk) || !prepare_buildings(m) ||
        !File_Load(walk,4,0)) {
        trigger_missing("area view resources");
        return;
    }
    Ov011_OpenView(VIEW_AREA);
    if (trigger_failed()) return;
    area_report(a,m->playerX>>12,m->playerY>>12,m->spot,m->openPlaces,data_02102c64.state);
    if (m->view!=VIEW_AREA || !m->hitMapFile || !m->hitMapTiles ||
        !m->hitMap || m->hitMapEntrySize!=GraphicsFile_GetMapEntrySize(m->hitMapFile)) trigger_missing("area hit map state");
    if (!buildings_loaded(m)) trigger_missing("area buildings");
    if (!m->spot || !m->highlightFile || m->highlight!=m->spot)
        trigger_missing("area highlight state");
    if (m->playerX!=FX(entrances[a-1].x) || m->playerY!=FX(entrances[a-1].y))
        trigger_missing("area player position");
    if (gOv011_WalkGrid.count!=GRID_TILES*GRID_TILES ||
        m->pathFinder->search.goal.x!=m->playerX || m->pathFinder->search.goal.y!=m->playerY)
        trigger_missing("area search goal");
    if (host_view_story.window.loadMenu!=func_ov000_021ad660)
        trigger_missing("area menu loader");
    if (trigger_failed()) return;
    transfer(1);
}
void native_open_view(int view) {
    transfer(0);
    MapWork *m=&host_scene11.work;
    if (view==VIEW_AREA) { open_area(m); return; }
    if (view!=VIEW_ISLAND || m->view!=VIEW_AREA || m->playerArea<1 ||
        m->playerArea>AREAS || !read_island_points(points)) {
        trigger_missing("unsupported view or invalid origin");
        return;
    }
    const void *bg=File_Load(map_resource(0),4,0);
    const void *mask=File_Load(hits[0],4,0);
    if (!bg || !mask || card_length(bg)!=37688 || card_length(mask)!=5220) {
        trigger_missing("EUR island resources");
        return;
    }
    if (!load_navigation(m)) {
        trigger_missing("island routes or animation bank");
        return;
    }
    Ov011_OpenView(VIEW_ISLAND);
    if (trigger_failed()) return;
    if (m->view!=VIEW_ISLAND || m->hitMapFile!=mask || !m->hitMapTiles ||
        !m->hitMap || m->hitMapEntrySize!=2 || m->busy || m->hasPath ||
        m->targetX!=m->playerX || m->targetY!=m->playerY ||
        host_view_story.window.loadMenu!=unavailable_menu) {
        trigger_missing("island view state");
        return;
    }
    int x=m->playerX>>12,y=m->playerY>>12;
    if ((unsigned)x>=256 || (unsigned)y>=256) {
        trigger_missing("island position");
        return;
    }
    island_report(m->playerArea,x,y,m->scroll.x>>12,m->scroll.y>>12,
                  Ov011_GetHitMapColour(x,y)&15);
    transfer(1);
}
void native_map_choice(void) {
    transfer(0);
    MapWork *m=&gOv011_Map;
    if (m->view==VIEW_AREA && m->hitMapFile && !m->updateChoice &&
        (!Ov011_IsPenLifted() || Ov011_GetTouchedButton()!=0)) {
        Ov011_FadeHighlight();
        transfer(1);
        return;
    }
    if (m->view!=VIEW_ISLAND || m->area<1 || m->area>AREAS || !m->hitMapFile ||
        Ov011_IsScriptOver()) {
        trigger_missing("island selection outside active script");
        return;
    }
    unsigned prior=m->highlight;
    Ov011_UpdateChoice();
    if (m->highlight!=prior) {
        if (!m->highlightFile) trigger_missing("missing island highlight");
        route_report(m->area,m->playerArea,m->highlight,m->goalStep,m->pathLength,m->pathTime);
    }
    transfer(1);
}
void native_island_move(void) {
    transfer(0);
    MapWork *m=&gOv011_Map;
    if (!m->hitMapFile || !m->personSprites[0]) { trigger_missing("map actors"); return; }
    if (m->view==VIEW_AREA) {
        Ov011_UpdateRadar();
        Ov011_DrawRadar();
    }
    Ov011_AnimateEvents();
    int arrived=Ov011_HasArrived();
    Ov011_MovePlayer();
    Ov011_SortPeople();
    Ov011_DrawPeople();
    if (!arrived && Ov011_HasArrived())
        route_report(m->area,m->playerArea,m->highlight,m->goalStep,m->pathLength,m->pathTime);
    transfer(1);
}
void native_island_vblank(void) {
    effect_step();
    transfer(0);
    if (gOv011_Map.hitMapFile)
        Ov011_LoadHighlight();
}

void func_ov011_021ccf3c(void) {
    transfer(0);
    Ov011_ScrollToTarget();
    transfer(1);
}
extern void route_clock(int,int,int);
int native_island_goal(void) {
    int start=SysWork_GetTime();
    transfer(0);
    MapWork *m=&gOv011_Map;
    if (!m->hitMapFile || (unsigned)m->goalStep>GOAL_WALK) return 0;
    if (m->goalStep==GOAL_WAIT_FOR_AREA && m->view==VIEW_AREA &&
        (m->goal<GOAL_PLACES || (m->goal>=GOAL_PLACES+13 && m->goal<GOAL_POINTS) ||
         m->goal>=GOAL_POINTS+4)) {
        trigger_missing("unsupported area goal");
        return 1;
    }
    unsigned prior=m->highlight;
    int step=m->goalStep;
    int origin=m->playerArea;
    int cost=m->hasPath ? Ov011_GetPathTime() : 0;
    Ov011_UpdateGoal();
    if (m->highlight!=prior) {
        if (!m->highlightFile) trigger_missing("missing island highlight");
        route_report(m->area,origin,m->highlight,step,m->pathLength,m->pathTime);
    }
    if (step==GOAL_WAIT_FOR_AREA && m->goalStep==GOAL_WALK) {
        route_report(m->area,origin,m->highlight,m->goalStep,m->pathLength,m->pathTime);
        if (!m->hasPath || !m->path) trigger_missing("no route to scripted destination");
    }
    if (step==GOAL_WALK && m->goalStep==GOAL_NONE)
        route_clock(start,cost,SysWork_GetTime());
    if (step==GOAL_CROSS_ISLAND && m->goalStep==GOAL_WAIT_FOR_AREA)
        route_clock(start,cost,SysWork_GetTime());
    transfer(1);
    return 1;
}
void native_island_scroll(void) {
    transfer(0);
    MapWork *m=&gOv011_Map;
    if (!m->hitMapFile) return;
    Ov011_UpdateScroll();
    if (m->view==VIEW_ISLAND && m->highlight>0 && m->highlight<=AREAS) Ov011_ZoomIntoArea(m->viewTimer);
    transfer(1);
}

extern int prepare_grid_owner(MapWork *,Allocator *,char *);
extern void close_grid_owner(void);
int native_area_grid(char *mask,char *walk,int x,int y,int colour) {
    transfer(0);
    MapWork *m=&gOv011_Map;
    if (!load_map_areas(native_areas) || !load_picture_tables(place_pictures,gOv011_SpotPictures,&directions,spot_texts,place_texts) ||
        __builtin_memcmp(&directions,&gOv011_NextAreas,sizeof directions) || !check_area_colours())
        return trigger_missing("area picture tables");
    if (m->view!=VIEW_AREA || !mask || !walk || !valid_area_hit(File_Load(mask,4,0)) ||
        !File_Load(walk,4,0) || !prepare_grid_owner(m,&m->allocator,walk))
        return trigger_missing("area grid ownership");
    if (!bind_buttons(m) || !bind_people(m)) return trigger_missing("map sprite banks");
    if (!prepare_buildings(m)) return trigger_missing("area building files");
    Ov011_LoadPlaceSprites(m->area);
    Ov011_FindOpenPlaces(m->area);
    if (!buildings_loaded(m)) return trigger_missing("area building sprite set");
    hits[m->area]=mask;
    Ov011_LoadHitMap();
    if ((unsigned)x>=512 || (unsigned)y>=512 ||
        (Ov011_GetHitMapColour(x,y)&15)!=colour)
        return trigger_missing("area hit map disagreement");
    /* Ov011_ChooseSpot(atTarget) uses this hit colour for the area spot.
     * The prior event loader only published the highlight index. */
    m->spot=colour;
    Ov011_PrepareWalkGrid();
    if (!m->pathFinder || gOv011_WalkGrid.count!=GRID_TILES*GRID_TILES ||
        m->pathFinder->search.goal.x!=m->playerX || m->pathFinder->search.goal.y!=m->playerY)
        return trigger_missing("area path finder");
    extern int load_placement(void);
    extern void report_placement(unsigned,unsigned long long,unsigned long long,unsigned,unsigned,unsigned);
    if (!load_placement() || !data_02102c64.multiplier || !data_02102c64.increment)
        return trigger_missing("placement tables or RNG");
    _Static_assert(sizeof(DuelistRecord)==24 && sizeof(StoryEvent)==6 && sizeof(DuelistSpot)==4,
                   "placement record ABI");
    unsigned long long seed=data_02102c64.state;
    Ov011_PlacePeople();
    unsigned shown=0,present=0;
    for (int i=1;i<PEOPLE;i++) {
        MapPerson *person=&gOv011_People.people[i];
        shown+=person->shown;
        present+=person->present;
        if (person->present && (person->x<0 || person->x>=FX(512) ||
                                person->y<0 || person->y>=FX(512)))
            return trigger_missing("placement coordinates");
    }
    report_placement(m->area,seed,data_02102c64.state,shown,present,
                     ((unsigned char *)GetSystemWork())[0x8f8]);
    transfer(1);
    return 1;
}
void native_close_grid(void) {
    MapWork *m=&gOv011_Map;
    if (m->placeLoaded[0]) {
        SpriteSet_Free(m->placeAnimations,m->placeSprites,m->placeLoaded);
        m->placeAnimations=0;
        m->placeCells=0;
    }
    if (m->path) Ov000_FreePath(m->path);
    m->path=0;
    Ov011_DestructGrid(&gOv011_WalkGrid);
    close_grid_owner();
}

/* Story start and finish both request the neutral island ambience. */
void func_ov011_021c9e98(int view) {
    if (view!=VIEW_ISLAND) {
        trigger_missing("unsupported area ambience request");
        return;
    }
    Ov011_UpdateAmbience(VIEW_ISLAND);
}

void func_ov011_021cd638(void) {
    transfer(0);
    if (gOv011_Map.view==VIEW_AREA && !gOv011_Map.placeLoaded[0]) {
        trigger_missing("unbound building set");
        return;
    }
    Ov011_UpdatePlaces();
    transfer(1);
}


int func_ov011_021d0ffc(int slot) {
    if ((unsigned)slot>=PEOPLE && (slot<PLACE_SLOT || slot>=PLACE_SLOT+AREA_PLACES))
        return trigger_missing("invalid person or place slot");
    return Ov011_GetSlotKind(slot);
}
int func_ov011_021d1028(int slot) {
    transfer(0);
    unsigned area=gOv011_Map.area;
    if (!area || area>AREAS || (unsigned)(slot-PLACE_SLOT)>=native_areas[area-1].count)
        return trigger_missing("place outside area");
    return Ov011_GetSlotPlace(slot);
}

void native_place_at_dorm(void) {
    transfer(0);
    MapWork *m=&gOv011_Map;
    if (m->view!=VIEW_AREA || m->area!=AREA_WEST || m->playerArea!=AREA_WEST ||
        !native_areas[AREA_WEST-1].count) {
        trigger_missing("west area at exit");
        return;
    }
    Ov011_PutPlayerAtRedDorm();
    transfer(1);
    if (m->targetX!=m->playerX || m->targetY!=m->playerY || m->pathTime!=PATH_END || m->hasPath)
        trigger_missing("dorm arrival state");
    else
        route_report(m->area,m->playerArea,m->highlight,m->goalStep,m->pathLength,m->pathTime);
}

#undef REG_BG2CNT
#define REG_BG2CNT (*(volatile u16 *)(host_io+12))
#include "../src/overlay011/ov011_button_state.c"
#include "../src/overlay011/ov011_phases.c"

// Ov011_StartMap ends with this conditional second fade. The zero-frame
// reset in Ov011_InitMap has already run before the resource transfer.
extern void func_ov000_021ab6ec(int,int);
void native_map_fade(void) {
    if (!SYSTEM_WORK()->noFade) func_ov000_021ab6ec(0,16);
}
void native_radar_trace(int tick) {
    MapWork *m=&gOv011_Map;
    if (m->targetSlot && m->targetSlot<PEOPLE && m->signal) {
        int x,y;
        Ov011_GetSlotPosition(m->targetSlot,&x,&y);
        extern void report_radar(int,int,int,int,int,int);
        report_radar(tick,m->targetSlot,x,y,m->signal,m->searchTimer);
    }
}
void native_set_phase(int phase) {
    transfer(0);
    Ov011_SetPhase(phase);
    transfer(1);
}
extern int func_ov011_021cffe4(void);
int native_update_phase(void) {
    transfer(0);
    MapWork *map=&gOv011_Map;
    if (map->phase==PHASE_ARRIVAL) return func_ov011_021cffe4();
    if (map->phase!=PHASE_CHOOSING) return trigger_missing("map phase");
    Ov011_UpdateButtons();
    Ov011_ReadInput();
    int over=Ov011_UpdateChoosing();
    transfer(1);
    return over;
}
#include "map_script.h"
