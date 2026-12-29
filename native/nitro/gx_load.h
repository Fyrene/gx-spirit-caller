#pragma once
void GXS_LoadOBJ(const void *src,unsigned offset,unsigned bytes);
void GX_LoadOBJ(const void *src,unsigned offset,unsigned bytes);
void GXS_LoadBGPltt(const void *src,unsigned offset,unsigned bytes);
void GX_LoadBGPltt(const void *src,unsigned offset,unsigned bytes);
#ifdef GX_DIRECT
void GX_BeginLoadBGExtPltt(void);
void GX_LoadBGExtPltt(const void *,unsigned,unsigned);
void GX_EndLoadBGExtPltt(void);
void Vram_BeginSubBgPaletteLoad(void);
void GXS_LoadBGExtPltt(const void *,unsigned,unsigned);
void Vram_EndSubBgPaletteLoad(void);
#endif
void GX_BeginLoadTex(void);
void GX_LoadTex(const void *src,unsigned offset,unsigned bytes);
void GX_EndLoadTex(void);
void GX_BeginLoadTexPltt(void);
void GX_LoadTexPltt(const void *src,unsigned offset,unsigned bytes);
void GX_EndLoadTexPltt(void);
#ifdef GX_DIRECT
void GX_LoadOBJPltt(const void *,unsigned,unsigned);
void GXS_LoadOBJPltt(const void *,unsigned,unsigned);
void Vram_BeginSubSpritePaletteLoad(void);
void GXS_LoadOBJExtPltt(const void *,unsigned,unsigned);
void Vram_EndSubSpritePaletteLoad(void);
#endif
