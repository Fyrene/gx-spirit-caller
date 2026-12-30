#ifdef GX_DIRECT
#include "pc/bg_banks.h"
_Alignas(16) unsigned char host_fg_bg[0x8000];
#endif
/* Storage and bounded transfers shared by the two SDK ABIs. Include once per binary. */
// Win64 Clang uses aligned vector loads on these external arrays.
_Alignas(16) unsigned char host_io[0x2000],host_palette[0x800],host_vram[0xa4000],host_oam[2048];
_Alignas(16) unsigned char host_obj_tiles[2][0x40000];
_Alignas(16) unsigned char extended_obj[2][8192];
_Alignas(16) unsigned char host_tex_palette[0x10000];
#define sprites host_obj_tiles

static void *range(unsigned char *buf,size_t cap,size_t offset,size_t n) {
    if (offset>cap || n>cap-offset) abort();
    return buf+offset;
}
#ifdef GX_DIRECT
#include "pc/resources.h"
#endif
static void *resolve(const void *ptr,size_t n) {
    uintptr_t address=(uintptr_t)ptr;
    if (address>UINT32_MAX) return (void *)ptr;
#ifdef GX_DIRECT
    if (address>=0x04000000 && address<0x08000000 && duel_owns_transfer(ptr,n))
        return (void *)ptr;
#endif
#define REGION(a,b) if (address>=(a) && address-(a)<sizeof(b)) return range(b,sizeof(b),address-(a),n)
    REGION(0x04000000,host_io);
    REGION(0x05000000,host_palette);
    REGION(0x06800000,host_vram);
    REGION(0x07000000,host_oam);
    REGION(0x06400000,sprites[0]);
    REGION(0x06600000,sprites[1]);
#undef REGION
#ifdef GX_DIRECT
    if (pc_c_background() && address>=0x06000000 && address<0x06080000)
        return range(pc_bg_base(0), pc_bg_length(0), address-0x06000000, n);
#endif
    if (address>=0x06000000 && address<0x06080000) return range(host_vram,0x80000,address-0x06000000,n);
    if (address>=0x06200000 && address<0x06220000) return range(host_vram+0x80000,0x20000,address-0x06200000,n);
    if (address>=0x04000000 && address<0x08000000) abort();
    return (void *)ptr;
}
static void *transfer_MI_CpuFill8(void *dst,int value,size_t bytes) {
    return memset(resolve(dst,bytes),value,bytes);
}
static void transfer_MIi_CpuClearFast(uint32_t value,void *dst,size_t bytes) {
    unsigned char *out=resolve(dst,bytes);
    if (bytes%4) abort();
    // OBJ and extended palettes are separate views of the same banks.
    // A full LCDC reset must also discard tiles retained by the last scene.
    if (out==host_vram && bytes==sizeof host_vram && !value) {
        memset(host_obj_tiles,0,sizeof host_obj_tiles);
        memset(extended_obj,0,sizeof extended_obj);
        memset(host_tex_palette,0,sizeof host_tex_palette);
#ifdef GX_DIRECT
        memset(host_fg_bg,0,sizeof host_fg_bg);
        extern unsigned char host_sub_bg_ext[0x8000];
        memset(host_sub_bg_ext,0,0x8000);
        extern unsigned char host_main_bg_ext[2][0x8000];
        memset(host_main_bg_ext,0,sizeof host_main_bg_ext);
#endif
    }
    for (size_t i=0;i<bytes;i+=4) memcpy(out+i,&value,4);
}
static void transfer_MIi_CpuClear16(uint16_t value,void *dst,size_t bytes) {
    unsigned char *out=resolve(dst,bytes);
    if (bytes%2) abort();
    for (size_t i=0;i<bytes;i+=2) memcpy(out+i,&value,2);
}
static void transfer_MIi_CpuCopyFast(const void *src,void *dst,size_t n) {
    memmove(resolve(dst,n),resolve(src,n),n);
}
