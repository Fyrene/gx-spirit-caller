#pragma once
#include "mesh.h"
#include "texel.h"
typedef struct {
    PcTexel pixel[192][256];
    unsigned depth[192][256];
    uint8_t blended[192][256];
} PcSurface;
int pc_render_geometry(PcSurface *, const PcGeometryFrame *, PcTextureMemory, size_t *);
