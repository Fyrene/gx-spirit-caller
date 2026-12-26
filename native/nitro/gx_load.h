#pragma once
void GXS_LoadOBJ(const void *src,unsigned offset,unsigned bytes);
void GX_LoadOBJ(const void *src,unsigned offset,unsigned bytes);
void GXS_LoadBGPltt(const void *src,unsigned offset,unsigned bytes);
void GX_LoadBGPltt(const void *src,unsigned offset,unsigned bytes);
void GX_BeginLoadTex(void);
void GX_LoadTex(const void *src,unsigned offset,unsigned bytes);
void GX_EndLoadTex(void);
void GX_BeginLoadTexPltt(void);
void GX_LoadTexPltt(const void *src,unsigned offset,unsigned bytes);
void GX_EndLoadTexPltt(void);
