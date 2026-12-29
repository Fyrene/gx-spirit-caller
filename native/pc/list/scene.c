/* The mail screen: the list of the messages, the text of the chosen one, and the way between them.
 *
 * Main keeps the last 80 messages, six bytes each: which one it is, who sent it, and whether the
 * player has seen it. The subjects and texts are in /Mail. The list is overlay 5's, a tree without
 * branches whose item n is message n, the newest one first.
 *
 * On the lower screen BG0 shows the list or a message and BG1 the title. A message is a picture as
 * high as its text; the map repeats every 32 rows of tiles, and while the text scrolls, the rows
 * that come into view are copied to video memory.
 */
#include "mail.h"
#include "story_scene.h"
#include <nitro/os_cache.h>

char gOv015_PathAcademyUe[] = "/Map/Academy_Ue.LZ5bg";
char gOv015_PathTutorialBg[] = "/DataRoom/tutorial.LZ5bg";
char gOv015_PathPuzzleBg[] = "/DataRoom/puzzle.LZ5bg";
char gOv015_PathNormalBg[] = "/DataRoom/normal.LZ5bg";
char gOv015_PathMailUe[] = "/Mail/Mail_Ue.LZ5bg";
char gOv015_PathDetailBarBg[] = "/DataRoom/detail_bar.LZ5bg";

/* The two pages come and go in turn. */
enum {
    PAGE_LIST_COMES = 1, PAGE_LIST, PAGE_LIST_GOES, PAGE_MESSAGE_COMES, PAGE_MESSAGE,
    PAGE_MESSAGE_GOES
};
/* Texts of the game. */
enum { TEXT_NO_MAIL = 0x6ff };

/* The list, in pixels. */
#define LIST_LEFT 12
#define LIST_TOP 36
#define LIST_BOTTOM 187
#define LIST_HEIGHT (LIST_BOTTOM - LIST_TOP)
#define BAR_X 228

#define SCREEN_FADE FRAMES(20)
#define PAGE_FADE FRAMES(16)
#define FULL_WEIGHT 31              /* of a layer that is mixed with others */

#define SET_PLANES(reg, planes) (reg) = ((reg) & ~PLANES_MASK) | PLANES(planes)

extern int gGxDmaChannel;           /* the DMA channel for video memory; -1: copy without DMA */
void Vram_BeginSubBgPaletteLoad(void);           /* before and after GXS_LoadBGExtPltt */
void Vram_EndSubBgPaletteLoad(void);

/* Where the tiles and the maps of the main engine start, in steps of 0x10000. */
static inline void setCharOffset(int offset) {
    REG_DISPCNT = (REG_DISPCNT & ~0x07000000) | (offset << 24);
}

static inline void setScreenOffset(int offset) {
    REG_DISPCNT = (REG_DISPCNT & ~0x38000000) | (offset << 27);
}

static const u16 buttonCells[] = {0, 1};
static const Area cursorArea = { 7, LIST_TOP, 224, LIST_BOTTOM };
static const TileArea wholeScreen = { 0, 0, 32, 24 };
static const TileArea titleArea = { 0, 1, 28, 2 };
static const u16 textColours[] = {
    0x4210, 0x7c00, 0x001f, 0x7c1f, 0x03e0, 0x7fe0, 0x03ff, 0x7fff
};

/* Writes "You have no mail." in the place of the list. */
void Ov015_DrawNoMail(void) {
    char *text = GameText_Get(TEXT_NO_MAIL);
    int x = Text_GetWidth(text, 14);
    TileArea area = wholeScreen;
    char *tiles = (char *)Vram_GetBankBaseCD();

    Text_InitArea(&gTextState, area.width, area.height);
    Fill32(0, tiles, (area.width * area.height + 1) * TILE_SIZE);
    if (x >= 206) {
        x = 16;
    } else {
        x = ((208 - x) >> 1) + LIST_LEFT;
    }
    Text_SetColours(15, 1);
    Text_DrawWithOutline(&gTextState, text, tiles + TILE_SIZE, x, 104, 14);
    Ov015_WriteMap(SUB_BG0, &area, 1, 15);
}

void Ov015_OnReturnButton(int state) {
    (void)state;
    pc_mail_list.back = 1;
}

