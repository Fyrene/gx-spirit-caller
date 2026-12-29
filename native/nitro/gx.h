#pragma once
void GX_SetBankForLCDC(int);
void GX_SetBankForBG(int);
void GX_SetBankForBGExtPltt(int);
void GX_SetBankForOBJ(int);
void GX_SetBankForOBJExtPltt(int);
void GX_SetBankForSubBG(int);
void GX_SetBankForSubBGExtPltt(int);
void GX_SetBankForSubOBJ(int);
void GX_SetBankForSubOBJExtPltt(int);
void GX_SetBankForTex(int);
void GX_SetBankForTexPltt(int);
void GX_SetGraphicsMode(unsigned,unsigned,unsigned);
void GXS_SetGraphicsMode(unsigned);
void GX_DispOn(void);
void GXx_SetMasterBrightness_(volatile unsigned short *,int);
void GX_BeginLoadOBJExtPltt(void);
void GX_LoadOBJExtPltt(const void *,unsigned,unsigned);
void Vram_EndSpritePaletteLoad(void);
extern unsigned char extended_obj[2][8192];
static inline int host_master_level(unsigned short master) {
    return (master>>14)==2?-(master&31):(master>>14)==1?(master&31):0;
}
