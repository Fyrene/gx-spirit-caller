#include "host2d.h"
#include "room.h"
#ifndef GX_PROTOTYPE
#include "card.h"
#endif
#include <stdio.h>

#ifndef GX_MAP_QUEUE
_Alignas(4) char gRandSeed[4];
#endif
#ifdef GX_PROTOTYPE
struct HostHeap gMemoryState;
#endif
#ifdef GX_PROTOTYPE
static Input pad;
#endif
#ifndef GX_PROTOTYPE
static int loading_bg;
#endif
static void (*vblank)(void);
static int playing=-1,frames,remaining;

#define BG_PATH(x) "Title/" x ".LZ5bg"
char *gOv018_BgFiles[VERSIONS][BG_FILES]={
    [VERSION_EUROPEAN]={BG_PATH("GX_1_E"),BG_PATH("SC_1_E"),BG_PATH("GX_2_E"),
        BG_PATH("SC_2_E"),BG_PATH("Title_E"),BG_PATH("MaruC_E"),BG_PATH("UeGamen"),BG_PATH("SitaGamen")}
};
#define SPRITE_PATHS(ext) { [3][0][0]="Title/StartObj_F.LZ" ext, [2][1][0]="Title/Uzu_E.LZ" ext }
char *gOv018_SpriteFiles[6][2][4]=SPRITE_PATHS("ncgr");
char *gOv018_SpriteNclrFiles[6][2][4]=SPRITE_PATHS("nclr");
char *gOv018_SpriteNanrFiles[6][2][4]=SPRITE_PATHS("nanr");
char *gOv018_SpriteNcerFiles[6][2][4]=SPRITE_PATHS("ncer");

static struct File { char name[48]; u32 length; u8 data[65536]; } files[61];
int host_open(void) {
#ifndef GX_PROTOTYPE
    extern int overlay_open(void);
    if (!overlay_open()) return 0;
#endif
    FILE *f=fopen("title.bin","rb");
    if (!f) return 0;
    u32 count;
    char tag[4];
    int ok=fread(tag,4,1,f)==1 && !memcmp(tag,"G2D5",4) &&
        fread(&count,4,1,f)==1 && count==61 && fread(&frames,4,1,f)==1 && frames>0;
    for (unsigned i=0;ok && i<count;i++) {
        struct File *file=files+i;
        ok=fread(file->name,48,1,f)==1 && !file->name[47] &&
            fread(&file->length,4,1,f)==1 && file->length>0 && file->length<=sizeof file->data &&
            fread(file->data,file->length,1,f)==1;
    }
    fclose(f);
    return ok;
}
void *host_file(const char *path,int align,int flags) {
    (void)align; (void)flags;
    if (path) for (int i=0;i<61;i++) if (!strcmp(files[i].name,path)) {
#ifndef GX_PROTOTYPE
        if (!strcmp(path,"font/12")) path="font/fw_r1212l.bin";
        if (!strcmp(path,"font/14")) path="font/fw_r1414l.bin";
        return func_02006c0c(path,align,flags);
#else
        return files[i].data;
#endif
    }
#ifndef GX_PROTOTYPE
    return func_02006c0c(path,align,flags);
#else
    return NULL;
#endif
}
size_t host_size(const void *p) {
#ifdef GX_PROTOTYPE
    for (int i=0;i<61;i++) if (p==files[i].data) return files[i].length;
    return 0;
#else
    return card_length(p);
#endif
}