/* A touch of a row that is wholly on the screen: chooses it, or opens it if it is chosen. */
void Ov015_OnRowTouched(int id, ScrollBarArea *row) {
    PcMailList *screen = &pc_mail_list;
    int rowHeight = Ov005_GetRowHeight(pc_mail_list.list);
    int index = 0;

    if (rowHeight > 0) {
        index = (row->top - LIST_TOP) / rowHeight;
    }
    if (screen->page != PAGE_LIST) {
        return;
    }
    if (row->bottom - row->top < rowHeight) {
        return;
    }
    if (index == screen->cursor.row) {
        screen->next = 1;
    } else {
        Ov015_SetCursorRow(&screen->cursor, index);
        screen->chosen = id;
        PLAY_SOUND(SOUND_CURSOR);
    }
}

int Ov015_OnListScrolled(void) {
    return PLAY_SOUND(SOUND_CURSOR);
}

/* Moves and draws the list, its scroll bar and the cursor. Except while the player moves the
 * scroll bar, the list stops at whole rows. Returns the number of sprites, like the next ones. */
int Ov015_UpdateList(SpriteManager *manager, Sprite **out) {
    PcMailList *screen = &pc_mail_list;
    int used = 0;
    int target, height, rest;
    int x, y;

    if (pc_mail_list.file != 0) {
        Ov005_SendTreeListScroll(screen->list);
        used += Ov015_UpdateScrollBar(screen->bar, manager, out);
        target = Ov015_GetScrollValue(screen->bar);
        if (screen->bar->base.action != SCROLL_NONE) {
            screen->redraw = 1;
        } else if (screen->list->direction == LIST_STILL) {
            height = Ov005_GetRowHeight(screen->list);
            if (height > 0) {
                rest = target % height;
                if (rest >= (height >> 1)) {
                    target += height;
                    screen->redraw = 1;
                    target -= rest;
                } else if (rest > 0) {
                    target -= rest;
                    screen->redraw = 1;
                }
                Ov015_SetScrollValue(screen->bar, target);
            }
        }
        Ov005_SetTreeListPosition(screen->list, 0, target);
        if (screen->redraw == 1) {
            screen->redraw = 0;
            Ov005_DrawTreeList(screen->list);
            Ov005_WriteTreeListMap(screen->list);
        }
        rest = Ov005_UpdateTreeList(screen->list, ONE_FRAME, manager, out);
        used += screen->list->spriteCount;
        if (rest == 1) {
            Ov005_GetTreeListPosition(screen->list, &x, &y);
            Ov015_SetScrollValue(screen->bar, y);
            screen->redraw = 1;
        }
        if (screen->findCursor == 1 && !screen->redraw) {
            height = Ov005_GetVisibleRowCount(screen->list);
            for (target = 0; target < height; target++) {
                if (screen->chosen == Ov005_GetItemInRow(screen->list, target)) {
                    Ov015_SetCursorRow(&screen->cursor, target);
                    break;
                }
            }
            screen->findCursor = 0;
        }
        Ov015_SetCursorRange(&screen->cursor, 0, Ov005_CountShownItems(screen->tree, 1) - 1);
        used += Ov015_UpdateCursor(&screen->cursor, ONE_FRAME, manager, out);
    }
    return used;
}

/* The keys while the list is shown. At the ends of the window, up and down move the list. */
void Ov015_ReadListKeys(void) {
    PcMailList *screen = &pc_mail_list;
    int keys;

    if (pc_mail_list.file != 0) {
        if (!(screen->cursor.state == CURSOR_STILL && screen->list->direction == LIST_STILL)) {
            return;
        }
        keys = gKeys.pressed;
        if (keys & KEY_B) {
            screen->back = 1;
            return;
        }
        if (keys & KEY_A) {
            screen->next = 1;
            return;
        }
        keys = gKeys.repeated;
        if (keys & KEY_UP) {
            if (screen->cursor.row >= 0) {
                if (Ov015_MoveCursorUp(&screen->cursor)) {
                    return;
                }
                Ov005_ScrollTreeListUp(screen->list, FRAMES(8));
                return;
            }
        }
        if (keys & KEY_DOWN) {
            int row = screen->cursor.row;

            if (row < Ov005_CountShownItems(screen->tree, 1) - 1) {
                if (Ov015_MoveCursorDown(&screen->cursor)) {
                    return;
                }
                Ov005_ScrollTreeListDown(screen->list, FRAMES(8));
            }
        }
    } else {
        if (gKeys.pressed & KEY_B) {
            screen->back = 1;
        }
    }
}

