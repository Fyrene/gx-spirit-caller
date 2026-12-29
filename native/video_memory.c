// Shared video buffers. BG/OBJ offsets describe the native text-mode layout,
// not a general implementation of DS bank remapping or extended palettes.
#include "nitro/g2.h"
#include "nitro/gx_load.h"
#include "nitro/mi.h"
#include <stdlib.h>
#include <string.h>

#include "video_transfer.h"
#ifdef GX_DIRECT
#include "pc/bg_banks.h"
#endif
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
    /* Extended bitmap screens use 16 KiB blocks independently of the
       text screen base. Large BG2 has a fixed main-engine address. */
    unsigned mode=display&7;
    int bitmap=(ctrl&0x80) && (layer==2 ? mode>=5 : layer==3 && mode>=3);
    if (tiles) {
        if (bitmap || (layer==3 && mode>=6)) return NULL;
    } else if (layer>=2 && mode>=6) {
        if (sub || layer!=2 || mode!=6) return NULL;
        base=offset=0;
    } else if (bitmap) {
        base=sub?0x80000:0;
        offset=((ctrl>>8)&31)*0x4000;
    }
    if (sub) return range(host_vram+base,0x20000,offset,1);
#ifdef GX_DIRECT
    if (pc_fg_background() || pc_c_background())
        return range(pc_bg_base(0), pc_bg_length(0), base+offset, 1);
#endif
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

#include "video_banks.h"
static void display_bits(int sub,unsigned mask,unsigned bits) {
    uint32_t control;
    unsigned char *io=host_io+sub*4096;
    memcpy(&control,io,4);
    control=(control&~mask)|(bits&mask);
    memcpy(io,&control,4);
}
/* EUR 02102498 starts enabled. Selecting mode zero blanks the
 * display until DispOn applies the most recently requested mode. */
static uint16_t requested_mode;
static int display_enabled=1;
void GX_SetGraphicsMode(unsigned display,unsigned bg,unsigned bg0) {
    requested_mode=(uint16_t)display;
    if (!display_enabled) display=0;
    display_bits(0,0xf000f,(display<<16)|(bg0<<3)|bg);
    if (!requested_mode) display_enabled=0;
}
void GXS_SetGraphicsMode(unsigned bg) { display_bits(1,7,bg); }
void GX_DispOn(void) {
    display_enabled=1;
    if (requested_mode) {
        display_bits(0,0x30000,(unsigned)requested_mode<<16);
        host_io[2]|=(requested_mode&12);
    } else {
        host_io[2]|=1;
    }
}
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
    host_io[3]&=~128u;
    GX_SetBankForLCDC(loading_obj);
}
void GX_LoadOBJExtPltt(const void *src,unsigned offset,unsigned n) {
    if (!loading_obj) abort();
    MIi_CpuCopyFast(src,range(extended_obj[0],sizeof extended_obj[0],offset,n),n);
}
void Vram_EndSpritePaletteLoad(void) {
    if (!loading_obj) abort();
    GX_SetBankForOBJExtPltt(loading_obj);
    loading_obj=0;
}

