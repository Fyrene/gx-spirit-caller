/* SDK boundaries whose signatures and labels were checked in eur.tsv. */
extern short data_020bef80[8192];
#define gSinCosTable data_020bef80
extern void func_02006110(int *,int *);
extern unsigned func_0200617c(void);
extern int func_020139b4(void),func_ov011_021cf2dc(void);
extern int func_02037208(int,int,int,int);
extern void func_ov000_021ab4bc(int,int),func_ov000_021ab5d8(int,int,int);
extern void func_ov000_021ab62c(int,int,int),func_ov000_021ab688(int,int,int);
extern void func_ov000_021ab8f8(void),func_ov000_021af4d8(int,int,int);
extern void func_ov000_021b1888(void),func_ov000_021b1910(unsigned);
extern void *G2S_GetBG3CharPtr(void);
#define Touch_GetPoint func_02006110
#define Touch_IsReleased func_0200617c
extern int func_02006194(void);
#define Touch_IsHeld func_02006194
#define SysWork_GetPartOfDay func_020139b4
#define Sound_PlayEffect func_02037208
#define Ov011_IsScriptOver func_ov011_021cf2dc
#define Ov000_ShowPlanes func_ov000_021ab4bc
#define Ov000_AddBlendPlanes func_ov000_021ab5d8
#define Ov000_RemoveBlendPlanes func_ov000_021ab62c
#define Ov000_SetBlendWeights func_ov000_021ab688
#define Ov000_UpdateScreens func_ov000_021ab8f8
#define Ov000_ChangeBackground func_ov000_021af4d8
#define Ov000_SetAmbience func_ov000_021b1910
#define Ov000_StopLoopSound func_ov000_021b1888
#undef REG_BG3CNT
#undef REG_BG0CNT
#define REG_BG3CNT (*(volatile u16 *)(host_io+14))
#define REG_BG0CNT (*(volatile u16 *)(host_io+8))
static char spot_paths[AREAS][10][48];
extern int read_spot_paths(void *);
static char *spot_path(unsigned area,unsigned spot) {
    if (area>=1 && area<=AREAS && spot>=1 && spot<=10) {
        char *path=spot_paths[area-1][spot-1];
        if (*path && !path[47]) return path;
    }
    trigger_missing("unassigned area highlight");
    return 0;
}
extern int read_routes(void *,void *,void *);

extern int load_area_paths(char **);
extern void route_report(unsigned,unsigned,unsigned,unsigned,int,int);
char *gOv011_AreaPaths[AREAS];
AreaRoutes island_routes;
MapPoint *route_sections[6];
/* One-based and zero-based views share the same five records. Leave
 * room for the original lookup's pointer to the following record. */
static MapArea area_storage[AREAS+2];
#define native_areas (area_storage+1)
#define gOv011_AreasFrom1 area_storage
#define gOv011_Areas native_areas
_Static_assert(sizeof(MapArea)*AREAS==570 && __builtin_offsetof(MapArea,centres)==0x2a,"EUR places");
extern int load_map_areas(void *);
static int load_navigation(MapWork *m) {
    static MapPoint padded[6][7];
    MapPoint sections[6][6];
    if (!load_map_areas(native_areas) || !read_routes(points,&island_routes,sections) || !m->personSprites[0] ||
        !load_area_paths(gOv011_AreaPaths)) return 0;
    for (int i=0;i<6;i++) {
        route_sections[i]=padded[i]+1;
        for (int j=0;j<6;j++) route_sections[i][j]=sections[i][j];
    }
    return 1;
}

extern char *func_0202c0c0(int),*func_ov000_021b1e40(char *);
extern void func_ov000_021add44(char *,int),func_ov000_021ab740(int,int);
extern void func_ov000_021ab520(int,int),func_ov000_021ab564(int,int),func_ov000_021ab5ac(int,int);
extern void func_ov000_021af420(void);
extern int func_ov000_021af378(void),func_ov000_021af47c(void),func_ov000_021ab6cc(void);
extern int func_ov000_021ae48c(void),func_0201397c(int);
extern unsigned func_ov000_021ae4ac(void);
#define GameText_Get func_0202c0c0
#define Ov000_DrawText func_ov000_021add44
#define Ov000_FillInNames func_ov000_021b1e40
#define Ov000_AddBrightPlanes func_ov000_021ab520
#define Ov000_RemoveBrightPlanes func_ov000_021ab564
#define Ov000_SetBrightness func_ov000_021ab5ac
#define Ov000_HideWindow func_ov000_021af420
#define Ov000_IsWindowMoving func_ov000_021af378
#define Ov000_IsBackgroundChanging func_ov000_021af47c
#define Ov000_FadeOut func_ov000_021ab740
#define Ov000_IsFadeOver func_ov000_021ab6cc
#define Ov000_IsMenuDone func_ov000_021ae48c
#define Ov000_GetMenuChoice func_ov000_021ae4ac
#define Time_GetPartOfDay func_0201397c

static NextAreas directions;
static u8 spot_texts[6],place_texts[6];
#define gOv011_NextAreas directions
#define gOv011_SpotTexts spot_texts
#define gOv011_PlaceTexts place_texts
