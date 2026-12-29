/* EUR 022b26fc. The save owns school and Wi-Fi progress. Only the
 * thresholds for the 16 partners are stored in overlay 2. */
#include "menu.h"
#include "game/scene2d.h"
#include <nnsys/g2d.h>
#include <stdlib.h>
extern int Link_GetKind(void);
extern unsigned Player_GetNextLevelExp(int);
extern u16 gOv002_SpiritLevelExpThresholds[67];
extern unsigned char gOv002_BoardOamManager[];
extern void Ov002_DrawResultLabel(int, int, int, int);
typedef struct {
    u32 attr;
    u16 tile, pad;
} ResultSprite;
static void emit(u32 attr, int x, int y, int palette, int offset) {
    ResultSprite o = {attr | ((unsigned)(x & 511) << 16) | (y & 255), (palette << 12) | (offset / 128),
                      0};
    NNS_G2dEntryOamManagerOam(gOv002_BoardOamManager, &o, 1);
}
static void number(int x, int y, int palette, unsigned value) {
    do {
        emit(0x40000000, x, y, palette, 0x10900 + value % 10 * 128);
        value /= 10;
        x -= 10;
    } while (value);
}
static void progress(int y, unsigned level, unsigned threshold, unsigned experience) {
    number(102, y, 8, level);
    number(192, y, 8, threshold > experience ? threshold - experience : 0);
}
void Ov002_DrawDuelResults(PcMenu *m) {
    if (m->fade < 8)
        return;
    int wifi = Link_GetKind() == 2 && gSharedState.opponentFriend < 0;
    unsigned level = wifi ? gSave.wifiLevel : gSave.level;
    progress(123, level > 99 ? 99 : level, Player_GetNextLevelExp(level),
             wifi ? gSave.wifiExperience : gSave.experience);
    unsigned partner = (gSave.looks & LOOKS_SPIRIT) >> LOOKS_SPIRIT_SHIFT;
    if (partner) {
        if (partner > 16)
            abort();
        SavedSpirit *spirit = &gSave.spiritStates[partner - 1];
        if (spirit->level > 2)
            abort();
        progress(139, spirit->level + 1, gOv002_SpiritLevelExpThresholds[partner * 4 + spirit->level],
                 spirit->points);
    }
    number(192, 155, 9, gSave.points);
    if (m->scroll > 0 || m->f3c)
        emit(0x40000000, 224, 16, 11, 0x10300 + (m->index == 1) * 128);
    int range = m->count * 16 - 104;
    if (m->scroll < range || m->f3c)
        emit(0x60000000, 224, 105, 11, 0x10300 + (m->index == 2) * 128);
    if (m->f3c) {
        if (!range)
            abort();
        emit(0x60000000, 224, 32 + 57 * m->scroll / range, 11, 0x10400 + (m->index == 3) * 128);
    }
    m->index = 0;
    int shift = gSave.language > 1;
    for (int y = 120; y <= 120 + 16 * (partner != 0); y += 16) {
        emit(0x40004000, 122, y + shift, 10, 0xf980);
        emit(0x40004000, 122, y + 8 + shift, 10, 0xfa00);
        emit(0x40004000, 204, y + 8, 10, 0xfa80);
    }
    Ov002_DrawResultLabel(128 - m->f5c / 2, 0, 0x10500, 7);
    Ov002_DrawResultLabel(30, 124 + (gSave.language != 0), 0x10e00, 8);
    Ov002_DrawResultLabel(30, 155, 0x11200, 9);
    if (partner)
        Ov002_DrawResultLabel(30, 140 + (gSave.language != 0), 0x11600, 8);
}
