#include "game/scene2d.h"
void *Card_LoadSmallPicture(int id);
int func_ov002_0229d01c(void *table, int b, int c) {
    (void)table;
    BackgroundLoad request;
    void *handle = Card_LoadSmallPicture(c);
    GraphicsLoad_Init(&request);
    int result = (b << 10) + 0x12800;
    request.layer = 9;
    request.file = handle;
    request.useExtendedPalette = 1;
    request.tileOffset = result;
    request.paletteOffset = c ? -1 : 0;
    GraphicsLoad_Run(&request);
    Task_Invoke(handle);
    return result;
}