/* Draws the list while it goes: without the cursor, and it does not scroll with the bar. */
int Ov015_DrawList(SpriteManager *manager, Sprite **out) {
    PcMailList *screen = &pc_mail_list;
    int used = 0;

    if (pc_mail_list.file != 0) {
        Ov005_SendTreeListScroll(screen->list);
        used += Ov015_UpdateScrollBar(screen->bar, manager, out);
        if (screen->redraw == 1) {
            screen->redraw = 0;
            Ov005_DrawTreeList(screen->list);
            Ov005_WriteTreeListMap(screen->list);
        }
        Ov005_UpdateTreeList(screen->list, ONE_FRAME, manager, out);
        used += screen->list->spriteCount;
    }
    return used;
}

/* Fades BG0 and the sprites of the lower screen into the background, BG3; 1 at the end. */
int Ov015_FadeLayerOut(int time) {
    PcMailList *screen = &pc_mail_list;
    int fade = pc_mail_list.fade - time;

    pc_mail_list.fade = fade;
    if (fade < 0) {
        screen->fade = 0;
    }
    {
        int weight = screen->fade * FULL_WEIGHT / screen->fadeLength;

        G2x_SetBlendAlpha_((u16 *)&REG_DB_BLDCNT, PLANE_BG0 | PLANE_OBJ, PLANE_BG3, weight,
            FULL_WEIGHT - weight);
    }
    if (screen->fade == 0) {
        screen->fadeLength = 0;
        return 1;
    }
    return 0;
}

/* The other way round. */
int Ov015_FadeLayerIn(int time) {
    PcMailList *screen = &pc_mail_list;
    int fade = pc_mail_list.fade - time;

    pc_mail_list.fade = fade;
    if (fade < 0) {
        screen->fade = 0;
    }
    {
        int weight = screen->fade * FULL_WEIGHT / screen->fadeLength;

        G2x_SetBlendAlpha_((u16 *)&REG_DB_BLDCNT, PLANE_BG0 | PLANE_OBJ, PLANE_BG3,
            FULL_WEIGHT - weight, weight);
    }
    if (screen->fade != 0) {
        return 0;
    }
    REG_DB_BLDCNT = 0;
    screen->fadeLength = 0;
    return 1;
}

