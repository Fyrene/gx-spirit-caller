// Map mode 1, normal (mode 0) selection. Use the shared flag view in
// window.c and keep native sprite and text pointers outside DS storage.
#include "host2d.h"
#include "card.h"
#include "choice_widget.h"
#include <stdio.h>

extern unsigned char data_ov000_021c758c[],vm_ram[],data_ov011_021d4000[];
extern int (*data_ov000_021b68ec[54])(int *);
extern void event_fault(void),choice_tick(void),choice_release(void),choice_buttons_release(void);
extern int func_ov000_021b2208(void);
extern unsigned func_ov000_021b2214(void);
extern void func_ov000_021af338(unsigned);
extern void host_choice_planes(int);
extern CellAnimation *choice_cursor[2];
struct TaskArgs { unsigned index; int first,second; };
extern int func_ov000_021b21b8(struct TaskArgs *);
struct Row { short x,y,w,h; };
struct Table { struct Row header,rows[4]; } data_ov000_021b56b4[3];
static AnimationBank *bank;
static CellBank *cells;
static void *loaded[2];
static int active,room_menu;
void *choice_window(void) { return data_ov000_021c758c+0x38; }

void choice_close(void) {
    if (!active) return;
    choice_release();
    choice_buttons_release();
    func_0201ef3c(bank,choice_cursor,loaded);
    bank=NULL;
    cells=NULL;
    active=room_menu=0;
    host_choice_planes(0);
#ifndef GX_MAP_QUEUE
    func_02005c60(1);
#endif
}
static int acquire_cursor(void) {
    // 021ad084, request 021b567c. Load lazily when the main cursor is needed.
    SpriteFiles files={"map/Menu_Cursor.LZNCER","map/Menu_Cursor.LZNANR",
                       "map/Menu_Cursor.LZNCGR","map/Menu_Cursor.LZNCLR"};
    const u8 *raw=func_02006c0c(files.nanr,4,0);
    if (card_length(raw)<48 || raw[24]!=2 || raw[25]) { event_fault(); return 0; }
    func_0201ef90(&bank,&cells,choice_cursor,0x1c400,0x1a0,1,&files,0,32,loaded);
    if (!choice_cursor[0] || !choice_cursor[1]) { event_fault(); return 0; }
    active=1;
#ifndef GX_MAP_QUEUE
    func_02005bfc(1);
#endif
    host_choice_planes(1);
    func_ov000_021af338(12);
    return 1;
}
#ifdef GX_MAP_QUEUE
extern void func_ov000_021ae394(unsigned,char *,char *,unsigned);
extern int trigger_missing(const char *);
void Ov000_OpenMenu(unsigned size,char *heading,char *choices,unsigned back) {
    if (size>=3 || !heading || !choices || (!active && !acquire_cursor())) {
        trigger_missing("menu size, text or cursor");
        return;
    }
    room_menu=1;
    func_ov000_021ae394(size,heading,choices,back);
}
#endif
static int start_choice(int *args) {
    unsigned mode;
    memcpy(&mode,data_ov011_021d4000+0x2a0,4);
    if (mode!=1 || active || (vm_ram[0x1fd0]&0x30) || (unsigned)args[0]>=3 ||
        args[1]<1 || args[1]>3611 || args[2]<1 || args[2]>3611) {
        fprintf(stderr,"Unsupported choice map=%u mode=%u index=%d\n",mode,(vm_ram[0x1fd0]>>4)&3,args[0]);
        event_fault(); return 0;
    }
    if (!acquire_cursor()) return 0;
    struct TaskArgs cmd={(unsigned)args[0],args[1],args[2]};
    fprintf(stderr,"choice open %d %d\n",cmd.first,cmd.second);
    return func_ov000_021b21b8(&cmd);
}
static int wait_choice(int *args) {
    (void)args;
    if (!active) { event_fault(); return 0; }
    if (!func_ov000_021b2208()) return 0;
    fprintf(stderr,"choice complete %u\n",func_ov000_021b2214());
    choice_close();
    return 1;
}
static int result(int *args) { (void)args; return func_ov000_021b2214(); }
extern int func_ov000_021b1bdc(const int *);
static int stop_map(int *args) { return func_ov000_021b1bdc(args); }
int choice_open(void) {
    FILE *f=fopen("choice.bin","rb");
    if (!f) return 0;
    int ok=fread(data_ov000_021b56b4,sizeof data_ov000_021b56b4,1,f)==1 && fgetc(f)==EOF;
    fclose(f);
    if (!ok) return 0;
    for (int n=0;n<3;n++) for (int i=0;i<n+2;i++) {
        struct Row r=data_ov000_021b56b4[n].rows[i];
        if (r.x || r.w!=256 || r.y<8 || r.y>176 || r.h!=12) return 0;
    }
    data_ov000_021b68ec[9]=start_choice;
    data_ov000_021b68ec[10]=wait_choice;
    data_ov000_021b68ec[11]=result;
    data_ov000_021b68ec[53]=stop_map;
    return 1;
}
/* In the integrated map the scene submits and clears both the actor and
 * choice sprites together. A standalone choice owns its own queue. */
void choice_frame(void) {
    if (!active) return;
#ifndef GX_MAP_QUEUE
    func_02005ca0(1);
#endif
    choice_tick();
    /* Room callers consume the choice via IsMenuDone on the next tick.
     * Keep the selection and phase, release only the owned graphics. */
    if (room_menu && func_ov000_021b2208()) {
        choice_close();
        return;
    }
#ifndef GX_MAP_QUEUE
    func_02005e20(1);
#endif
    unsigned flags;
    memcpy(&flags,data_ov000_021c758c+0x2a4,4);
    if (flags&0x800) {
        unsigned selected=func_ov000_021b2214();
        if (!selected || selected>4) { event_fault(); return; }
        func_ov000_021ae2cc(selected);
        flags&=~0x800u;
        memcpy(data_ov000_021c758c+0x2a4,&flags,4);
    }
}
