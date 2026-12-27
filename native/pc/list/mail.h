#pragma once
#include "game/ov005_core.h"
#include "save/mail.h"
#include "cell_set.h"
#include "game/ov015_core.h"
#include "card_storage.h"
typedef struct {
    u16 width, height;
    short rows[32], y, oldY;
    u16 speed, heldFrames;
    char *tiles;
} MessagePicture;
void Ov015_OpenMail(int id, char **tiles);
void Ov015_CloseMail(char **tiles);
void Ov015_ReadMessageKeys(void);
int Ov015_UpdateMessage(SpriteManager *manager, Sprite **out);

enum { ICON_NEW, ICON_OPENED, ICON_CLOSED, ICONS };
typedef struct {
    int subjectOffset, subjectSize;
    int textOffset, textSize;
} MailIndex;
typedef struct {
    Tree *tree;
    TreeList *list;
    TreeFile *file;
    MailIndex *index;
    char *subjects;
    AnimationBank *animations;
    CellBank *cells;
    CellAnimation *sequences[6], *newIcon;
    PcCellParts icons[ICONS];
    void *loaded[2];
    RangeScrollBar *bar;
    MessagePicture picture;
    DuelCardTables gameText;
    int back, redraw, findCursor, next;
    int page, chosen, fadeLength, fade, listScroll;
    SpriteList spriteLists[2];
    Cursor cursor;
    TouchButton button;
} PcMailList;

extern PcMailList pc_mail_list;
void pc_start_mail_list(void);
void pc_load_mail_sprites(void);
void pc_tick_mail_icon(void);
void pc_finish_mail_list(void);
char *Ov015_GetSubject(int message);
int Ov015_ReadMessage(int message, void *dest);
int Ov015_InsertPlayerName(char *dest, const char *src);
char *Ov015_GetMailRow(int id, int *newIcon, int *letterIcon);
int Ov015_GetListScrollMax(void);