/* Clears everything, sets both screens up and makes the list. */
int Ov015_StartMail(void) {
    PcMailList *screen = &pc_mail_list;
    *screen = (PcMailList){0};
    pc_bind_card_tables(&screen->gameText);
    screen->gameText.language = gSave.language;
    Screen_Reset();
    GX_SetBankForLCDC(VRAM_ALL_BANKS);
    MIi_CpuClearFast(0, ALL_VRAM, ALL_VRAM_SIZE);
    GX_DisableBankForLCDC();
    Text_LoadHalfWidthFonts(15);
    REG_POWCNT1 |= LCD_SWAP;

    MIi_CpuClearFast(ATTR0_HIDDEN, MAIN_OAM, OAM_SIZE);
    MIi_CpuClearFast(0, BG_PALETTE(0), PALETTES_SIZE);
    GX_SetBankForBG(VRAM_A);
    setCharOffset(0);
    setScreenOffset(0);
    GX_SetBankForOBJ(VRAM_E | VRAM_F);
    GX_SetBankForBGExtPltt(VRAM_G);
    GX_SetGraphicsMode(1, 0, 0);
    REG_BG3CNT = (REG_BG3CNT & BGCNT_KEEP) | (BG_MAP(7) | BG_256_COLOURS | BG_TILES(1));
    REG_DISPCNT = (REG_DISPCNT & ~SPRITE_MAPPING_MASK) | 0x10;
    SpriteList_Create(ENGINE_MAIN);
    NNS_G2dInitOamManagerModule();
    G2d_ReserveSpriteSlots(&pc_mail_list.spriteLists[0].manager, 0, 128, 0);

    MIi_CpuClearFast(ATTR0_HIDDEN, SUB_OAM, OAM_SIZE);
    MIi_CpuClearFast(0, DB_BG_PALETTE(0), PALETTES_SIZE);
    GX_SetBankForSubBG(VRAM_C);
    GX_SetBankForSubOBJ(VRAM_D);
    GX_SetBankForSubBGExtPltt(VRAM_H);
    REG_DB_BG0CNT = (REG_DB_BG0CNT & BGCNT_KEEP) | (BG_MAP(13) | BG_TILES(4));
    REG_DB_BG1CNT = (REG_DB_BG1CNT & BGCNT_KEEP) | (BG_MAP(15) | BG_TILES(0));
    REG_DB_BG2CNT = (REG_DB_BG2CNT & BGCNT_KEEP) | (BG_MAP(31) | BG_256_COLOURS | BG_TILES(2));
    REG_DB_BG3CNT = (REG_DB_BG3CNT & BGCNT_KEEP) | (BG_MAP(31) | BG_256_COLOURS | BG_TILES(2));
    SpriteList_Create(ENGINE_SUB);
    REG_DB_DISPCNT = (REG_DB_DISPCNT & ~SPRITE_MAPPING_MASK) | SPRITE_MAPPING_1D_128K;
    NNS_G2dInitOamManagerModule();
    G2d_ReserveSpriteSlots(&pc_mail_list.spriteLists[1].manager, 0, 128, 1);

    pc_start_mail_list();
    Ov015_ClearButton(&screen->button);
    if (screen->file) {
        screen->list->levels = 1;
        Ov005_SetTouchCallback(screen->list, Ov015_OnRowTouched);
        Ov005_SetScrollCallback(screen->list, Ov015_OnListScrolled);
    }
    return 1;
}

/* Loads the pictures, places scroll bar, button and cursor, and draws both screens. */
int Ov015_LoadMailGraphics(void) {
    PcMailList *screen = &pc_mail_list;
    int oldChannel;
    int j;
    pc_load_mail_sprites();
    Ov015_SetButtonCells(&screen->button, screen->animations, buttonCells);
    Ov015_SetButtonArea(&screen->button, BAR_X, 4, 24, 24);
    Ov015_SetButtonCallback(&screen->button, Ov015_OnReturnButton, CALL_ON_RELEASE);
    Ov015_SetButtonKind(&screen->button, BUTTON_PUSH);
    if (screen->file != 0) {
        Area area = cursorArea;

        Ov015_InitCursor(&screen->cursor, screen->animations, screen->sequences[0]);
        Ov015_SetCursorArea(&screen->cursor, &area);
        screen->cursor.disabled = 0;
    }
    Ov015_LoadBackground(MAIN_BG3, 1, BG_FILE_MAIL);
    if (screen->file != 0) {
        Ov005_ReadTreeRows(screen->list);
        Ov005_DrawTreeList(screen->list);
        Ov005_WriteTreeListMap(screen->list);
    } else {
        Ov015_DrawNoMail();
    }
    {
        TileArea area = titleArea;

        Ov015_DrawTitle(TITLE_MAIL, SUB_BG1, &area, 1, 1);
    }

    /* The same picture on two layers: BG2 covers what the list has outside its window. */
    Ov015_LoadBackground(SUB_BG2, 1, BG_FILE_NORMAL);
    Ov015_LoadBackground(SUB_BG3, 1, BG_FILE_NORMAL);
    REG_DB_WININ = (REG_DB_WININ & ~0x3f)
        | (PLANE_BG0 | PLANE_BG1 | PLANE_BG3 | PLANE_OBJ | WINDOW_EFFECTS);
    REG_DB_WINOUT = (REG_DB_WINOUT & ~0x3f)
        | (PLANE_BG0 | PLANE_BG1 | PLANE_BG2 | PLANE_BG3 | PLANE_OBJ);
    REG_DB_WIN0H = WINDOW_LIMITS(4, BAR_X);
    REG_DB_WIN0V = WINDOW_LIMITS(LIST_TOP, LIST_BOTTOM);
    REG_DB_DISPCNT = (REG_DB_DISPCNT & ~WINDOWS_MASK) | WINDOW_0_ON;
    Palette_MakeGradient(DB_BG_PALETTE(1), 0x3ff, 0x1f);
    if (screen->file == 0) {
        Palette_MakeGradient(DB_BG_PALETTE(15), 0x7fff, 0x421);
    }
    {
        u16 palette[16];

        oldChannel = gGxDmaChannel;
        gGxDmaChannel = -1;
        Vram_BeginSubBgPaletteLoad();
        for (j = 0; j < 8; j++) {
            Palette_MakeGradient(palette, textColours[j], 0);
            DC_FlushRange(palette, PALETTE_SIZE);
            GXS_LoadBGExtPltt(palette, 0x100 + j * PALETTE_SIZE, PALETTE_SIZE);
        }
    }
    Vram_EndSubBgPaletteLoad();
    gGxDmaChannel = oldChannel;

    pc_mail_list.fadeLength = SCREEN_FADE;
    pc_mail_list.fade = SCREEN_FADE;
    GXx_SetMasterBrightness_(REG_MASTER_BRIGHT, -16);
    GXx_SetMasterBrightness_(REG_DB_MASTER_BRIGHT, -16);
    screen->bar->disabled = 1;
    screen->cursor.disabled = 1;
    return 1;
}

