/* EUR overlay 15 message picture, original key repeat and close. */
#include "mail.h"
#include "resources.h"
#include "font.h"
#include <stdlib.h>
extern char *Duelist_GetShortName(int);
#define TEXT_WIDTH 26
#define LIST_TOP 36
#define LIST_HEIGHT 151
#define TILE_SIZE_256 64

/* Draws message "id" into a new picture, *tiles, and shows its first rows in place of the list:
 * the subject, the text, and at the right the name of the sender. */
void Ov015_OpenMail(int id, char **tiles) {
    PcMailList *screen = &pc_mail_list;
    PcMailEntry *mail;
    void *vram;
    char *source;
    char *text;
    int senderX = 0;
    char *subject;
    int width, used, i;
    char *sender;
    int length, size;
    int x, y;
    TileArea area;

    mail = Mail_Get(id - 1);
    if (!mail) abort();
    int senderId = (mail->flags >> 3) & 127;
    Ov005_GetItemGroup(screen->tree, id);
    vram = Vram_GetBankBaseCD();
    subject = Ov015_GetMailRow(id, 0, 0);
    length = Ov015_ReadMessage(mail->kind, 0);
    source = (char *)Memory_AllocForGroup(length, 4, 0);
    Fill32(0, source, length);
    Ov015_ReadMessage(mail->kind, source);
    pc_bind_card_tables(&screen->gameText);
    screen->gameText.language = gSave.language;
    screen->picture.width = TEXT_WIDTH;
    size = Ov015_InsertPlayerName(0, source);
    text = (char *)Memory_AllocForGroup(size + 1, 4, 0);
    MI_CpuFill8(text, 0, size + 1);
    Ov015_InsertPlayerName(text, source);
    Ov015_ClearTiles(SUB_BG0, 0, 0x800);
    REG_DB_BG0CNT |= 1u << 7;
    REG_DB_BG0OFS = ((unsigned)-LIST_TOP & 511) << 16;

    /* How high does it get? */
    Text_InitArea(&gTextState, screen->picture.width, 0x100);
    Text_SetLanguage(gSave.language);
    Text_Measure(&gTextState, subject, 4, 1, 14);
    Text_GetEndPoint(&gTextState, &x, &y);
    Text_Measure(&gTextState, text, 4, y + 17, 14);
    Text_GetEndPoint(&gTextState, &x, &y);
    if (senderId != 0) {
        sender = Duelist_GetShortName(senderId);
        used = Text_GetWidth(sender, 12);
        width = screen->picture.width * 8;
        senderX = used < width - 3 ? width - used - 2 : 4;
        Text_Measure(&gTextState, sender, senderX, y + 17, 12);
        Text_GetEndPoint(&gTextState, &x, &y);
    }
    screen->picture.height = (y + 21) >> 3;
    if (*tiles != 0) {
        Memory_FreeBlock(*tiles);
        *tiles = 0;
    }
    used = (screen->picture.width * screen->picture.height) * TILE_SIZE_256;
    *tiles = (char *)Memory_AllocForGroup(used, 4, 0);
    Fill32(0, *tiles, used);

    Text_InitArea(&gTextState, screen->picture.width, screen->picture.height);
    Text_SetColours(12, 1);
    Text_Draw8bpp(&gTextState, subject, *tiles, 4, 1, 14);
    Text_GetEndPoint(&gTextState, &x, &y);
    Text_SetColours(15, 1);
    Text_Draw8bpp(&gTextState, text, *tiles, 4, y + 17, 14);
    Text_GetEndPoint(&gTextState, &x, &y);
    if (x <= 4) {
        used = y;
    } else {
        used = y + 14;
    }
    if (senderId != 0) {
        sender = Duelist_GetShortName(senderId);
        Text_Draw8bpp(&gTextState, sender, *tiles, senderX, y + 17, 12);
        Text_GetEndPoint(&gTextState, &x, &y);
        if (x <= 4) {
            used = y;
        } else {
            used = y + 12;
        }
    }
    Memory_FreeBlock(text);

    for (i = 0; i < MAP_COLUMNS; i++) {
        screen->picture.rows[i] = -1;
    }
    screen->picture.y = 0;
    screen->picture.oldY = 0;
    y = used - LIST_HEIGHT;
    if (y > 0) {
        Ov015_SetScrollRange(screen->bar, 0, y);
    } else {
        Ov015_SetScrollRange(screen->bar, 0, 0);
    }
    Ov015_SetScrollValue(screen->bar, 0);
    screen->picture.speed = 1;
    screen->picture.heldFrames = 0;

    /* Tile 0 stays empty. */
    Fill32(0, vram, TILE_SIZE_256);
    /* Only mapped rows exist for a short picture. The rest of BG0 was cleared above. */
    int rows = screen->picture.height < 32 ? screen->picture.height : 32;
    Copy32(*tiles, (char *)vram + TILE_SIZE_256, rows * screen->picture.width * TILE_SIZE_256);
    Ov015_ClearMap(SUB_BG0);
    area.x = 1;
    area.y = 0;
    area.width = screen->picture.width;
    area.height = screen->picture.height >= 32 ? 32 : screen->picture.height;
    Ov015_WriteMap(SUB_BG0, &area, 1, 0);
    for (i = 0; i < area.height; i++) {
        screen->picture.rows[i] = i;
    }
    Memory_FreeBlock(source);
}
/* Frees the picture of the message and gives the layer back to the list. */
void Ov015_CloseMail(char **tiles) {
    PcMailList *screen = &pc_mail_list;

    if (*tiles != 0) {
        Memory_FreeBlock(*tiles);
        *tiles = 0;
    }
    REG_DB_BG0CNT &= ~(1u << 7);
    screen->redraw = 1;
    Ov005_ReadTreeRows(screen->list);
}
/* The keys while a message is shown. Scrolling gets faster, up to 14 pixels a frame, as long as up
 * or down is held. */
