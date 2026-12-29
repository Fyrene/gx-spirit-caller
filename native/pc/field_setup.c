#include "field_setup.h"
#include "graphics.h"
#include "card_text.h"
#include "duel_setup.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
extern unsigned char host_io[8192], host_palette[2048];
extern char gOv002_HandArrowsPath[], gOv002_DeckPilePath[], gOv002_PileDigitsPath[];
extern char gOv002_DuelBannerBgPath[], gOv002_DuelBannerSpritesPath[];
extern char gOv002_CursorPath[], gOv002_AttackIconPath[], gOv002_ChainCirclePath[], gOv002_ChainNumberPath[],
    gOv002_AffectIconPath[], gOv002_BoardSpritePath3400[], gOv002_TimeNumberPath0[], gOv002_TimeNumber1Path[];
extern char gOv002_TextColourPath[], gOv002_CardInfoNumberFont0Path[], gOv002_CardInfoNumberFont1Path[], gOv002_NumFont2Path[],
    gOv002_InfoIconsPath[];
extern char gOv002_MenuButtonNameDetail[], gOv002_MenuButtonNamePage[], gOv002_MenuButtonNameChain[], gOv002_MenuButtonNameIgnore[],
    gOv002_MenuButtonNameCancel[];
extern char gOv002_ActButtonPath[], gOv002_OperatingPath[], gOv002_ActionButtonPathFormat[], gOv002_ActionMenuCursorPath[],
    gOv002_CommandIconSmallPath[], gOv002_PhaseBaseGraphicsPath[];
extern void Ov002_InitHandView(int *, int);
extern void Ov002_InitPileView(void *, int, int);
extern int Ov002_LoadSmallCardTiles(void *, int, int);
int Ov002_LoadSmallCardBack(void *table, void *hud, int right, int left) {
    (void)hud;
    (void)right;
    (void)left;
    return Ov002_LoadSmallCardTiles(table, 0, 0);
}
static void background(void *file, int layer, int tile, int palette, int slot) {
    GraphicsLoadRequest load;
    GraphicsLoad_Init(&load);
    load.file = file;
    load.map = -1;
    load.layer = layer;
    load.tileOffset = tile;
    load.useExtendedPalette = 1;
    load.extendedSlot = slot;
    load.paletteOffset = palette;
    GraphicsLoad_Run(&load);
}
void Ov002_InitDuelBanners(PcFieldSequence *s) {
    s->state = s->index = s->step = 0;
    void *task = File_Load(gOv002_DuelBannerBgPath, 4, 0);
    background(task, 7, -1, 512, 2);
    background(task, 8, -1, 512, 3);
    Memory_Free(task);
    task = File_Load(gOv002_DuelBannerSpritesPath, 4, 0);
    background(task, 9, -1, 0xe00, 0);
    Memory_Free(task);
}
void Ov002_LoadPileSprites(void) {
    pc_upload_field_sprite(gOv002_DeckPilePath, 0x800, 0x40, 0);
    pc_upload_field_sprite(gOv002_PileDigitsPath, 0x3600, 0xa0, 0);
}
void Ov002_LoadHandArrows(void) { pc_upload_field_sprite(gOv002_HandArrowsPath, 0x400, 0x200, 1); }
void Ov002_InitBoardView(PcFieldMenu *s) {
    s->timer = 0;
    s->angle = 0;
    s->marks.count = s->marks.active = s->marks.timer = 0;
    s->chainCount = s->chainTimer = 0;
    s->cursor = (s->cursor & 0x8000) | 22 | (gOv002_DuelInfo.local & 1);
    pc_upload_field_sprite(gOv002_CursorPath, 0, 0, 0);
    pc_upload_field_sprite(gOv002_AttackIconPath, 0x9480, 0x200, 1);
    pc_upload_field_sprite(gOv002_ChainCirclePath, 0xa080, -1, 1);
    pc_upload_field_sprite(gOv002_ChainNumberPath, 0xa480, -1, 1);
    pc_upload_field_sprite(gOv002_AffectIconPath, 0xb280, -1, 1);
    pc_upload_field_sprite(gOv002_BoardSpritePath3400, 0x3400, 0x80, 0);
    pc_upload_field_sprite(gOv002_TimeNumberPath0, 0x8980, 0x1a0, 0);
    pc_upload_field_sprite(gOv002_TimeNumber1Path, -1, 0x1c0, 0);
    Ov002_LoadPileSprites();
    Ov002_LoadHandArrows();
    for (int side = 0; side < 2; side++) {
        for (int j = 0; j < 4; j++)
            Ov002_InitPileView(&s->piles[side][j], side, j + 12);
        Ov002_InitHandView((int *)(void *)&s->hands[side], side);
    }
}
void Ov002_InitPhaseBar(int *s) {
    s[1] = 7;
    pc_upload_field_sprite(gOv002_PhaseBaseGraphicsPath, 0x1400, 0x200, 1);
}
void Ov002_InitCardInfoGraphics(void *unused) {
    (void)unused;
    unsigned short control;
    memset(host_io + 0x1010, 0, 4);
    memcpy(&control, host_io + 0x1008, 2);
    control = (control & 0x40) | 0x1c83;
    memcpy(host_io + 0x1008, &control, 2);
    const char *files[] = {gOv002_TextColourPath, gOv002_CardInfoNumberFont0Path, gOv002_CardInfoNumberFont1Path,
                           gOv002_NumFont2Path, gOv002_InfoIconsPath};
    const int dest[] = {-1, 0x2440, -1, -1, 0x2240};
    for (int i = 0; i < 5; i++) {
        void *task = File_Load(files[i], 4, 0);
        background(task, 5, dest[i], i << 9, 0);
        Memory_Free(task);
    }
}
void Ov002_InitActionMenu(int *s) {
    /* EUR pointer tables at 022ca4d0 and 022ca4c8 in relocation order. */
    static const char *const labels[] = {gOv002_MenuButtonNameDetail, gOv002_MenuButtonNamePage, gOv002_MenuButtonNameChain,
                                         gOv002_MenuButtonNameIgnore, gOv002_MenuButtonNameCancel};
    static const char *const palettes[] = {gOv002_ActButtonPath, gOv002_OperatingPath};
    s[11] = -1;
    for (int i = 0; i < 3; i++)
        s[1 + i] = s[7 + i] = -1;
    pc_upload_field_sprite(gOv002_ActionMenuCursorPath, 0x5880, 0x20, 0);
    pc_upload_field_sprite(gOv002_CommandIconSmallPath, 0x3b00, 0xc0, 0);
    for (int j = 0; j < 5; j++) {
        char path[96];
        int n = snprintf(path, sizeof path, gOv002_ActionButtonPathFormat, labels[j]);
        if (n < 0 || (size_t)n >= sizeof path)
            abort();
        pc_upload_field_sprite(path, 0x5f80 + j * 0x800, -1, 0);
    }
    memcpy(host_palette + 0x6e0, pc_text_palette(), 32);
    for (int j = 0; j < 2; j++)
        pc_upload_field_sprite(palettes[j], -1, (j + 2) << 9, 1);
}