/* Both screens come out of black. */
int Ov015_FadeMailIn(void) {
    PcMailList *screen = &pc_mail_list;
    int done = 0;
    Sprite *out;
    int counts[2] = { 0, 0 };
    int i;
    int brightness;

    for (i = 0; i < 2; i++) {
        NNS_G2dApplyOamManagerToHW(&pc_mail_list.spriteLists[i].manager);
        NNS_G2dResetOamManagerBuffer(&pc_mail_list.spriteLists[i].manager);
    }
    out = screen->spriteLists[0].sprites;   /* no use, but the function needs it to match */
    out = screen->spriteLists[1].sprites;
    counts[1] += Ov015_UpdateList(&screen->spriteLists[1].manager, &out);
    counts[1] += Ov015_UpdateButton(&screen->button, &screen->spriteLists[1].manager, &out);
    for (i = 0; i < 2; i++) {
        if (counts[i] > 0) {
            NNS_G2dEntryOamManagerOam(&screen->spriteLists[i].manager,
                screen->spriteLists[i].sprites, (u16)counts[i]);
        }
    }
    SET_PLANES(REG_DISPCNT, PLANE_BG3 | PLANE_OBJ);
    SET_PLANES(REG_DB_DISPCNT, PLANE_BG0 | PLANE_BG1 | PLANE_BG2 | PLANE_BG3 | PLANE_OBJ);
    REG_DB_BG0CNT = (REG_DB_BG0CNT & ~BGCNT_PRIORITY) | 2;
    REG_DB_BG1CNT = (REG_DB_BG1CNT & ~BGCNT_PRIORITY);
    REG_DB_BG2CNT = (REG_DB_BG2CNT & ~BGCNT_PRIORITY) | 1;
    REG_DB_BG3CNT = (REG_DB_BG3CNT & ~BGCNT_PRIORITY) | 3;
    GX_DispOn();
    REG_DB_DISPCNT |= DISPLAY_ON;

    screen->fade -= ONE_FRAME;
    if (screen->fade < 0) {
        screen->fade = 0;
    }
    brightness = -(screen->fade * 16) / screen->fadeLength;
    GXx_SetMasterBrightness_(REG_MASTER_BRIGHT, brightness);
    GXx_SetMasterBrightness_(REG_DB_MASTER_BRIGHT, brightness);
    if (screen->fade == 0) {
        GXx_SetMasterBrightness_(REG_MASTER_BRIGHT, 0);
        GXx_SetMasterBrightness_(REG_DB_MASTER_BRIGHT, 0);
        screen->bar->disabled = 0;
        screen->cursor.disabled = 0;
        screen->page = PAGE_LIST;
        done = 1;
    }
    return done;
}

