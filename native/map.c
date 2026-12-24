#include "card.h"
#include "host2d.h"
#include <stdio.h>
#include <stdlib.h>

#ifdef GX_MAP_QUEUE
void *scene_keys(void) {
    _Static_assert(offsetof(Keys,held)==0x52 && offsetof(Keys,pressed)==0x54 &&
        offsetof(Keys,repeated)==0x56,"EUR key fields");
    return &data_02104bac;
}
#endif

_Alignas(8) unsigned char data_ov011_021d4000[0x820];
#define map_ram data_ov011_021d4000
extern int trigger_init(void),trigger_tick(void);
_Alignas(4) char data_ov000_021c7530[92];
#define display_ram data_ov000_021c7530
char data_ov000_021c752c[4],data_ov000_021c7594[48];
extern void func_ov000_021aae54(void),func_ov000_021af4bc(void);
extern void func_ov000_021ab4bc(int,int);

extern void G3X_InitMtxStack(void),G3X_SetClearColor(int,int,short,int,int);
extern void NNS_G3dGlbInit(void);
extern void NNS_GfdInitFrmTexVramManager(unsigned,int);
extern void NNS_GfdInitFrmPlttVramManager(int,int);
#ifdef GX_MAP_QUEUE
/* The older action takes the address of a DS label inside MapWork.
 * Resolve that member in its x64 owner, as in the current Ov011_InitMap. */
extern void init_map_allocator(int heap,int alignment);
#undef NNS_FndInitAllocatorForExpHeap
#define NNS_FndInitAllocatorForExpHeap(label,word,align) init_map_allocator(data_02104f1c.heap,align)
#endif
#include "build/map.inc"

static int stopped,waiting;
int map_waiting(void) { return waiting; }
static int map_load(void) {
    static int pending;
    if (!pending) {
        waiting=1;
        pending=map_load_objects();
        if (!pending) stopped=-1;
        return 0;
    }
    if (!card_complete()) { waiting=1; return 0; }
    pending=0;
    if (!trigger_init()) { stopped=-1; return 0; }
    return 1;
}
static Input controls;
static int map_run(void) {
    if (card_frame_stalled()) { waiting=1; return 0; }
    card_begin_batch();
    int done=trigger_tick();
    stopped=done<0?-1:event_step(controls);
    extern void map_submit_people(void);
    if (!stopped) map_submit_people();
    return done>0 && !stopped;
}
extern int func_ov011_021d0938(void),trigger_failed(void);
int (*data_ov011_021d38bc[5])(void)={func_ov011_021ca0c4,map_load,map_run,func_ov011_021d0938};
extern int func_02001540(void);
int map_advance(Input input) {
    controls=input;
    waiting=0;
    func_02001540();
    if (trigger_failed()) return -1;
    return stopped;
}
_Alignas(4) static u8 area_data[5220];
static struct { u8 *file,*tiles,*map; int flags; } area;
#include "build/area.inc"

static u32 checksum(const void *p,size_t n,u32 value) {
    for (size_t i=0;i<n;i++) value=31*value+((const u8 *)p)[i];
    return value;
}

static char region[5][7][48];
int map_open(void) {
    FILE *f=fopen("map.bin","rb");
    if (!f) return 0;
    int ok=fread(data_ov011_021d3034,1,20,f)==20 &&
           fread(area_data,1,sizeof area_data,f)==sizeof area_data &&
           fread(region,1,sizeof region,f)==sizeof region && fgetc(f)==EOF;
    for (int i=0;i<5;i++) for (int j=0;j<7;j++) if (region[i][j][47]) ok=0;
    // The original block scanner expects a well-formed header and block lengths.
    u16 offset,count;
    u32 length,entries;
    memcpy(&offset,area_data+12,2);
    memcpy(&count,area_data+14,2);
    memcpy(&length,area_data+20,4);
    memcpy(&entries,area_data+72,4);
    ok=ok && offset==16 && count>=2 && length==44 && !memcmp(area_data+60,"BGDT",4) && entries==2048;
    fclose(f);
    return ok;
}
void map_report(void) {
    struct ModeState *s=(struct ModeState *)(map_ram+0x3c);
    fprintf(stderr,"map setup step=%d camera=%d,%d scale=%d planes=%02x,%02x brightness=%d,%d\n",
            data_021040ac.step,s->x,s->y,s->scale,(REG_DISPCNT>>8)&31,(REG_DB_DISPCNT>>8)&31,
            host_master_level(*REG_MASTER_BRIGHT),host_master_level(*REG_DB_MASTER_BRIGHT));
}

