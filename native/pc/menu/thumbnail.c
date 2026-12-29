#include "game/scene2d.h"
void *Card_LoadSmallPicture(int id);
int Ov002_LoadSmallCardTiles(void *table, int b, int c) {
    (void)table;
    GraphicsLoadRequest request;
    void *handle = Card_LoadSmallPicture(c);
    GraphicsLoad_Init(&request);
    int result = (b << 10) + 0x12800;
    request.layer = 9;
    request.file = handle;
    request.useExtendedPalette = 1;
    request.tileOffset = result;
    request.paletteOffset = c ? -1 : 0;
    GraphicsLoad_Run(&request);
    Memory_Free(handle);
    return result;
}
