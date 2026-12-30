#pragma once
#include "geometry_buffer.h"
typedef struct {
    int clip[4];   /* homogeneous coordinates, twelve fractional bits */
    int uv[2];     /* four fractional bits */
    int normal[3]; /* eye-space, twelve fractional bits */
    unsigned color, diffuse, specular;
    int lit;
} PcVertex;
typedef struct {
    unsigned texture, palette, polygon, viewport, count;
    const PcGeometryBatch *material;
    PcVertex vertex[4];
} PcFace;
typedef int (*PcFaceSink)(void *, const PcFace *);
/* Returns zero with the failing word index for an invalid or unsupported list. */
int pc_mesh(const PcGeometryFrame *, PcFaceSink, void *, size_t *);
