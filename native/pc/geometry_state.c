/* 0208e700 and 0208e890. The host performs synchronous matrix operations.
 * GXSTAT stack errors and DISP3DCNT overflow flags use write-one-to-clear.
 * Keep the caller's projection for the frame reset. */
#include "camera_ports.h"
#include <nitro/g3.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
extern unsigned char host_io[8192];

void G3_LoadMtx43(const void *matrix) {
    unsigned mode = host_io[0x440] & 3u;
    if (mode != 1 && mode != 2 && mode != 3)
        abort();
    camera_load(mode, matrix, 12);
}
void G3d_ResetMatrixStacks(void) {
    camera_reset_stacks(0);
}
void G3d_ResetDrawingState(void) {
    if (*camera_status_port() & 0x08004000u)
        abort();
    host_io[0x61] &= ~0x30u;
    G3d_ResetMatrixStacks();
    const uint32_t material[] = {0x1f0080, 0, 0};
    memcpy(host_io + 0x4a4, material, sizeof material);
}