static struct {
    SpriteFiles files;
    AnimationBank *bank;
    CellBank *cells;
    CellAnimation *sprites[24];
    void *loaded[2];
} sets[8];
// Map, dialogue, two portraits and both main-screen choice banks coexist.
// Base banks, pointer, two portraits, cursor, choice buttons and buildings.
enum { ANIMATION_CAPACITY=25+7+2*18+2+8+8 };
static CellAnimation pool[ANIMATION_CAPACITY];
static unsigned used;
static unsigned char occupied[ANIMATION_CAPACITY];
static void release_sprite_resource(void *ptr) {
    for (unsigned i=0;i<ANIMATION_CAPACITY;i++) if (ptr==pool+i) {
        if (!occupied[i]) abort();
        memset(pool+i,0,sizeof *pool);
        occupied[i]=0;
        used--;
        return;
    }
    // Immutable NitroFS files belong to the session cache.
    if (ptr && !card_length(ptr)) abort();
}
#define Task_InvokeLocked release_sprite_resource
#define func_0201ef3c release_animation_list
#include "../src/main/func_0201ef3c.c"
#undef func_0201ef3c
#undef Task_InvokeLocked

void func_0201ef3c(AnimationBank *bank,CellAnimation **sprites,void **loaded) {
    // Native banks retain the file header. Nitro uses the ABNK payload.
    if (card_length(bank)<48 || bank!=loaded[1]) abort();
    state_0201ef3c_t state;
    memcpy(&state.count,(u8 *)bank+24,2);
    if (state.count>24) abort();
    void *list[24];
    for (unsigned i=0;i<state.count;i++) list[i]=sprites[i];
    release_animation_list(&state,list,loaded);
    memset(sprites,0,state.count*sizeof *sprites);
    loaded[0]=loaded[1]=NULL;
}

static void func_0201f090(AnimationBank *bank,CellBank *cells,CellAnimation **sprites) {
    u16 count;
    if (host_size(bank)<48 || host_size(cells)<48) return;
    memcpy(&count,(u8 *)bank+24,2);
    if (count>24 || (!sprites[0] && count+used>ANIMATION_CAPACITY)) return;
    for (unsigned i=0;i<count;i++) {
        if (!sprites[i]) {
            if (used>=ANIMATION_CAPACITY) return;
            unsigned slot=0;
            while (occupied[slot]) slot++;
            occupied[slot]=1;
            sprites[i]=pool+slot;
            used++;
        }
        CellAnimation *anim=sprites[i];
        NNS_G2dInitAnimCtrl(&anim->control);
        NNS_G2dInitCellAnimation(anim,bank,cells);
        anim->control.sequenceIndex=i;
        anim->control.active=1;
        NNS_G2dTickCellAnimation(anim,0);
    }
}
#include "build/map_sprites.inc"

// Bank 11 files are resolved from the overlay tables in map.bin.

