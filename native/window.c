// Windows and input share one native text cursor. Keep the small DS flag view
// synchronized at the command and frame boundaries for the original accessors.
#include <stddef.h>
#include <stdint.h>
#include <string.h>
_Alignas(8) unsigned char data_ov000_021c758c[0x2b8];
unsigned window_scroll[2];
#include "nitro/mi.h"
extern void NNS_G2dTickCellAnimation(void *,int);
void window_publish(void);
#include "build/window.inc"
_Static_assert(offsetof(State,sub)==0x1b0 && offsetof(State,flags)==0x26c &&
               offsetof(State,control)==0x270 && sizeof(Obj)==64,"native window layout");
#define window gOv000_Story_Window
extern void host_obj_cell(void *,int,int,int,int,int,int);
extern void dialogue_render(void *);
extern void dialogue_name(char *,const uint16_t *);
extern void dialogue_clear(void);
extern void *dialogue_buffer(void);
extern int func_ov000_021ad464(int);
static const uint16_t *ink;
static void publish(void) {
    memcpy(data_ov000_021c758c+0x2a4,&window.flags,12);
}
void window_init(void **cursor,const uint16_t *palette) {
    memcpy(window.objects,cursor,sizeof window.objects);
    ink=palette;
}
void func_ov000_021ae95c(void) {
#ifdef GX_CHOICE
    extern void choice_frame(void);
    choice_frame();
#endif
    // Import changes made by window commands before publishing dialogue state.
    memcpy(&window.flags,data_ov000_021c758c+0x2a4,12);
}
void window_publish(void) { publish(); }
void func_ov000_021af420(void) {
    func_ov000_021ae95c();
    window.flags.phase=4;
    window.display.enable=0;
    dialogue_clear();
    dialogue_name(NULL,ink);
    publish();
}
void *func_0201eaa0(int bank,void *anim,void *xy,int a,int b,int c,int d,int e,int tile,int pal,int f,int g) {
    (void)bank;(void)a;(void)b;(void)c;(void)d;(void)e;(void)f;(void)g;
    int *pos=xy;
    host_obj_cell(anim,pos[0],pos[1],tile,pal,d,e);
    return anim;
}
static void print_char(Obj *obj,signed char *data,int unused,unsigned x,int y,unsigned size) {
    (void)data;(void)unused;(void)x;(void)y;(void)size;
    dialogue_render(obj);
}
void func_ov000_021add44(char *message,int flag) {
    dialogue_clear();
    window.sub=(Obj){.f0=28,.f4=6,.f8=5,.fc=1,.size=5,.other=1,.mode=12,
        .delay=flag?5:0,.data=(signed char *)message,.buffer=dialogue_buffer(),.callback=print_char,
        .f24=(1<<16)|(15<<17)|(5<<21)};
    ((int *)&window.sub)[5]=14;
    window.control.b.bit11=!!flag;
    publish();
}

#ifdef GX_MAP_QUEUE
/* Share only the three packed control words and icon addresses. The
 * native Story owns the sprite banks, the typing engine owns Obj. */
void window_attach(void **icons,const uint16_t *palette,const void *words) {
    memset(&window,0,sizeof window);
    window_init(icons,palette);
    memcpy(&window.flags,words,12);
    dialogue_clear();
    publish();
}
void window_finger(unsigned shown) {
    window.control.b.bit10=shown;
    memcpy(data_ov000_021c758c+0x2a8,&window.control,4);
}
#endif

#ifdef GX_MAP_QUEUE
/* Ov000_DropRestOfText uses the cursor owned by the native text renderer. */
void Ov000_DropRestOfText(void) { window.sub.remaining=0; }
#endif
