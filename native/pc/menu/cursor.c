#include "menu.h"
#include "game/scene2d.h"
#include <string.h>
extern unsigned char host_palette[2048];
extern char data_ov002_022cbba8[]; /* "/duel2d/phase_cur.LZ5bg" */
extern char data_ov002_022cbbd8[]; /* "/duel2d/btn_cur.LZ5bg" */
extern char data_ov002_022cbbf0[]; /* "/duel2d/btn_cur2.LZ5bg" */
extern char data_ov002_022cbc08[]; /* "/duel2d/cursor.LZ5bg" */

void func_ov002_0229f7e8(PcMenu *cursor) {
    BackgroundLoad icon, pointer, picture;
    char *path = 0;

    switch (cursor->mode) {
    case 4:
        path = data_ov002_022cbba8;
        break;
    case 5:
    case 6:
    case 9:
        path = "/duel2d/icon_cur.LZ5bg";
        GraphicsLoad_Init(&icon);
        icon.file = File_Load(path, 4, 0);
        icon.layer = 9;
        icon.tileOffset = 0xc980;
        icon.paletteOffset = -1;
        GraphicsLoad_Run(&icon);
        Task_Invoke(icon.file);
        path = data_ov002_022cbbd8;
        break;
    case 7:
        path = data_ov002_022cbbf0;
        break;
    case 11:
    case 12:
    case 32:
        break;
    default:
        path = data_ov002_022cbbd8;
        break;
    }

    if (cursor->mode < 0) {
        GraphicsLoad_Init(&pointer);
        pointer.file = File_Load(data_ov002_022cbc08, 4, 0);
        pointer.layer = 9;
        pointer.tileOffset = -1;
        pointer.paletteOffset = 0x160;
        GraphicsLoad_Run(&pointer);
        Task_Invoke(pointer.file);
    }

    if (path == 0)
        return;
    GraphicsLoad_Init(&picture);
    picture.file = File_Load(path, 4, 0);
    picture.layer = 9;
    picture.tileOffset = 0xb980;
    picture.paletteOffset = 0x140;
    GraphicsLoad_Run(&picture);
    Task_Invoke(picture.file);
    memcpy(cursor->palette, host_palette + 0x740, sizeof cursor->palette);
}