static void *region_files[7];
const char *map_resource(unsigned id) {
    // EUR table 021d38a8[10] is also 021d38d0[0].
    return id ? region[id-1][0] : "Map/Map_Sita_01.LZ5bg";
}
extern unsigned func_02019184(int);
extern int trigger_text(void);
static int load_region(void) {
    unsigned id=func_02019184(0);
    if (id<1 || id>5) return 0;
    struct ModeState *s=(struct ModeState *)(map_ram+0x3c);
    s->mode=id;
    s->next=id;
    for (int i=0;i<7;i++) {
        region_files[i]=func_02006c0c(region[id-1][i],4,0);
        if (!region_files[i]) return 0;
    }
    return 1;
}
static int load_bank(const char *base) {
    static const char *suffix[]={"ncer","nanr","ncgr","nclr"};
    for (int i=0;i<4;i++) {
        char name[48];
        snprintf(name,sizeof name,"%s.LZ%s",base,suffix[i]);
        if (!func_02006c0c(name,4,0)) return 0;
    }
    return 1;
}
int map_load_objects(void) {
    card_begin_batch();
    memset(occupied,0,sizeof occupied);
    used=0;
    for (int i=0;i<5;i++) if (!host_map_files(i,&sets[i].files)) return 0;
    load_objects();
    fprintf(stderr,"map sprite sets=5 sequences=%u\n",used);
    if (used!=25) return 0;
    void *mask=func_02006c0c("Map/Area_Atari.LZ5bg",4,0);
    if (card_length(mask)!=sizeof area_data || memcmp(mask,area_data,sizeof area_data)) return 0;
    area_load();
    void *latin;
    if (!func_02006c0c("LCFont/LC12.LZbin",4,0) ||
        !(latin=func_02006c0c("LCFont/lc_latin12.LZbin",4,0)) ||
        card_length(latin)!=sizeof art.font || !trigger_text()) return 0;
    memcpy(art.font,latin,sizeof art.font);
    actors_init();
    if (!func_02006c0c("FaceIcon/Face001.LZ5bg",4,0) || !load_region() ||
        !func_02006c0c("Bustup/MojiWaku_2.LZ5bg",4,0) ||
        !func_02006c0c("Map/TimeBar.LZ5bg",4,0) ||
        !load_bank("Map/MapObj_01") || !load_bank("Map/Menu_Cursor")) return 0;
    card_submit();
    u32 hash=0;
    for (int i=0;i<5;i++) hash=checksum(actors[i],16,hash);
    fprintf(stderr,"actors=%08x area=%08x map=%d tiles=%d flags=%d\n",hash,
            checksum(area.file,sizeof area_data,0),(int)(area.map-area.file),
            (int)(area.tiles-area.file),area.flags);
    return 1;
}

// Banks belong to a visible actor slot, not to a particular cast member.
CellAnimation **event_sprites(int slot,int group,int tile,int palette) {
    static char paths[2][4][48];
    static const char *ext[]={"ncer","nanr","ncgr","nclr"};
    if ((unsigned)slot>=3 || (unsigned)group>255 || (!group)!=(!slot)) return NULL;
    int i=5+slot;
    int reload=sets[i].bank!=NULL;
    if (group) {
        char (*path)[48]=paths[slot-1];
        for (int j=0;j<4;j++) {
            snprintf(path[j],48,"Bustup/bu%03d.LZ%s",group,ext[j]);
            if (!card_reload(path[j])) return NULL;
        }
        sets[i].files=(SpriteFiles){path[0],path[1],path[2],path[3]};
        const u8 *anim=func_02006c0c(path[1],4,0);
        if (card_length(anim)<48 || memcmp(anim,"RNAN",4) || anim[24]!=18 || anim[25]) return NULL;
    } else if (!reload && !host_event_files(0,&sets[i].files)) return NULL;
    if (!reload || group) {
        unsigned before=used;
        func_0201ef90(&sets[i].bank,&sets[i].cells,sets[i].sprites,tile,palette,2,
                      &sets[i].files,1,512,sets[i].loaded);
        if (used-before!=(reload?0u:group?18u:7u)) return NULL;
    }
    return sets[i].sprites;
}
void *map_view(void) { return map_ram+0x3c; }

