#include "game/scene2d.h"
#include "menu.h"

extern char data_ov002_022cc4f8[], data_ov002_022cc5d0[], data_ov002_022cc5e8[];
extern char data_ov002_022cc5b8[], data_ov002_022cc604[], data_ov002_022cc63c[];
extern char data_ov002_022cc528[], data_ov002_022cc588[], data_ov002_022cc570[];
extern char data_ov002_022cc510[], data_ov002_022cc5a0[], data_ov002_022cc620[];
extern char data_ov002_022cc540[], data_ov002_022cc558[];

/* 022cc658. Only the path column is a pointer. */
static const struct {
    const char *path;
    int tile;
} strip_files[] = {
    {data_ov002_022cc4f8, 0xc180},  {data_ov002_022cc5d0, 0xc380},  {data_ov002_022cc5e8, 0xca80},
    {data_ov002_022cc5b8, 0xce80},  {data_ov002_022cc604, 0xd480},  {data_ov002_022cc63c, 0xda80},
    {data_ov002_022cc528, 0xea80},  {data_ov002_022cc588, 0xf380},  {data_ov002_022cc570, 0x10880},
    {data_ov002_022cc510, 0x10e80}, {data_ov002_022cc5a0, 0x10f80}, {data_ov002_022cc620, 0x11200},
    {data_ov002_022cc540, 0x11600}, {data_ov002_022cc558, 0x11a00}};
void func_ov002_022ac03c(PcMenu *menu) {
    (void)menu;
    for (unsigned i = 0; i < sizeof strip_files / sizeof strip_files[0]; i++) {
        BackgroundLoad load;
        GraphicsLoad_Init(&load);
        load.file = File_Load(strip_files[i].path, 4, 0);
        load.layer = 9;
        load.tileOffset = strip_files[i].tile;
        load.paletteOffset = -1;
        GraphicsLoad_Run(&load);
        Task_Invoke(load.file);
    }
}
