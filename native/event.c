#include "card.h"
#include "host2d.h"
#include <stdio.h>
#include <limits.h>

extern int script_load(FILE *),script_pc(void);
extern void func_ov000_021b1ab4(void);
extern int func_ov000_021b244c(unsigned *),func_ov000_021b24a8(void),func_ov000_021b26d8(int *);
static int fault,line_id;
extern unsigned window_scroll[2];
extern void window_init(void **,const u16 *);
extern int func_ov000_021b20ec(void);
extern void func_ov000_021add44(char *,int);

short data_020bef80[4096][2];
static u16 palette[16];

extern int (*data_ov000_021b68ec[54])(int *);
static CellAnimation **cursor;
extern void func_ov000_021ab688(int,int,int),func_ov000_021ab5d8(int,int,int);
extern void func_ov000_021ab4bc(int,int),func_ov000_021ab4ec(int,int);
extern void func_ov000_021ab8f8(void);
void event_fault(void) { fault=1; }
int event_failed(void) { return fault; }
#include "build/event.inc"
#include "portrait.h"

void func_ov000_021b074c(int variant,int number,int partOfDay) {
    char name[48];
#ifdef GX_MAP_QUEUE
    /* PICTURE_ROOM uses the selected OBJECT_ value. All seven variants
     * have time-dependent or plain files in the EUR archive. */
    unsigned last_variant=number==16 ? 6 : 3;
    if ((unsigned)variant>last_variant || (unsigned)partOfDay>2 || (unsigned)number>99 || number==51 || number==64) {
#else
    /* Ov000_WriteBackgroundFilePath checks the time before the variant.
     * Only regular static pictures in the mounted archive are supported. */
    if ((unsigned)variant>1 || (unsigned)partOfDay>2 || (unsigned)number>99 ||
        number==15 || number==51 || number==64) {
#endif
        fprintf(stderr,"Unsupported background variant=%d picture=%d time=%d\n",variant,number,partOfDay);
        fault=1;
        return;
    }
    GraphicsLoadRequest bg;
    func_0201d47c(&bg);
#ifdef GX_MAP_QUEUE
    extern void Ov000_WriteBackgroundPath(int,int,int,int,char *);
    Ov000_WriteBackgroundPath(variant,number,partOfDay,0,name);
    bg.file=func_02006c0c(name,4,0);
#else
    snprintf(name,sizeof name,"BustupBG/b_bg%02d_%c.LZ5bg",number,97+partOfDay);
    bg.file=func_02006c0c(name,4,0);
    if (!bg.file) { snprintf(name,sizeof name,"BustupBG/b_bg%02d.LZ5bg",number); bg.file=func_02006c0c(name,4,0); }
#endif
    bg.layer=LAYER_DB_BG0;
    if (!bg.file || !func_0201e5b8(&bg)) { fprintf(stderr,"Invalid BGDT %s\n",name); fault=1; return; }
#ifdef GX_MAP_QUEUE
    /* Ov000_LoadBackground releases the front file after uploading it. */
    extern void card_release_file(void *);
    card_release_file(bg.file);
#endif
    REG_DB_BG0CNT=0x2696;
    func_ov000_021ab4bc(1,1);
    func_ov000_021ab4ec(1,2);
}
#ifdef GX_MAP_QUEUE
extern int func_ov000_021b2624(int *),wait_story_bg(int *);
#else
int func_ov000_021b2624(int *args) { (void)args; fault=1; return 0; }
#endif


void func_ov000_021acef8(int mode) {
    (void)mode;
    REG_DB_BG2CNT=0x185;
    REG_DB_BG3CNT=0x310;
    if (!host_bg_region(7,host_file("Bustup/MojiWaku_2.LZ5bg",4,0),0,9,15)) fault=1;
}
int func_ov000_021ad3e8(void) { func_ov000_021acef8(0); return 1; }
extern int func_ov000_021b1d10(const int *),func_ov000_021b1d24(void);
static int move_structure(int *args) { return func_ov000_021b1d10(args); }
static int wait_structure(int *args) { (void)args; return func_ov000_021b1d24(); }
static int open_window(int *a) { return func_ov000_021b244c((unsigned *)a); }
static int wait_window(int *a) { (void)a; return func_ov000_021b24a8(); }
static int wait_fade(int *a) { (void)a; return func_ov000_021b2d94(); }
extern int func_ov000_021b28d4(int *),func_ov000_021b296c(void);
extern int func_ov000_021b2984(int *),func_ov000_021b2a00(int *);
static int stop_music(int *a) { (void)a; return func_ov000_021b296c(); }
// Restore r0 forwarded through the DS thunk.
extern unsigned func_02019124(void);
extern int func_02013998(int);
int func_020139c4(void) { return func_02013998(func_02019124()); }
extern int func_ov000_021b1c08(void),func_ov000_021b1cfc(int *);
static int stop_map_music(int *a) { (void)a; return func_ov000_021b1c08(); }
static int draw_text(int *a) {
    if (a[0]<1 || a[0]>3611) { fault=1; return 0; }
    line_id=a[0];
    func_ov000_021add44(func_ov000_021b32f4(line_id),a[1]);
    return 1;
}
static int wait_text(int *a) { (void)a; return func_ov000_021b20ec(); }
char fade_paths[6][64];
extern int func_ov000_021b27f8(int *),func_ov000_021b2820(void),func_ov000_021b1bb0(int *);
static int wait_mask(int *args) { (void)args; return func_ov000_021b2820(); }

int event_open(void) {
    char tag[4];

    FILE *f=fopen("event.bin","rb");
    if (!f) return 0;
#define READ(p) (fread(&(p),1,sizeof(p),f)==sizeof(p))
    int ok=READ(tag) && !memcmp(tag,"EV03",4) && READ(fade_paths) && READ(data_020bef80) && READ(palette) &&
        script_load(f) && fgetc(f)==EOF;
#undef READ
    fclose(f);
    if (!ok) return 0;
    if (!card_open()) return 0;
#ifdef GX_CHOICE
    extern int choice_open(void);
    if (!choice_open()) return 0;
#endif
    data_ov000_021b68ec[1]=draw_text;
    data_ov000_021b68ec[2]=wait_text;
    data_ov000_021b68ec[3]=set_actor;
    data_ov000_021b68ec[4]=set_expression;
    data_ov000_021b68ec[5]=move_actor;
    data_ov000_021b68ec[6]=wait_actor;
    data_ov000_021b68ec[8]=draw_name;
    data_ov000_021b68ec[7]=name_entry;
#ifdef GX_MAP_QUEUE
    extern int next_day_script(int *),room_bottom_script(int *),Ov000_CmdSetFold(int *);
    extern int story_get_flag(int *),story_set_flag(int *);
    data_ov000_021b68ec[38]=story_set_flag;
    data_ov000_021b68ec[39]=story_get_flag;
    data_ov000_021b68ec[14]=next_day_script;
    data_ov000_021b68ec[17]=Ov000_CmdSetFold;
    data_ov000_021b68ec[24]=room_bottom_script;
    data_ov000_021b68ec[21]=func_ov000_021b2624;
    data_ov000_021b68ec[25]=wait_story_bg;
#endif
    data_ov000_021b68ec[22]=func_ov000_021b26d8;
    for (int i=0;i<6;i++) if (fade_paths[i][63] || fade_paths[i][0]!='/') return 0;
    data_ov000_021b68ec[28]=func_ov000_021b27f8;
    data_ov000_021b68ec[29]=wait_mask;
    data_ov000_021b68ec[49]=func_ov000_021b1bb0;
    data_ov000_021b68ec[30]=open_window;
    data_ov000_021b68ec[31]=wait_window;
    data_ov000_021b68ec[32]=func_ov000_021b28d4;
    data_ov000_021b68ec[33]=stop_music;
    data_ov000_021b68ec[34]=func_ov000_021b2984;
    data_ov000_021b68ec[35]=func_ov000_021b2a00;
    data_ov000_021b68ec[40]=func_ov000_021b2b08;
    data_ov000_021b68ec[42]=wait_fade;
    data_ov000_021b68ec[43]=move_structure;
    data_ov000_021b68ec[44]=wait_structure;
    data_ov000_021b68ec[45]=func_ov000_021b1cfc;
    data_ov000_021b68ec[48]=stop_map_music;
    return 1;
}

void event_release(void) {
#ifdef GX_CHOICE
    extern void choice_close(void);
    choice_close();
#endif
    cursor=NULL;
}
int event_step(Input input) {
    if (!cursor) {
        cursor=event_sprites(0,0,0x1c000,0x600);
        if (!cursor || !func_ov000_021b2220()) return -1;
        window_init((void **)cursor,palette);
        func_ov000_021ab4ec(0,1);

    }
    (void)input;
    REG_DB_BG2OFS=window_scroll[0];
    REG_DB_BG3OFS=window_scroll[1];
    host_obj_begin();
    extern void dialogue_present(const u16 *);
    dialogue_present(palette);
    if (name_pending) { dialogue_name(pending_name,palette); name_pending=0; }
    func_ov000_021ab8f8();
    func_ov000_021b1ab4();
    card_finish_frame();
    if (fault) {
        fprintf(stderr,"Unsupported event pc=%d line=%d\n",script_pc(),line_id);
        return -1;
    }
    return 0;
}
// Unsupported animated effects fail explicitly.
void func_ov000_021af720(void) { fault=1; }
void func_ov000_021afadc(int a,int b,int c,int d) { (void)a;(void)b;(void)c;(void)d; fault=1; }
void func_ov000_021afb10(void) { fault=1; }

#ifdef GX_MAP_QUEUE
void event_attach_window(void **icons,const void *words) {
    extern void window_attach(void **,const u16 *,const void *);
    window_attach(icons,palette,words);
    window_scroll[0]=REG_DB_BG2OFS;
    window_scroll[1]=REG_DB_BG3OFS;
}
void event_update_story(void) {
    extern void dialogue_present(const u16 *);
    func_ov000_021b1ab4();
    REG_DB_BG2OFS=window_scroll[0];
    REG_DB_BG3OFS=window_scroll[1];
    dialogue_present(palette);
}
#endif