/* Runs until the player leaves the list: drawing, keys, and the way from page to page. */
int Ov015_UpdateMail(void) {
    int left = 0;
    PcMailList *screen = &pc_mail_list;
    int nextPage = pc_mail_list.page;
    int i;
    Sprite *out;
    int counts[2] = { 0, 0 };

    for (i = 0; i < 2; i++) {
        NNS_G2dApplyOamManagerToHW(&pc_mail_list.spriteLists[i].manager);
        NNS_G2dResetOamManagerBuffer(&pc_mail_list.spriteLists[i].manager);
    }
    out = screen->spriteLists[0].sprites;   /* no use, but the function needs it to match */
    out = screen->spriteLists[1].sprites;
    switch (screen->page) {
    case PAGE_LIST:
        counts[1] += Ov015_UpdateList(&screen->spriteLists[1].manager, &out);
        break;
    case PAGE_LIST_GOES:
        if (Ov015_FadeLayerOut(ONE_FRAME) == 1) {
            int id = Ov005_GetItemInRow(screen->list, screen->cursor.row);
            PcMailEntry *mail = Mail_Get(id - 1);

            screen->listScroll = Ov015_GetScrollValue(screen->bar);
            mail->flags |= MAIL_READ | MAIL_LISTED;
            SET_PLANES(REG_DB_DISPCNT, PLANE_BG1 | PLANE_BG2 | PLANE_BG3 | PLANE_OBJ);
            Ov015_OpenMail(id, &screen->picture.tiles);
            counts[1] += Ov015_UpdateMessage(&screen->spriteLists[1].manager, &out);
            screen->next = 1;
        } else {
            counts[1] += Ov015_DrawList(&screen->spriteLists[1].manager, &out);
        }
        break;
    case PAGE_MESSAGE_COMES:
        SET_PLANES(REG_DB_DISPCNT, PLANE_BG0 | PLANE_BG1 | PLANE_BG2 | PLANE_BG3 | PLANE_OBJ);
        counts[1] += Ov015_UpdateMessage(&screen->spriteLists[1].manager, &out);
        if (Ov015_FadeLayerIn(ONE_FRAME) == 1) {
            screen->next = 1;
        }
        break;
    case PAGE_MESSAGE:
        counts[1] += Ov015_UpdateMessage(&screen->spriteLists[1].manager, &out);
        break;
    case PAGE_MESSAGE_GOES:
        if (Ov015_FadeLayerOut(ONE_FRAME) == 1) {
            Ov015_SetScrollRange(screen->bar, 0, Ov015_GetListScrollMax());
            Ov015_SetScrollValue(screen->bar, screen->listScroll);
            SET_PLANES(REG_DB_DISPCNT, PLANE_BG1 | PLANE_BG2 | PLANE_BG3 | PLANE_OBJ);
            Ov015_CloseMail(&screen->picture.tiles);
            counts[1] += Ov015_UpdateList(&screen->spriteLists[1].manager, &out);
            screen->next = 1;
        } else {
            counts[1] += Ov015_UpdateMessage(&screen->spriteLists[1].manager, &out);
        }
        break;
    case PAGE_LIST_COMES:
        SET_PLANES(REG_DB_DISPCNT, PLANE_BG0 | PLANE_BG1 | PLANE_BG2 | PLANE_BG3 | PLANE_OBJ);
        counts[1] += Ov015_UpdateList(&screen->spriteLists[1].manager, &out);
        if (Ov015_FadeLayerIn(ONE_FRAME) == 1) {
            screen->next = 1;
        }
        break;
    }
    counts[1] += Ov015_UpdateButton(&screen->button, &screen->spriteLists[1].manager, &out);
    for (i = 0; i < 2; i++) {
        if (counts[i] > 0) {
            NNS_G2dEntryOamManagerOam(&screen->spriteLists[i].manager,
                screen->spriteLists[i].sprites, (u16)counts[i]);
        }
    }

    if (Touch_IsHeld() == 0) {
        switch (screen->page) {
        case PAGE_LIST:
            Ov015_ReadListKeys();
            break;
        case PAGE_MESSAGE:
            Ov015_ReadMessageKeys();
            break;
        }
    }
    if (screen->back == 1) {
        screen->back = 0;
        switch (screen->page) {
        case PAGE_LIST:
            screen->page = PAGE_LIST_GOES;
            PLAY_SOUND(SOUND_RETURN);
            left = 1;
            pc_mail_list.fade = pc_mail_list.fadeLength = SCREEN_FADE;
            screen->bar->disabled = 1;
            screen->cursor.disabled = 1;
            break;
        case PAGE_MESSAGE:
            PLAY_SOUND(SOUND_RETURN);
            screen->next = 1;
            break;
        }
    }
    if (screen->next == 1) {
        screen->next = 0;
        switch (screen->page) {
        case PAGE_LIST:
            screen->bar->disabled = 1;
            screen->cursor.disabled = 1;
            PLAY_SOUND(SOUND_DECIDE);
            pc_mail_list.fadeLength = PAGE_FADE;
            pc_mail_list.fade = PAGE_FADE;
            nextPage = PAGE_LIST_GOES;
            break;
        case PAGE_LIST_GOES:
            pc_mail_list.fadeLength = PAGE_FADE;
            pc_mail_list.fade = PAGE_FADE;
            nextPage = PAGE_MESSAGE_COMES;
            break;
        case PAGE_MESSAGE_COMES:
            screen->bar->disabled = 0;
            nextPage = PAGE_MESSAGE;
            break;
        case PAGE_MESSAGE:
            screen->bar->disabled = 1;
            pc_mail_list.fadeLength = PAGE_FADE;
            pc_mail_list.fade = PAGE_FADE;
            nextPage = PAGE_MESSAGE_GOES;
            break;
        case PAGE_MESSAGE_GOES:
            pc_mail_list.fadeLength = PAGE_FADE;
            pc_mail_list.fade = PAGE_FADE;
            nextPage = PAGE_LIST_COMES;
            break;
        case PAGE_LIST_COMES:
            screen->bar->disabled = 0;
            screen->cursor.disabled = 0;
            nextPage = PAGE_LIST;
            break;
        }
    }
    pc_tick_mail_icon();
    screen->page = nextPage;
    return left;
}

