#include "host2d.h"
#include <stdio.h>
#ifdef GX_MAP_QUEUE
#include "../../../build/font_table.inc"
#else
#include "build/font.inc"
#endif

_Static_assert(sizeof(Text)<=sizeof(TextState),"Native text cursor");
_Static_assert(offsetof(TextState,x)==8 && _Alignof(TextState)>=_Alignof(Text),"Text ABI");
TextState data_02102c90;
extern void func_02001ef4(void *,unsigned,unsigned);
int func_0202adf8(int *store) { memset(store,0,15*sizeof(int)); return 1; }
void func_02001a34(int fonts) {
#ifdef GX_MAP_QUEUE
    if (fonts&2) data_02102c7c.widths[2]=host_file("font/fw_r1010l.bin",4,0);
#endif
    if (fonts&4) data_02102c7c.widths[4]=host_file("font/12",4,0);
    if (fonts&8) data_02102c7c.widths[6]=host_file("font/14",4,0);
}
#ifdef GX_PROTOTYPE
char *func_0202c0c0(int id) {
    if (id==41) return art.labels[2];
    char key[24];
    snprintf(key,sizeof key,"text/%d",id);
    return host_file(key,4,0);
}
#endif
static void func_02003b14(Text *t,int c,uintptr_t out,int x,int y,int size) {
    (void)t;(void)c;(void)out;(void)x;(void)y;(void)size;
}
void func_02003ac0(Text *t,int c,uintptr_t out,int x,int y,int size) {
    u8 *font=data_02102c7c.widths[size-8];
    if (font && x>=0 && y>=0)
        Text_BlitGlyph4bpp((uintptr_t)(font+128+c*size*size/2),x,y,size,t->width,(Tile *)out,size/2);
}
static void Text_DrawOutlineGlyph(Text *t,int c,uintptr_t out,int x,int y,int size) {
    u8 *font=data_02102c7c.widths[size-8];
    if (font && x>=0 && y>=0)
        Text_BlitOutlineMask((uintptr_t)(font+128+c*size*size/2),x,y,size,t->width,(Tile *)out,size/2);
}
#include "build/text.inc"

#ifndef GX_PROTOTYPE
// Original text cursor layout through +0x28. The three trailing pointers are native.
extern const u16 gTextNibblePixels[16];
#include "build/mono.inc"
static void Text_DrawOwnGlyph(Text *t,int code,uintptr_t out,int x,int y,int size) {
    if ((unsigned)code>=256 || size!=12 || x<0 || y<0 || (unsigned)y+12>8*t->height || (unsigned)x+8>8*t->width) return;
    Text_BlitOwnGlyph((uintptr_t)art.font[code],x,y,size,t->width,(Tile *)out,1);
}
#include "build/printer.inc"
static Tile glyphs[0x1880/32];
void *dialogue_buffer(void) { return glyphs; }
void dialogue_clear(void) {
    memset(glyphs,0,sizeof glyphs);
}
void dialogue_present(const u16 *ink) {
    host_text_plane(8,1,18,28,6,(const u8 *)glyphs,ink);
}
void dialogue_render(void *cursor) {
    Text *t=cursor;
    func_02001a34(4);
    func_02005298(t,t->end,(uintptr_t)glyphs,5,t->y,12);
}
static void Text_DrawOwnOutlineGlyph(Text *,int,uintptr_t,int,int,int);
#include "build/outline.inc"
static void Text_DrawOwnOutlineGlyph(Text *t,int code,uintptr_t out,int x,int y,int size) {
    if ((unsigned)code>=256 || size!=12 || x<0 || y<0 || (unsigned)y+12>8*t->height || (unsigned)x+8>8*t->width) return;
    Text_BlitOwnOutline((uintptr_t)art.font[code],x,y,size,t->width,(Tile *)out,1);
}
void dialogue_name(char *name,const u16 *palette) {
    Tile tiles[12*3+2]={0};
    Text text={.width=12,.height=3,.mode=255,.color=9,.shadow=8};
    if (name) func_02005374(&text,name,(uintptr_t)tiles,2,4,12);
    host_text_plane(8,1,15,12,3,(const u8 *)tiles,palette);
}
#endif

void func_02001ba4(void) {
    memset(data_02102c7c.widths,0,sizeof data_02102c7c.widths);
}
#ifndef GX_PROTOTYPE
#include "card.h"
#include <stdlib.h>
// 02001ba4 releases font group 2. Reopening the same font after teardown
// incurs a new NitroFS read even when the decoded buffer is still pinned.
typedef struct { const char *a,*b; } FontPair;
static const FontPair font_files[9]={[2]={"fw_r1212l","fw_r1212a"},[3]={"fw_r1414l","fw_r1414a"}};
static void *font_read(const char *path) {
    if (!card_reload(path)) {
        fprintf(stderr,"Unavailable font %s\n",path);
        abort();
    }
    return func_02006c0c(path,4,2);
}
#include "nitro/os_format.h"
static int read_font_into(const char *path,char *dest,int remaining) {
    void *src=font_read(path);
    size_t bytes=card_length(src);
    if (!bytes || remaining<0 || ((bytes+3)&~(size_t)3)>(size_t)remaining) abort();
    memcpy(dest,src,bytes);
    return (int)bytes;
}
#include "build/font_load.inc"
#ifdef GX_MAP_QUEUE
#include "../../../build/font_requests.inc"
#ifdef GX_PLACEMENT_TEST
size_t native_font_bytes(unsigned slot) {
    if (slot>=18) abort();
    return data_02102c7c.widths[slot] ? card_length(data_02102c7c.widths[slot]) : 0;
}
#endif
#endif
#endif
