#include "game/scene2d.h"
#include "menu.h"

extern char gOv002_SortOnPath[], gOv002_SortIconPath[], gOv002_CardOwnerPath[];
extern char gOv002_CardPositionPath[], gOv002_CardStatePath[], gOv002_CursorSelect2Path[];
extern char gOv002_AttributeObjectPath[], gOv002_TypeObjectPath[], gOv002_IconObjectPath[];
extern char gOv002_InfoObjectPath[], gOv002_CardFontPath[], gOv002_ScrollBoxPath[];
extern char gOv002_ScrollLeftPath[], gOv002_ScrollRightPath[];

/* 022cc658. Only the path column is a pointer. */
static const struct {
    const char *path;
    int tile;
} strip_files[] = {
    {gOv002_SortOnPath, 0xc180},  {gOv002_SortIconPath, 0xc380},  {gOv002_CardOwnerPath, 0xca80},
    {gOv002_CardPositionPath, 0xce80},  {gOv002_CardStatePath, 0xd480},  {gOv002_CursorSelect2Path, 0xda80},
    {gOv002_AttributeObjectPath, 0xea80},  {gOv002_TypeObjectPath, 0xf380},  {gOv002_IconObjectPath, 0x10880},
    {gOv002_InfoObjectPath, 0x10e80}, {gOv002_CardFontPath, 0x10f80}, {gOv002_ScrollBoxPath, 0x11200},
    {gOv002_ScrollLeftPath, 0x11600}, {gOv002_ScrollRightPath, 0x11a00}};
void Ov002_LoadCardListSprites(PcMenu *menu) {
    (void)menu;
    for (unsigned i = 0; i < sizeof strip_files / sizeof strip_files[0]; i++) {
        GraphicsLoadRequest load;
        GraphicsLoad_Init(&load);
        load.file = File_Load(strip_files[i].path, 4, 0);
        load.layer = 9;
        load.tileOffset = strip_files[i].tile;
        load.paletteOffset = -1;
        GraphicsLoad_Run(&load);
        Memory_Free(load.file);
    }
}
