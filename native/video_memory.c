// Shared video buffers. BG/OBJ offsets describe the native text-mode layout,
// not a general implementation of DS bank remapping or extended palettes.
#include "nitro/g2.h"
#include "nitro/gx_load.h"
#include "nitro/mi.h"
#include <stdlib.h>
#include <string.h>

// Win64 Clang uses aligned vector loads on these external arrays.
_Alignas(16) unsigned char host_io[0x2000],host_palette[0x800],host_vram[0xa4000],host_oam[2048];
_Alignas(16) unsigned char host_obj_tiles[2][0x40000];
_Alignas(16) unsigned char extended_obj[2][8192];
#define sprites host_obj_tiles

static void *range(unsigned char *buf,size_t cap,size_t offset,size_t n) {
    if (offset>cap || n>cap-offset) abort();
    return buf+offset;
}
static void *resolve(const void *ptr,size_t n) {
    uintptr_t address=(uintptr_t)ptr;
    if (address>UINT32_MAX) return (void *)ptr;
#define REGION(a,b) if (address>=(a) && address-(a)<sizeof(b)) return range(b,sizeof(b),address-(a),n)
    REGION(0x04000000,host_io);
    REGION(0x05000000,host_palette);
    REGION(0x06800000,host_vram);
    REGION(0x07000000,host_oam);
    REGION(0x06400000,sprites[0]);
    REGION(0x06600000,sprites[1]);
#undef REGION
    if (address>=0x06000000 && address<0x06080000) return range(host_vram,0x80000,address-0x06000000,n);
    if (address>=0x06200000 && address<0x06220000) return range(host_vram+0x80000,0x20000,address-0x06200000,n);
    if (address>=0x04000000 && address<0x08000000) abort();
    return (void *)ptr;
}
void *MI_CpuFill8(void *dst,int value,int bytes) {
    if (bytes<0) abort();
    return memset(resolve(dst,bytes),value,bytes);
}
void MIi_CpuClearFast(uint32_t value,void *dst,size_t bytes) {
    unsigned char *out=resolve(dst,bytes);
    if (bytes%4) abort();
    // OBJ and extended palettes are separate views of the same banks.
    // A full LCDC reset must also discard tiles retained by the last scene.
    if (out==host_vram && bytes==sizeof host_vram && !value) {
        memset(host_obj_tiles,0,sizeof host_obj_tiles);
        memset(extended_obj,0,sizeof extended_obj);
    }
    for (size_t i=0;i<bytes;i+=4) memcpy(out+i,&value,4);
}
void MIi_CpuClear16(uint16_t value,void *dst,size_t bytes) {
    unsigned char *out=resolve(dst,bytes);
    if (bytes%2) abort();
    for (size_t i=0;i<bytes;i+=2) memcpy(out+i,&value,2);
}
void MIi_CpuCopyFast(const void *src,void *dst,size_t n) {
    memmove(resolve(dst,n),resolve(src,n),n);
}
void GXS_LoadBGPltt(const void *src,unsigned offset,unsigned n) {
    MIi_CpuCopyFast(src,range(host_palette+0x400,512,offset,n),n);
}
void GX_LoadOBJ(const void *src,unsigned offset,unsigned n) {
    MIi_CpuCopyFast(src,range(sprites[0],sizeof sprites[0],offset,n),n);
}
void GXS_LoadOBJ(const void *src,unsigned offset,unsigned n) {
    MIi_CpuCopyFast(src,range(sprites[1],0x20000,offset,n),n);
}
static void *background(int sub,unsigned layer,int tiles) {
    uint16_t ctrl;
    uint32_t display;
    unsigned char *io=host_io+0x1000*sub;
    memcpy(&ctrl,io+8+2*layer,2);
    memcpy(&display,io,4);
    size_t base=sub?0x80000:((display>>(tiles?24:27))&7)*0x10000;
    size_t offset=tiles?((ctrl>>2)&15)*0x4000:((ctrl>>8)&31)*0x800;
    if (sub) return range(host_vram+base,0x20000,offset,1);
    return range(host_vram,0x80000,base+offset,1);
}
unsigned short *G2S_GetBG0ScrPtr(void) { return background(1,0,0); }
unsigned short *G2S_GetBG1ScrPtr(void) { return background(1,1,0); }
unsigned short *G2S_GetBG2ScrPtr(void) { return background(1,2,0); }
unsigned short *G2S_GetBG3ScrPtr(void) { return background(1,3,0); }
void *G2S_GetBG2CharPtr(void) { return background(1,2,1); }
unsigned short *G2_GetBG2ScrPtr(void) { return background(0,2,0); }
unsigned short *G2_GetBG3ScrPtr(void) { return background(0,3,0); }
void *G2_GetBG2CharPtr(void) { return background(0,2,1); }
void G2x_SetBlendAlpha_(volatile void *reg,int src,int dst,int a,int b) {
    unsigned char *p=resolve((const void *)reg,4);
    if (p!=host_io+0x50 && p!=host_io+0x1050) abort();
    uint16_t ctrl=64|(src&63)|((dst&63)<<8),coeff=(a&31)|((b&31)<<8);
    memcpy(p,&ctrl,2);
    memcpy(p+2,&coeff,2);
}