// Resolve the two MMIO destinations before invoking Nitro's original routine.
#define G2x_SetPlaneBrightness nitro_brightness
#include "../libs/nitro/G2x_SetPlaneBrightness.legacy.c"
#undef G2x_SetPlaneBrightness
void G2x_SetPlaneBrightness(volatile u16 *reg,int planes,int level) {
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
void Vram_LoadSubBg0Tiles(void *source,int offset,unsigned bytes) {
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
void Vram_BeginSubBgPaletteLoad(void) {
    if (loading_sub_bg || (*control(7)&0x87)!=0x82) abort();
    loading_sub_bg=128;
    host_io[0x1003]&=~64u;
    GX_SetBankForLCDC(loading_sub_bg);
}
void GXS_LoadBGExtPltt(const void *src,unsigned offset,unsigned bytes) {
    if (!loading_sub_bg) abort();
    MIi_CpuCopyFast(src,range(host_sub_bg_ext,sizeof host_sub_bg_ext,offset,bytes),bytes);
}
void Vram_EndSubBgPaletteLoad(void) {
    if (!loading_sub_bg) abort();
    GX_SetBankForSubBGExtPltt(loading_sub_bg);
    loading_sub_bg=0;
}

/* GX_DisableBankForLCDC returns the previous LCDC mask. */
int GX_DisableBankForLCDC(void) {
    unsigned result=0;
    for(unsigned i=0;i<9;i++) if (*control(i)==0x80) {
        result|=1u<<i;
        *control(i)=0;
    }
    return result;
}

#if defined(GX_MAP_QUEUE) || defined(GX_DIRECT)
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
int Vram_ResetBgBanks(void) { return release_main_banks(127,1); }
int Vram_ResetObjBanks(void) { return release_main_banks(115,2); }
#endif

#ifdef GX_DIRECT
/* Screen_Reset releases all graphics bank owners to LCDC. Preserve
 * disabled banks and the separate ARM7 mapping of C/D. */
void Screen_Reset(void) {
    unsigned released = 0;
    for (unsigned i=0;i<9;i++) {
        unsigned mode = *control(i) & 0x87;
        if (mode > 0x80 && !((i==2 || i==3) && mode==0x82))
            released |= 1u<<i;
    }
    GX_SetBankForLCDC(released);
    display_bits(0,0xc0000000u,0);
    display_bits(1,0xc0000000u,0);
    GX_SetGraphicsMode(1,0,0);
    GXS_SetGraphicsMode(0);
    memset(host_io+0x10,0,16);
    memset(host_io+0x1010,0,16);
}
void pc_reset_camera_banks(void) {
    Screen_Reset();
    GX_SetBankForLCDC(0x1ff);
    MIi_CpuClearFast(0,host_vram,sizeof host_vram);
    GX_DisableBankForLCDC();
    GX_SetBankForBG(0x60);
    GX_SetBankForTex(3);
    GX_SetBankForTexPltt(0x10);
    GX_SetBankForSubBG(4);
    GX_SetBankForSubOBJ(8);
    GX_SetBankForSubBGExtPltt(0x80);
    GX_SetBankForSubOBJExtPltt(0x100);
    GX_SetGraphicsMode(1,0,1);
    GXS_SetGraphicsMode(0);
}
#endif

#ifdef GX_DIRECT
/* E or F+G back the main extended palette. Neither overlaps sub BG
 * bank C, whose logical view already occupies host_vram[0x80000..]. */
_Alignas(16) unsigned char host_main_bg_ext[2][0x8000];
static unsigned loading_bg;
unsigned Vram_GetBgExtPaletteBanks(void) {
    unsigned mask=0;
    for(unsigned i=4;i<=6;i++)
        if ((*control(i)&0x87)==0x84) mask|=1u<<i;
    return mask;
}
void GX_BeginLoadBGExtPltt(void) {
    if (loading_bg) abort();
    loading_bg=Vram_GetBgExtPaletteBanks();
    if (!loading_bg) abort();
    host_io[3]&=~64u;
    GX_SetBankForLCDC(loading_bg);
}
void GX_LoadBGExtPltt(const void *src,unsigned offset,unsigned bytes) {
    if (!loading_bg) abort();
    unsigned char *base=host_main_bg_ext[loading_bg!=16];
    unsigned first=loading_bg==64?0x4000:0;
    unsigned length=(loading_bg==32 || loading_bg==64)?0x4000:0x8000;
    MIi_CpuCopyFast(src,range(base+first,length,offset-first,bytes),bytes);
}
void GX_EndLoadBGExtPltt(void) {
    if (!loading_bg) abort();
    GX_SetBankForBGExtPltt(loading_bg);
    loading_bg=0;
}
#endif

#ifdef GX_DIRECT
unsigned char *pc_main_bg_slot(unsigned slot) {
    unsigned mask=Vram_GetBgExtPaletteBanks();
    if(slot>=4 || (mask!=16 && !(mask&(slot<2?32u:64u)))) abort();
    return host_main_bg_ext[mask!=16]+slot*8192;
}
#endif

#ifdef GX_DIRECT
void GX_LoadOBJPltt(const void *src,unsigned offset,unsigned bytes) {
    MIi_CpuCopyFast(src,range(host_palette+0x200,512,offset,bytes),bytes);
}
void GXS_LoadOBJPltt(const void *src,unsigned offset,unsigned bytes) {
    MIi_CpuCopyFast(src,range(host_palette+0x600,512,offset,bytes),bytes);
}
static int loading_sub_obj;
void Vram_BeginSubSpritePaletteLoad(void) {
    if (loading_sub_obj || (*control(8)&0x87)!=0x83) abort();
    loading_sub_obj=256;
    host_io[0x1003]&=~128u;
    GX_SetBankForLCDC(loading_sub_obj);
}
void GXS_LoadOBJExtPltt(const void *src,unsigned offset,unsigned bytes) {
    if (!loading_sub_obj) abort();
    MIi_CpuCopyFast(src,range(extended_obj[1],sizeof extended_obj[1],offset,bytes),bytes);
}
void Vram_EndSubSpritePaletteLoad(void) {
    if (!loading_sub_obj) abort();
    GX_SetBankForSubOBJExtPltt(loading_sub_obj);
    loading_sub_obj=0;
}
#endif
