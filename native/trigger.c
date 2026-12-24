#include "card.h"
#include "host2d.h"
#include <stdio.h>

// These are shared views in the DS linker map. The loader owns the storage.
extern unsigned char data_ov011_021d4000[];
static int failed;
int trigger_missing(const char *fn) {
    if (!failed) fprintf(stderr,"Unported trigger branch %s\n",fn);
    failed=1;
    return 0;
}
#define MISSING(fn) int func_##fn(void) { return trigger_missing(#fn); }
MISSING(0201b82c)
MISSING(0201bbc8)
MISSING(0201bd30)

// Sprite and map redraw hooks, not event criteria. The scrolling BG is independent of these overlays.
extern void native_map_choice(void),native_island_move(void);
static int island_active(void) {
    int view;
    memcpy(&view,data_ov011_021d4000+0x2a0,4);
    return !view;
}
void func_ov011_021cb218(void) {
    native_map_choice();
}
void func_ov011_021cd638(void) {}
void func_ov011_021ccf3c(void) {}
const char data_ov000_021c7328[]="/BSC/CH%02d_%d_%d.bysc";
const char data_ov000_021c7340[]="/BSC/%s";
const char data_ov000_021c7348[]="SYSMSG_ACDM_NO_EVENT.bysc";
extern int func_ov011_021cffe4(void);
extern void func_ov011_021cf640(void),func_ov011_021ca600(void);
extern void func_ov000_021ace4c(unsigned),func_ov000_021aed18(unsigned);
extern void func_ov011_021c9d60(void);
extern void func_02018ecc(int,int *,int *),func_ov011_021cbc08(int,int);
extern void func_ov000_021b3230(unsigned);
int trigger_text(void) {
    unsigned lang=data_02104f4c.language&7;
    if (lang!=3) return trigger_missing("message language");
    /* Ov000_InitScripts on the legacy VM. Its pointer fields are 32-bit
     * handles. Re-entering this overlay reinitializes the full script,
     * including its ambience timer, without touching the preceding work. */
    extern unsigned char vm_ram[0x2100];
    memset(vm_ram+0x4c,0,0x1f8c);
    func_ov000_021b3230(lang);
    struct MessageTable t=data_ov000_021c9d58;
    if (card_length(t.offsets)!=3612*4 || !t.base || t.offsets[3611]!=card_length(t.base))
        return trigger_missing("script messages");
    for (unsigned i=0;i<3611;i++) {
        unsigned a=t.offsets[i],b=t.offsets[i+1];
        if (a>=b || b>t.offsets[3611] || !memchr(t.base+a,0,b-a))
            return trigger_missing("message bounds");
    }
    unsigned done=1u<<19;
    memcpy(vm_ram+0x1fc0,&done,4);
    if (!card_load_game_text()) return trigger_missing("GAME text");
    return 1;
}
int trigger_init(void) {
    int x,y;
    func_02018ecc(0,&x,&y);
    if (x==-1) return trigger_missing("unplaced player");
    // 021cb574 saves the return position before setting the live cursor.
    // 021d0938 reads this pair at +21c in the view, not the cursor at +230.
    int *saved=(int *)(data_ov011_021d4000+0x3c+0x21c);
    saved[0]=x;
    saved[1]=y;
    func_ov011_021cbc08(x,y);
    extern int map_background(int,int);
    // Saved position path of 021cb574 / 021ce190, before the map can be rendered.
    *(int *)(data_ov011_021d4000+0x2a0)=1;
    extern void func_ov011_021cb3b4(int),func_ov011_021ccf8c(void);
    func_ov011_021cb3b4(1);
    if (failed) return 0;
    func_ov011_021ccf8c();
    if (!map_background(x,y)) return trigger_missing("map background");
    func_ov000_021aed18(1);
    func_ov000_021ace4c(1);
    func_ov011_021c9d60();
    func_ov011_021ca600();
    return 1;
}
int trigger_tick(void) {
    extern void func_ov011_021d1d30(void);
    extern int native_island_goal(void);
    extern void native_island_scroll(void);
    if (!island_active() || !native_island_goal()) func_ov011_021d1d30();
    if (failed) return -1;
    native_island_move();
    int done=func_ov011_021cffe4();
    if (failed) return -1;
    func_ov011_021cf640();
    if (!failed && island_active()) native_island_scroll();
    return failed?-1:done;
}

int trigger_failed(void) { return failed; }