#include "nitro/gx.h"
void *Vram_GetBankBaseCD(void) { return background(1,0,1); }
void *Vram_GetBankBaseE(void) { return background(1,1,1); }
void *G2S_GetBG3CharPtr(void) { return background(1,3,1); }

// Track the bank selections used by the 2D profiles. BG and OBJ pixels
// remain separate allocations. Live reinterpretation of banks is pending.
static unsigned char *control(unsigned bank) {
    return host_io+0x240+bank+(bank>=7);
}
static void banks(unsigned mask,unsigned allowed,unsigned mode,int sequential) {
    if (mask&~allowed) abort();
    unsigned index=0;
    for (unsigned i=0;i<9;i++) if (mask&(1u<<i)) {
        unsigned offset=sequential?index++:0;
        if (offset>=4) abort();
        *control(i)=0x80|mode|(offset<<3);
    }
}
void GX_SetBankForLCDC(int n) { banks(n,511,0,0); }
void GX_SetBankForBG(int n) { banks(n,127,1,1); }
void GX_SetBankForBGExtPltt(int n) { banks(n,112,4,1); }
void GX_SetBankForOBJ(int n) { banks(n,115,2,1); }
void GX_SetBankForOBJExtPltt(int n) { banks(n,96,5,0); }
void GX_SetBankForSubBG(int n) { banks(n&4,4,4,0); banks(n&~4,384,1,0); }
void GX_SetBankForSubBGExtPltt(int n) { banks(n,128,2,0); }
void GX_SetBankForSubOBJ(int n) { banks(n&8,8,4,0); banks(n&~8,256,2,0); }
void GX_SetBankForSubOBJExtPltt(int n) { banks(n,256,3,0); }
void GX_SetBankForTex(int n) { banks(n,15,3,1); }
void GX_SetBankForTexPltt(int n) { banks(n,112,3,1); }
static void display_bits(int sub,unsigned mask,unsigned bits) {
    uint32_t control;
    unsigned char *io=host_io+sub*4096;
    memcpy(&control,io,4);
    control=(control&~mask)|(bits&mask);
    memcpy(io,&control,4);
}
void GX_SetGraphicsMode(unsigned display,unsigned bg,unsigned bg0) {
    display_bits(0,0xf000f,(display<<16)|(bg0<<3)|bg);
}
void GXS_SetGraphicsMode(unsigned bg) { display_bits(1,7,bg); }
void GX_DispOn(void) { display_bits(0,0x30000,0x10000); }
void GXx_SetMasterBrightness_(volatile unsigned short *reg,int n) {
    if (n<-16 || n>16) abort();
    volatile unsigned short *out=resolve((const void *)reg,2);
    *out=n<0 ? 0x8000|-n : n>0 ? 0x4000|n : 0;
}

static unsigned loading_obj;
void GX_BeginLoadOBJExtPltt(void) {
    if (loading_obj) abort();
    for (int i=5;i<=6;i++) if ((*control(i)&0x87)==0x85) loading_obj|=1u<<i;
    if (!loading_obj) abort();
    GX_SetBankForLCDC(loading_obj);
}
void GX_LoadOBJExtPltt(const void *src,unsigned offset,unsigned n) {
    if (!loading_obj) abort();
    MIi_CpuCopyFast(src,range(extended_obj[0],sizeof extended_obj[0],offset,n),n);
}
void func_0208f38c(void) {
    if (!loading_obj) abort();
    GX_SetBankForOBJExtPltt(loading_obj);
    loading_obj=0;
}

// Resolve the two MMIO destinations before invoking Nitro's original routine.
#define func_0208e2f4 nitro_brightness
#include "../libs/nitro/func_0208e2f4.legacy.c"
#undef func_0208e2f4
void func_0208e2f4(volatile u16 *reg,int planes,int level) {
    unsigned char *p=resolve((const void *)reg,6);
    if (p!=host_io+0x50 && p!=host_io+0x1050) abort();
    nitro_brightness((u16 *)p,planes,level);
}
unsigned short *(G2_GetBG0ScrPtr)(void) { return background(0,0,0); }
unsigned short *G2_GetBG1ScrPtr(void) { return background(0,1,0); }
void *(G2_GetBG0CharPtr)(void) { return background(0,0,1); }
void *G2_GetBG1CharPtr(void) { return background(0,1,1); }
void *G2_GetBG3CharPtr(void) { return background(0,3,1); }

// Sub BG0 character transfer (0201de34 and the overlay 2 icon strips).
void func_0208f920(void *source,int offset,unsigned bytes) {
    unsigned char *base=Vram_GetBankBaseCD();
    size_t available=0x20000-(size_t)(base-(host_vram+0x80000));
    MIi_CpuCopyFast(source,range(base,available,(size_t)offset,bytes),bytes);
}
