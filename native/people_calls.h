/* SDK boundary. The replay owns the animation objects. Only the host
 * accessors may dereference them because the historical control includes
 * an additional sequenceIndex field. */
#define gOv011_PersonSprites (gOv011_Map.personSprites)
#define gOv011_EventSprites (gOv011_Map.eventSprites)
extern void *map_animation(int,int);
extern void map_tick(void *,int);
extern int map_frame(void *,int);
extern void map_set_frame(void *,unsigned);
extern void map_active(void *,int);
extern int map_playing(void *);
extern void *map_add_animation(int,void *,int *,int,int,void *,int,int,int,int,int,int);
extern Sprite *func_02005dac(int,int);
extern int func_0201942c(int);
extern int sprintf(char *,const char *,...);
#define SpriteList_Add func_02005dac
#define Duelist_IsSpirit func_0201942c
#define SpriteList_AddAnimation map_add_animation
#define CellAnimation_SetActive map_active
#define CellAnimation_IsPlaying map_playing
#define CellAnimation_SetFrame map_set_frame
#define CellAnimation_GetFrame(a) map_frame(a,0)
#define CellAnimation_GetFrameCount(a) map_frame(a,1)
#define OS_SPrintf sprintf
char data_ov011_021d3fcc[]="FaceIcon/Face%03d.LZ5bg";
#include "../src/overlay011/ov011_person_animation.c"
#include "../src/overlay011/Ov011_AddPersonSprites.sp1p2.c"
#include "../src/overlay011/Ov011_AddEventSprites.sp1p2.c"
#include "../src/overlay011/Ov011_AnimateEvents.c"
/* The legacy definition types its unused parameter as int. Preserve
 * the typed caller declaration, including the entire pointer on x64. */
#define func_ov011_021d12bc(arg) func_ov011_021d12bc(MapPerson *person)
#include "../libs/nitro/func_ov011_021d12bc.legacy.c"
#undef func_ov011_021d12bc
#include "../src/overlay011/ov011_draw_people.c"
#undef OS_SPrintf

/* Ov011_StartMap initializes the player and all reserved slots in order. */
static int bind_people(MapWork *m) {
    for (int i=0;i<4;i++) {
        m->personSprites[i]=map_animation(0,i);
        if (!m->personSprites[i]) return 0;
    }
    for (int i=0;i<5;i++) {
        m->radarSprites[i]=map_animation(2,i);
        if (!m->radarSprites[i]) return 0;
    }
    m->eventSprites[0]=map_animation(3,0);
    if (!m->eventSprites[0]) return 0;
    Ov011_ClearPeople();
    for (int i=0;i<PEOPLE;i++) if (Ov011_AddPerson()!=i) return 0;
    Ov011_SetPersonAnimation(0,FIGURE_PLAYER);
    for (int i=1;i<PEOPLE;i++) {
        Ov011_SetPersonAnimation(i,FIGURE_DUELIST);
        Ov011_SetPersonShown(i,0);
        Ov011_SetPersonIcon(i,((i-1)<<8)+0xd880,0);
    }
    return !trigger_failed();
}

/* Place files follow the same NCER/NANR/NCGR/NCLR contract as the
 * initial five banks. Only the names, never ARM pointers, enter map.bin. */
extern Keys data_02104bac;
#define gKeys data_02104bac
_Static_assert(__builtin_offsetof(Keys,held)==0x52,"keys ABI");
static SpriteFiles buildings[AREAS];
#define gOv011_PlaceFiles buildings
#define gOv011_PlaceSprites (gOv011_Map.placeSprites)
extern void func_0201ef90(AnimationBank **,CellBank **,CellAnimation **,
        int,int,int,SpriteFiles *,int,int,void **);
extern void func_0201ef3c(AnimationBank *,CellAnimation **,void **);
#define SpriteSet_Load func_0201ef90
#define SpriteSet_Free func_0201ef3c
#include "../src/overlay011/gOv011_FirstPlaces.c"
#include "../src/overlay011/Ov011_LoadPlaceSprites.c"
#include "../src/overlay011/Ov011_AddPlaceSprites.sp1p2.c"
extern char *map_region_path(unsigned,unsigned);
static int prepare_buildings(MapWork *m) {
    unsigned area=m->area;
    if (!area || area>AREAS) return 0;
    SpriteFiles *f=&buildings[area-1];
    *f=(SpriteFiles){map_region_path(area,2),map_region_path(area,3),
                     map_region_path(area,4),map_region_path(area,5)};
    if (!f->ncer || !f->nanr || !f->ncgr || !f->nclr) return 0;
    const u8 *bank=File_Load(f->nanr,4,0);
    if (card_length(bank)<48 || !File_Load(f->ncer,4,0) ||
        !File_Load(f->ncgr,4,0) || !File_Load(f->nclr,4,0)) return 0;
    unsigned count=bank[24]+256u*bank[25];
    if (!count || count>sizeof m->placeSprites/sizeof m->placeSprites[0]) return 0;
    return count>=2u*native_areas[area-1].count;
}
static int buildings_loaded(MapWork *m) {
    const u8 *bank=(const u8 *)m->placeAnimations;
    if (card_length(bank)<48) return 0;
    unsigned count=bank[24]+256u*bank[25];
    if (count>8 || !count) return 0;
    for (unsigned i=0;i<count;i++) if (!m->placeSprites[i]) return 0;
    return m->placeAnimations==(void *)bank && m->placeLoaded[0] && m->placeLoaded[1];
}