void func_02005800(void (*callback)(void)) { vblank=callback; }
void func_020058b4(void) { vblank=NULL; music(0); playing=-1; }
#ifdef GX_PROTOTYPE
void func_0200612c(int *x,int *y) { *x=pad.x; *y=pad.y; }
u32 func_02006164(void) { return pad.touch; }
u32 func_02006194(void) { return pad.touch; }
#endif
int data_02104f3c[4];
// The three DS flash erase calls have no target in the PC save format.
void func_02008ac8(void) {}
void func_0200962c(void) {}
int func_0200924c(int sector) { (void)sector; return 0; }
void Wifi_EnsureUserData(void) {} // wireless profile setup is unavailable
// Persistence is committed only by an explicit PC save, never by starting a new game.
int func_020085e4(void) { if (has_save) restore_slot_data(); return has_save; }
int Sound_SetCaptureEffect(int id) { return id; }
int func_02037b34(void) { return playing; }
int func_020373cc(int id,int b,int c,int d) {
    (void)b;(void)c;(void)d;
#ifndef GX_PROTOTYPE
    // Only the title stream has a host playback backend.
    if (dispatched_overlay()!=18) { playing=id; remaining=0; return 1; }
#endif
    playing=id; remaining=frames; music(1); return 1;
}
int func_02036590(u32 group,int duration) {
    if (group==SOUND_GROUP(0)) {
        remaining=duration;
        if (!duration) { playing=-1; music(0); }
    }
    return 1;
}
int func_02037208(int id,int b,int c,int d) {
#ifndef GX_PROTOTYPE
    card_effect(id);
#endif
    (void)id;(void)b;(void)c;(void)d; return 0;
}

void host_controls(Input input) {
#ifdef GX_PROTOTYPE
    pad=input;
#else
    host_touch(input.touch,input.x,input.y);
#endif
    data_02104bac.pressed=data_02104bac.repeated=input.pressed;
    data_02104bac.held=input.pressed;
}
#ifndef GX_PROTOTYPE
int host_wait_transfer(void) {
    if (dispatched_overlay()!=18 || !card_frame_stalled()) return 0;
    // Scroll registers can latch during a sprite transfer. A pending background
    // is handed to the VBlank callback only once its file read has returned.
    if (!loading_bg && vblank) { vblank(); host_present(); }
    return 1;
}
#endif
void host_begin_frame(Input input) {
    if (!data_021040ac.step) {
        data_02104f3c[3]=has_save?0:-1;
        data_021040ac.version=VERSION_EUROPEAN;
        data_02104f4c.language=3;
    }
#ifndef GX_PROTOTYPE
    if (vblank) vblank();
    if (data_021040ac.step>=2) card_begin_batch();
#endif
    host_controls(input);
    if (remaining>0 && !--remaining) { playing=-1; music(0); }
}
// Direct VRAM updates are scanned out on the next VBlank. No framebuffer
// copies or oracle data are involved. A suspended read has no new input tick.
void host_scanout(void) {
    if (vblank) vblank();
    host_present();
}
void host_end_frame(void) {
#ifdef GX_PROTOTYPE
    if (vblank) vblank();
#else
    if (dispatched_overlay()!=18 && vblank) vblank();
    if (dispatched_overlay()==18) {
        extern int title_pending_bg(void);
        card_finish_frame();
        loading_bg=title_pending_bg();
    }
#endif
    host_present();
    data_021040ac.frame++;
}
int tick(Input input) {
    host_begin_frame(input);
    int done=Ov018_RunTitleScene();
    host_end_frame();
    return done;
}

int host_map_files(int index,SpriteFiles *out) {
    if ((unsigned)index>=5) return 0;
    struct File *set=files+22+4*index;
    *out=(SpriteFiles){set[0].name,set[1].name,set[2].name,set[3].name};
    for (int i=0;i<4;i++) {
        const char *tag[]={"RECN","RNAN","RGCN","RLCN"};
        if (set[i].length<48 || memcmp(set[i].data,tag[i],4)) return 0;
    }
    return 1;
}
int host_event_files(int index,SpriteFiles *out) {
    if ((unsigned)index>=3) return 0;
    struct File *set=files+44+4*index;
    *out=(SpriteFiles){set[0].name,set[1].name,set[2].name,set[3].name};
    for (int i=0;i<4;i++) {
        const char *tag[]={"RECN","RNAN","RGCN","RLCN"};
        if (set[i].length<48 || memcmp(set[i].data,tag[i],4)) return 0;
    }
    return 1;
}
