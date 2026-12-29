/* EUR card information panel. Only the serialised graphics request
 * uses byte offsets. The text and layer owners have native addresses. */
#include "font.h"
#include "graphics.h"
#include "card_genre.h"
#include "card_text.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
extern void *func_0201d4b4(int), *func_0201d530(int);
extern const char *const gCardIconFileNames[6], *const gAttributeFileNames[9];
extern const int gCardGenreDisplayOrder[34];
extern const short gCardGenrePictureNumbers[34];
extern char *Card_GetAttributeName(int), *Card_GetIconName(int);
extern unsigned Card_GetAttribute(int), Card_GetIcon(int);
extern int Card_GetAttackOrUnknown(int), Card_GetDefenceOrUnknown(int), Card_IsMonster(int);
char gCardIconFileNameQuick[] = "quick";
char gCardIconNameField[] = "field";
char gCardIconFileNameEquip[] = "equip";
char gCardIconFileNameRitual[] = "ritual";
char gCardIconFileNameCounter[] = "counter";
char gCardIconFileNamePermanent[] = "permanent";
char gCardFileNameGod[] = "god";
char gAttributeNameTrap[] = "trap";
char gAttributeFileNameWind[] = "wind";
char gAttributeFileNameDark[] = "dark";
char gAttributeNameFire[] = "fire";
char gAttributeFileNameMagic[] = "magic";
char gAttributeFileNameLight[] = "light";
char gAttributeFileNameWater[] = "water";
char gAttributeFileNameEarth[] = "earth";
static char *tiles(void) { return func_0201d530(gCardText.foreground); }
static char *map_base(void) { return func_0201d4b4(gCardText.foreground); }
static void upload(const char *path, int tile, int palette) {
    GraphicsLoadRequest load;
    GraphicsLoad_Init(&load);
    load.file = File_Load(path, 4, 0);
    load.layer = gCardText.foreground;
    load.map = -1;
    load.tileOffset = tile;
    load.paletteOffset = palette;
    GraphicsLoad_Run(&load);
    Memory_Free(load.file);
}
void CardText_LoadAttributePicture(int kind) {
    if (gCardText.x == kind)
        return;
    gCardText.x = kind;
    if (!kind) {
        memset(tiles() + 0x20e0, 0, 128);
        return;
    }
    char path[48];
    if ((unsigned)(kind - 1) >= 9)
        abort();
    snprintf(path, sizeof path, "/Duel2D/attr16_%s.LZ5bg", gAttributeFileNames[kind - 1]);
    upload(path, 0x20e0, 0x40);
}
void CardText_LoadIconPicture(int kind) {
    if (gCardText.y == kind + 22)
        return;
    gCardText.y = kind + 22;
    if (!kind) {
        memset(tiles() + 0x2160, 0, 128);
        return;
    }
    char path[48];
    if ((unsigned)(kind - 1) >= 6)
        abort();
    snprintf(path, sizeof path, "/Duel2D/icon16_%s.LZ5bg", gCardIconFileNames[kind - 1]);
    upload(path, 0x2160, 0x60);
}
void CardText_LoadEffectPicture(int index, int kind) {
    char path[48];
    snprintf(path, sizeof path, "/Duel2D/eff16_%02d.LZ5bg", gCardGenrePictureNumbers[kind]);
    upload(path, (index * 4 + 0x10f) * 32, (index + 6) * 32);
}
void CardText_DrawData(void) {
    char atkText[0x20];
    char defText[0x20];
    u32 bits[2];
    char *base;
    int i;
    int count;
    u16 *tile;

    {
        int kind = Card_GetAttribute(gCardText.id);
        u16 *icon = (u16 *)(map_base() + 0x580);
        CardText_LoadAttributePicture(kind);
        icon[0] = 0x2107;
        icon[1] = 0x2108;
        icon[0x20] = 0x2109;
        icon[0x21] = 0x210a;
    }
    base = tiles() + 0x1e60;
    memset(base, 0, 0x280);
    Text_InitArea(&gTextState, 10, 2);
    Text_DrawWithOutline(&gTextState, Card_GetAttributeName(Card_GetAttribute(gCardText.id)), base, 2,
                         2, 12);
    Text_WriteMap(&gTextState, (u16 *)(map_base() + 0x584), 0xf3, 1);
    base = tiles() + 0x1a20;
    memset(base, 0, 0x440);
    if (Card_IsMonster(gCardText.id) != 0) {
        int old;
        int def;
        int atk;
        u16 *map;
        old = gTextSettings.language;
        atk = Card_GetAttackOrUnknown(gCardText.id);
        def = Card_GetDefenceOrUnknown(gCardText.id);
        if (atk == 0xffff)
            memcpy(atkText, "ATK/   ?", 9);
        else
            snprintf(atkText, sizeof atkText, "ATK/%4d", atk);
        if (def == 0xffff)
            memcpy(defText, "DEF/   ?", 9);
        else
            snprintf(defText, sizeof defText, "DEF/%4d", def);
        Text_InitArea(&gTextState, 0x11, 2);
        Text_SetSpacing(&gTextState, 8, 0);
        gTextSettings.language = 1;
        Text_DrawWithOutline(&gTextState, atkText, base, 1, 2, 12);
        Text_DrawWithOutline(&gTextState, defText, base, 0x47, 2, 12);
        gTextSettings.language = old;
        map = (u16 *)(map_base() + 0x59c);
        Text_WriteMap(&gTextState, map, 0xd1, 1);
    } else {
        int kind = Card_GetIcon(gCardText.id);
        u16 *icon = (u16 *)(map_base() + 0x59c);
        char *text;
        u16 *map;
        CardText_LoadIconPicture(kind);
        icon[0] = 0x310b;
        icon[1] = 0x310c;
        icon[0x20] = 0x310d;
        icon[0x21] = 0x310e;
        Text_InitArea(&gTextState, 0xf, 2);
        text = Card_GetIconName(kind);
        Text_DrawWithOutline(&gTextState, text, base, 2, 2, 12);
        map = (u16 *)(map_base() + 0x5a0);
        Text_WriteMap(&gTextState, map, 0xd1, 1);
    }
    tile = (u16 *)(map_base() + 0x500);
    Card_ReadGenres(gCardText.id, bits);
    {
        u16 val;
        int t;
        count = 0;
        t = 0x10f;
        for (i = 0; i < 34; i++) {
            int idx = gCardGenreDisplayOrder[i];
            if (((unsigned int)bits[idx / 32] >> (idx & 31)) & 1) {
                val = t | ((count + 6) << 12);
                CardText_LoadEffectPicture(count, idx);
                tile[0] = val;
                tile[1] = val + 1;
                tile[0x20] = val + 2;
                tile[0x21] = val + 3;
                count++;
                tile += 2;
                t += 4;
                if (count >= 6)
                    break;
            }
        }
    }
    for (; count < 6; count++) {
        tile[0] = tile[1] = 0;
        tile[0x20] = tile[0x21] = 0;
        tile += 2;
    }
}
