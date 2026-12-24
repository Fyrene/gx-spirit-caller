// Shared video buffers. BG/OBJ offsets describe the native text-mode layout,
// not a general implementation of DS bank remapping or extended palettes.
#include "nitro/g2.h"
#include "nitro/gx_load.h"
#include "nitro/mi.h"
#include <stdlib.h>
#include <string.h>

#include "video_transfer.h"
void *MI_CpuFill8(void *dst,int value,int bytes) {
    if (bytes<0) abort();
    return transfer_MI_CpuFill8(dst,value,bytes);
}
void MIi_CpuClearFast(uint32_t value,void *dst,size_t bytes) {
    transfer_MIi_CpuClearFast(value,dst,bytes);
}
void MIi_CpuClear16(uint16_t value,void *dst,size_t bytes) {
    transfer_MIi_CpuClear16(value,dst,bytes);
}
void MIi_CpuCopyFast(const void *src,void *dst,size_t n) {
    transfer_MIi_CpuCopyFast(src,dst,n);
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

void GX_LoadBGPltt(const void *src,unsigned offset,unsigned n) {
    MIi_CpuCopyFast(src,range(host_palette,512,offset,n),n);
}

/* Sub-engine extended BG palettes use bank H. Keep the same ownership
 * transition as the OBJ upload above. Writes are synchronous. */
_Alignas(16) unsigned char host_sub_bg_ext[0x8000];
static int loading_sub_bg;
void func_0208f368(void) {
    if (loading_sub_bg || (*control(7)&0x87)!=0x82) abort();
    loading_sub_bg=128;
    GX_SetBankForLCDC(loading_sub_bg);
}
void GXS_LoadBGExtPltt(const void *src,unsigned offset,unsigned bytes) {
    if (!loading_sub_bg) abort();
    MIi_CpuCopyFast(src,range(host_sub_bg_ext,sizeof host_sub_bg_ext,offset,bytes),bytes);
}
void func_0208f2a8(void) {
    if (!loading_sub_bg) abort();
    GX_SetBankForSubBGExtPltt(loading_sub_bg);
    loading_sub_bg=0;
}

/* GX_DisableBankForLCDC returns the previous LCDC mask. */
int func_0208cc90(void) {
    unsigned result=0;
    for(unsigned i=0;i<9;i++) if (*control(i)==0x80) {
        result|=1u<<i;
        *control(i)=0;
    }
    return result;
}

#ifdef GX_MAP_QUEUE
/* Overlay 2 uses contiguous A+B texture memory and E palette memory.
 * Switch only the selected banks, preserving the other engine's mappings. */
static unsigned tex_mask,tex_pal_mask;
void GX_BeginLoadTex(void) {
    if (tex_mask || *control(0)!=0x83 || *control(1)!=0x8b) abort();
    GX_SetBankForLCDC(tex_mask=3);
}
void GX_LoadTex(const void *src,unsigned offset,unsigned size) {
    if (!tex_mask) abort();
    MIi_CpuCopyFast(src,range(host_vram,0x40000,offset,size),size);
}
void GX_EndLoadTex(void) {
    if (!tex_mask) abort();
    GX_SetBankForTex(tex_mask);
    tex_mask=0;
}
void GX_BeginLoadTexPltt(void) {
    if (tex_pal_mask || *control(4)!=0x83) abort();
    GX_SetBankForLCDC(tex_pal_mask=16);
}
void GX_LoadTexPltt(const void *src,unsigned offset,unsigned size) {
    if (!tex_pal_mask) abort();
    MIi_CpuCopyFast(src,range(host_tex_palette,sizeof host_tex_palette,offset,size),size);
}
void GX_EndLoadTexPltt(void) {
    if (!tex_pal_mask) abort();
    GX_SetBankForTexPltt(tex_pal_mask);
    tex_pal_mask=0;
}
#endif

#ifdef GX_MAP_QUEUE
/* resetBankForX_ for the two main engine owners. VRAMCNT retains the
 * selected bank and mode even when the layer itself is hidden. */
static int release_main_banks(unsigned allowed,unsigned mode) {
    unsigned mask=0;
    for (unsigned i=0;i<7;i++) {
        if ((allowed&(1u<<i)) && (*control(i)&0x87)==(0x80|mode))
            mask|=1u<<i;
    }
    GX_SetBankForLCDC(mask);
    return mask;
}
int func_0208cf58(void) { return release_main_banks(127,1); }
int func_0208cf44(void) { return release_main_banks(115,2); }
#endif