#include "build/mask.inc"
extern int func_ov011_021cacec(int);
int map_background(int x,int y) {
    void *mask=region_files[1];
    mask_view.map=func_0201d6f8(mask);
    mask_view.tiles=func_0201d710(mask);
    mask_view.stride=func_0201d6b4(mask);
    x>>=12; y>>=12;
    fprintf(stderr,"map position=%d,%d stride=%u\n",x,y,mask_view.stride);
    if ((unsigned)x>=512 || (unsigned)y>=512 || mask_view.stride!=2) return 0;
    size_t off=2*((x>>3)+64*(y>>3));
    if (mask_view.map+off+2>mask_view.tiles) return 0;
    unsigned tile=*(u16 *)(mask_view.map+off)&1023;
    if ((size_t)(mask_view.tiles-(u8 *)mask)+64*(tile+1)>card_length(mask)) return 0;
    unsigned v=func_ov011_021ca400(x,y)&15;
    map_ram[0x2bc]=v;
    extern int native_area_grid(char *,char *,int,int,int);
    unsigned id=func_02019184(0);
    if (id<1 || id>5 || !native_area_grid(region[id-1][1],region[id-1][6],x,y,v)) return 0;
    fprintf(stderr,"map mask=%u\n",v);
    return v && func_ov011_021cacec(0);
}


// Native counterpart of the overlay 11 release list. Map animations are
// arena entries, immutable NitroFS buffers are shared for the session.
// No 3D resources are allocated in the currently supported initialization.
void func_ov011_021d0884(void) {
    extern void native_close_grid(void);
    native_close_grid();
    extern void map_release_people(void);
    map_release_people();
    func_020058b4();
    extern void event_release(void);
    event_release();
    memset(sets,0,sizeof sets);
    memset(pool,0,sizeof pool);
    host_release_scrolling();
    memset(region_files,0,sizeof region_files);
    memset(occupied,0,sizeof occupied);
    used=0;
}

// The game adds CELL_SIZE bytes to a cell address. Keep the pool index
// and the byte displacement in one 32-bit field without casting a pointer.
int host_cell_ref(CellAnimation *anim) {
    for (int i=0;i<ANIMATION_CAPACITY;i++) if (occupied[i] && anim==pool+i)
        return ((i+1)<<16) | (anim->cell*CELL_SIZE);
    abort();
}
void *func_0201e964(int engine,int ref,int *position,int affine,int twice,void *matrix,
                    int order,int priority,int picture,int palette,int mode,int mosaic) {
    unsigned slot=((unsigned)ref>>16)-1;
    if (slot>=ANIMATION_CAPACITY || !occupied[slot] || (ref&7) || affine || twice || matrix || (unsigned)mode>3 || (unsigned)mosaic>1) abort();
    return host_draw_cell(engine,pool[slot].cellBank,(ref&65535)/8,position,picture,palette,order,priority,mode,mosaic);
}

void *map_animation(int bank,int sequence) {
    if ((unsigned)bank>=5 || (unsigned)sequence>=24) return NULL;
    return sets[bank].sprites[sequence];
}
void map_tick(void *p,int step) { NNS_G2dTickCellAnimation(p,step); }
void map_active(void *p,int active) { ((CellAnimation *)p)->control.active=active; }
int map_playing(void *p) { return ((CellAnimation *)p)->control.active; }
void *map_add_animation(int engine,void *p,int *position,int affine,int twice,void *matrix,
                        int order,int priority,int tile,int palette,int mode,int mosaic) {
    /* SpriteList_AddAnimation assigns mode to a two-bit OBJ field.
     * The radar passes 0x2000 on its arrow call. */
    return func_0201e964(engine,host_cell_ref(p),position,affine,twice,matrix,
                        order,priority,tile,palette,mode&3,mosaic);
}
char *map_region_path(unsigned area,unsigned index) {
    if (!area || area>5 || index>=7) return NULL;
    return region[area-1][index];
}

#ifdef GX_PLACEMENT_TEST
unsigned host_pressed_keys(void) {
    _Static_assert(sizeof(Keys)==0x58 && __builtin_offsetof(Keys,pressed)==0x54,"replay key state");
    return data_02104bac.pressed;
}
#endif