void Ov015_ReadMessageKeys(void) {
    PcMailList *screen = &pc_mail_list;
    int min = Ov015_GetScrollMin(screen->bar);
    int max = Ov015_GetScrollMax(screen->bar);
    int moved = 0;

    if (max < 0) {
        max = 0;
    }
    if (gKeys.pressed & KEY_B) {
        screen->back = 1;
    } else {
        u32 keys = gKeys.held;

        if ((keys & KEY_UP) && screen->picture.y > min) {
            screen->picture.y -= screen->picture.speed;
            moved = 1;
            if (screen->picture.y < min) {
                screen->picture.y = min;
            }
            screen->picture.heldFrames++;
        } else if ((keys & KEY_DOWN) && screen->picture.y < max) {
            screen->picture.y += screen->picture.speed;
            if (screen->picture.y > max) {
                screen->picture.y = max;
            }
            screen->picture.heldFrames++;
            moved = 1;
        } else {
            screen->picture.speed = 1;
            screen->picture.heldFrames = 0;
        }
    }
    if (screen->picture.heldFrames > 10) {
        int speed = screen->picture.speed;

        screen->picture.heldFrames = 0;
        screen->picture.speed = speed + 1;
        if (screen->picture.speed > 14) {
            screen->picture.speed = 14;
        }
    }
    if (moved == 1) {
        Ov015_SetScrollValue(screen->bar, screen->picture.y);
    }
}
#define ROW ((int)((u32)i + (y >> 3)))
#define ROWS_ON_SCREEN 20

/* Scrolls the message and copies the rows of tiles that came into view. */
int Ov015_UpdateMessage(SpriteManager *manager, Sprite **out) {
    PcMailList *screen = &pc_mail_list;
    int used = 0;
    int oldY, i, y, slot;
    char *tiles;
    char *vram;

    REG_DB_BG0OFS = ((unsigned)(screen->picture.y - LIST_TOP) & 511) << 16;
    if (Ov015_CanScroll(screen->bar) == 1) {
        used += Ov015_UpdateScrollBar(screen->bar, manager, out);
        oldY = screen->picture.y;
        if (oldY != Ov015_GetScrollValue(screen->bar)) {
            screen->picture.oldY = oldY;
            screen->picture.y = Ov015_GetScrollValue(screen->bar);
        }
    }
    y = screen->picture.y;
    if (screen->picture.oldY != y) {
        i = 0;
        while (1) {
            /* A row equal to height is outside the allocation. */
            if (ROW >= screen->picture.height) {
                break;
            }
            slot = (u32)ROW & 31;
            if (ROW != screen->picture.rows[slot]) {
                tiles = screen->picture.tiles;
                vram = (char *)Vram_GetBankBaseCD();
                Copy32(tiles + (screen->picture.width * ROW << 6),
                    vram + ((screen->picture.width * (ROW & 31) << 6) + TILE_SIZE_256),
                    screen->picture.width << 6);
                screen->picture.rows[slot] = ROW;
            }
            if (++i >= ROWS_ON_SCREEN) {
                break;
            }
        }
    }
    return used;
}
