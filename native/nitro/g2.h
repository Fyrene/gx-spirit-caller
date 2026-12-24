#pragma once
// Text-mode BG accessors used by the duel tile and message layers.
unsigned short *G2S_GetBG0ScrPtr(void);
unsigned short *G2S_GetBG1ScrPtr(void);
unsigned short *G2S_GetBG2ScrPtr(void);
unsigned short *G2S_GetBG3ScrPtr(void);
void *G2S_GetBG2CharPtr(void);
unsigned short *G2_GetBG2ScrPtr(void);
unsigned short *G2_GetBG3ScrPtr(void);
void *G2_GetBG2CharPtr(void);
void G2x_SetBlendAlpha_(volatile void *reg,int src,int dst,int a,int b);
void *Vram_GetBankBaseCD(void);
void *Vram_GetBankBaseE(void);
void *G2S_GetBG3CharPtr(void);
unsigned short *(G2_GetBG0ScrPtr)(void);
unsigned short *G2_GetBG1ScrPtr(void);
void *(G2_GetBG0CharPtr)(void);
void *G2_GetBG1CharPtr(void);
void *G2_GetBG3CharPtr(void);
