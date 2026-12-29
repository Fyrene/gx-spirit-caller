#pragma once
#include "camera_ports.h"
#include "eye_light.h"
#include <stdint.h>

/* Offsets count words, never pointers into temporary model data. */
typedef struct {
    size_t start, length;
    unsigned dma, polygon, texture, palette, diffuse, specular, color, mode, viewport;
    int projection[16], view[12], vectors[9], uv[16];
    ViewSlot slots[32];
    PcEyeLight light[4];
    unsigned light_color[4];
} PcGeometryBatch;

typedef struct {
    const PcGeometryBatch *batches;
    const unsigned *words;
    size_t count, length;
    unsigned clear, depth, display;
    int manual_sort, w_buffer;
} PcGeometryFrame;

/* The visible list remains readable until submission resumes or VBlank.
 * Geometry and display run on the same thread. */
void pc_geometry_begin(void);
void pc_geometry_vblank(void);
void G3_SwapBuffers(int manual_sort, int w_buffer);
const PcGeometryFrame *pc_geometry_front(void);
void pc_geometry_release(void);
