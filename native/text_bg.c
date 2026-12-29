// Full 4bpp tile maps with a standard palette. Retain the original
// 0201da1c relocation arithmetic and the SDK's per-layer address lookup.
#include "host2d.h"
#include "card.h"
#include <stdlib.h>
extern void *func_0201d4b4(int),*func_0201d530(int),*func_0201d710(void *);
static void func_0201d910(const u8 *src,int layer,int offset,int n) {
    if (offset<0 || n<0 || offset>2048 || n>2048-offset) abort();
    MIi_CpuCopyFast(src,(u8 *)func_0201d4b4(layer)+offset,n);
}
#include "build/bg_map.inc"

static u32 read32(const u8 *p) { u32 n; memcpy(&n,p,4); return n; }
int host_text_bg(GraphicsLoadRequest *load) {
    const u8 *file=load->file;
    size_t n=card_length(file);
    if (n<28 || memcmp(file+16,"PALT",4) || load->useExtendedPalette ||
        load->useArea || load->keepTiles || load->map || load->x || load->y ||
        load->layer>8 || load->layer==4 || load->width!=32 || load->height!=32) return 0;
    size_t start=16u+(size_t)read32(file+20);
    if (start<28 || start+28>n || start%4 || memcmp(file+start,"BGDT",4)) return 0;
    Data *d=(Data *)(file+start);
    size_t bytes=read32(file+start+24),colors=2u*(size_t)read32(file+24);
    unsigned height=file[start+18];
    if (file[start+8] || d->type!=2 || d->width!=32 || file[start+19] ||
        !height || height>32 || d->size!=64*(int)height || start+28+d->size+bytes>n ||
        load->tileOffset<0 || load->tileOffset%32 || bytes%32 ||
        load->paletteOffset<0 || load->paletteOffset%32 || colors>start-28 ||
        load->unk20<0 || (size_t)load->unk20>colors) return 0;
    // 0201d778 uses the byte override at +0x20, even for a 256-color PALT.
    if (load->unk20) colors=load->unk20;
    if (colors+load->paletteOffset>512 || colors%32) return 0;
    u8 *tiles=func_0201d530(load->layer);
    u8 *map=func_0201d4b4(load->layer);
    u8 *end=host_vram+(load->layer>=5?0xa0000:0x80000);
    if ((size_t)load->tileOffset+bytes>(size_t)(end-tiles) || end-map<2048 ||
        func_0201d710(load->file)!=file+start+28+d->size) return 0;
    Obj obj={.kind=load->layer,.palette=load->paletteOffset,.offset=load->tileOffset,
             .width=32,.height=height,.stride=32};
    memcpy(host_palette+(load->layer>=5?1024:0)+load->paletteOffset,file+28,colors);
    func_0201da1c(&obj,d);
    memcpy(tiles+load->tileOffset,file+start+28+d->size,bytes);
    return 1;
}