#include <nitro/gx_load.h>
extern char gOv002_DialogBasePath0[], gOv002_DialogBackgroundPath[], gOv002_ResultButtonPath[], gOv002_DialogBasePath4[],
    gOv002_DialogBasePath5[], gOv002_DialogSpritesPath[], gOv002_DialogTextColoursPath[];
void Ov002_InitDialogGraphics(PcMenu *menu) {
    /* 022cbab4 uses the same file for slots three and four. */
    static const char *const files[] = {gOv002_DialogBasePath0, gOv002_DialogBackgroundPath, gOv002_DialogBackgroundPath,
                                        gOv002_ResultButtonPath, gOv002_DialogBasePath4, gOv002_DialogBasePath5};
    menu->active = 0;
    menu->entries = NULL;
    menu->ids = NULL;
    menu->options = 0;
    for (int j = 0; j < 3; j++) {
        menu->buttons[j].f0 = 0;
        menu->buttons[j].state = 0;
    }
    for (int i = 0; i < 6; i++) {
        void *file = File_Load(files[i], 4, 0);
        background(file, 8, -1, (i + 2) << 9, 3);
        background(file, 7, -1, (i + 2) << 9, 2);
        Memory_Free(file);
    }
    pc_upload_field_sprite(gOv002_DialogSpritesPath, -1, 0xa00, 1);
    void *file = File_Load(gOv002_DialogTextColoursPath, 4, 0);
    background(file, 7, -1, 0, 2);
    background(file, 9, -1, 0xc00, 0);
    Memory_Free(file);
    GXS_LoadBGPltt(pc_text_palette(), 0, 32);
}