/* Both screens go to black. */
int Ov015_FadeMailOut(void) {
    PcMailList *screen = &pc_mail_list;
    int done = 0;
    Sprite *out;
    int counts[2] = { 0, 0 };
    int i;
    int brightness;

    for (i = 0; i < 2; i++) {
        NNS_G2dApplyOamManagerToHW(&pc_mail_list.spriteLists[i].manager);
        NNS_G2dResetOamManagerBuffer(&pc_mail_list.spriteLists[i].manager);
    }
    out = screen->spriteLists[0].sprites;   /* no use, but the function needs it to match */
    out = screen->spriteLists[1].sprites;
    counts[1] += Ov015_UpdateList(&screen->spriteLists[1].manager, &out);
    counts[1] += Ov015_UpdateButton(&screen->button, &screen->spriteLists[1].manager, &out);
    for (i = 0; i < 2; i++) {
        if (counts[i] > 0) {
            NNS_G2dEntryOamManagerOam(&screen->spriteLists[i].manager,
                screen->spriteLists[i].sprites, (u16)counts[i]);
        }
    }
    screen->fade -= ONE_FRAME;
    if (screen->fade < 0) {
        screen->fade = 0;
    }
    brightness = -16 - -(screen->fade * 16) / screen->fadeLength;
    GXx_SetMasterBrightness_(REG_MASTER_BRIGHT, brightness);
    GXx_SetMasterBrightness_(REG_DB_MASTER_BRIGHT, brightness);
    if (screen->fade == 0) {
        SET_PLANES(REG_DISPCNT, 0);
        GXx_SetMasterBrightness_(REG_MASTER_BRIGHT, -16);
        SET_PLANES(REG_DB_DISPCNT, 0);
        GXx_SetMasterBrightness_(REG_DB_MASTER_BRIGHT, -16);
        done = 1;
    }
    return done;
}

/* Frees the list and the files. */
int Ov015_FinishMail(void) {
    if (pc_mail_list.picture.tiles)
        Ov015_CloseMail(&pc_mail_list.picture.tiles);
    pc_finish_mail_list();
    SpriteList_Free(ENGINE_MAIN);
    SpriteList_Free(ENGINE_SUB);
    Text_FreeFonts();
    return 1;
}

/* Runs the current step; returns 1 after the last one. */
int Ov015_RunMailScene(void) {
    SceneStep step = gOv015_MailSteps[gSharedState.step];

    if (step != 0) {
        if (step() != 0) {
            gSharedState.step++;
        }
        return 0;
    }
    return 1;
}
