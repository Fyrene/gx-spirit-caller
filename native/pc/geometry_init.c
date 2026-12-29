#include "camera_ports.h"
#include "frame_vram.h"
#include "object_draw.h"
#include "script_camera.h"
#include "script_providers.h"
#include <nitro/g3.h>
#include <nitro/gx.h>
#include <stdlib.h>
#include <string.h>

extern unsigned char host_io[8192];
extern void NNS_G3dGlbInit(void);
extern void GXi_NopClearFifo128_(void *);
static unsigned shininess[32];

static void store32(unsigned offset, unsigned value) { memcpy(host_io + offset, &value, sizeof value); }
static void store16(unsigned offset, unsigned short value) {
    memcpy(host_io + offset, &value, sizeof value);
}
static unsigned short read16(unsigned offset) {
    unsigned short v;
    memcpy(&v, host_io + offset, sizeof v);
    return v;
}
void G3X_InitTable(void) {
    /* Both original DMA fills complete before any readers. */
    memset(host_io + 0x330, 0, 16);
    memset(host_io + 0x360, 0, 96);
    memset(shininess, 0, sizeof shininess);
    store32(0x4d0, 0);
}
const unsigned *pc_shininess_table(void) { return shininess; }
void G3X_Init(void) {
    GXi_NopClearFifo128_(host_io + 0x400);
    store32(0x504, 0);
    if (*camera_status_port() & 0x08000000u)
        abort();
    /* Overflow and stack error bits are cleared by writing ones. */
    store16(0x60, 0x10);
    *camera_status_port() = 0x80000000u;
    store32(0x600, *camera_status_port());
    store32(0x10, 0);
    G3X_InitMtxStack();
    store32(0x350, 0);
    store16(0x354, 0x7fff);
    store16(0x356, 0);
    store32(0x358, 0);
    store16(0x35c, 0);
    store16(8, read16(8) & ~3);
    G3X_InitTable();
    store32(0x4a4, 0x1f0080);
    store32(0x4a8, 0);
    store32(0x4ac, 0);
}
void NNS_G3dInit(void) {
    G3X_Init();
    NNS_G3dGlbInit();
    *camera_status_port() = (*camera_status_port() & 0x3fffffff) | 0x80000000u;
    store32(0x600, *camera_status_port());
}
void G3X_SetFog(int enabled, int mode, int shift, short offset) {
    if (enabled) {
        store16(0x35c, offset);
        store16(0x60, (read16(0x60) & ~0x3f40) | (shift << 8) | (mode << 6) | 0x80);
    } else
        store16(0x60, read16(0x60) & 0xcf7f);
}
int Script_InitCameraPool(int count) {
    if (!pc_allocate_cameras(count))
        return 0;
    Object3d_InitView(0, 0);
    Object3d_InitView(1, 1);
    unsigned ctrl;
    memcpy(&ctrl, host_io + 0x1000, sizeof ctrl);
    store32(0x1000, (ctrl & 0xffcfffefu) | 0x200010);
    NNS_G3dInit();
    /* The original ExpHeap descriptor is a local whose four fields are
     * written once and never read or passed to either frame manager. */
    NNS_GfdInitFrmTexVramManager(2, 1);
    NNS_GfdInitFrmPlttVramManager(0x8000, 1);
    G3X_Init();
    G3X_InitMtxStack();
    store32(0x540, 2);
    GX_SetGraphicsMode(1, 0, 1);
    GXS_SetGraphicsMode(0);
    host_io[1] |= 1;
    GXx_SetMasterBrightness_((unsigned short *)(host_io + 0x6c), 0);
    store16(8, (read16(8) & ~3) | 2);
    store16(0x60, (read16(0x60) & 0xcfd9) | 0x18);
    G3X_SetFog(0, 0, 0, 0);
    G3X_SetClearColor(0, 31, 0x7fff, 63, 0);
    store16(0x610, 0);
    store32(0x580, 0xbfff0000u);
    return 1;
}
