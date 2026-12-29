#include <stdio.h>
#define CHECK(x)                                                                                       \
    do {                                                                                               \
        if (!(x)) {                                                                                    \
            fprintf(stderr, "resource test line %d\n", __LINE__);                                      \
            return 1;                                                                                  \
        }                                                                                              \
    } while (0)
#include "frame_vram.h"
int check_frame_vram(void) {
    NNS_GfdInitFrmTexVramManager(2, 1);
    NNS_GfdInitFrmPlttVramManager(0x8000, 1);
    CHECK(gNNS_GfdTexVramAllocFunc && gGfdPlttVramAlloc && gGfdFreeTexVramFunc && gGfdFreePlttVram);
    unsigned first = gNNS_GfdTexVramAllocFunc(0x20000, 1);
    CHECK(first == 0xa0000000u && !gNNS_GfdTexVramAllocFunc(16, 1));
    CHECK(!gGfdFreeTexVramFunc());
    CHECK(!gNNS_GfdTexVramAllocFunc(16, 1));
    CHECK(gNNS_GfdTexVramAllocFunc(0x10000, 0) == 0x10006000u && !gNNS_GfdTexVramAllocFunc(16, 0));
    NNS_GfdResetFrmTexVramState();
    CHECK(gNNS_GfdTexVramAllocFunc(0, 0) == 0x17ffe);
    CHECK(gNNS_GfdTexVramAllocFunc(1, 1) == 0x80010000u);
    CHECK(gNNS_GfdTexVramAllocFunc(17, 1) == 0x80020002u);
    NNS_GfdInitFrmTexVramManager(4, 0);
    CHECK(gNNS_GfdTexVramAllocFunc(0x20000, 1) == first && gNNS_GfdTexVramAllocFunc(0x20000, 1) == 0xa0008000u);
    CHECK(gNNS_GfdTexVramAllocFunc(16, 0) == 0x1fffe);
    unsigned palette = gGfdPlttVramAlloc(8, 1, 1);
    CHECK(palette == 0x10000);
    CHECK(!gGfdFreePlttVram());
    CHECK(gGfdPlttVramAlloc(8, 0, 1) == 0x10002 && gGfdPlttVramAlloc(8, 0, 0) == 0x10ffe);
    NNS_GfdResetFrmPlttVramState();
    CHECK(gGfdPlttVramAlloc(0x8000, 0, 0) == 0x10000000 && !gGfdPlttVramAlloc(8, 0, 0));
    puts("frame VRAM: two and four banks, paired compression, palette directions and reset OK");
    return 0;
}
int check_camera_vram(void) {
    CHECK(gGfdFrmPlttVramState.end == 0x8000 && !gGfdFrmPlttVramState.cur);
    CHECK(gGfdNormalTextureSearchOrder[2] == gGfdFrmTexVramRegions + 2);
    for (int i = 0; i < 5; i++)
        CHECK(!gGfdFrmTexVramRegions[i].start && gGfdFrmTexVramRegions[i].enabled == (i < 3));
    return 0;
}
