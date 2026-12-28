/* EUR ov015_mail.cpp. The list owns the flat tree and its two NitroFS
 * files. The mailbox itself remains in the save shared with the story. */
#include "mail.h"
#include "resources.h"
#include "cell_oam.h"
#include <nitro/fs.h>
#include <stdlib.h>
#include <string.h>
extern int File_Read(void *, void *, int);
_Static_assert(sizeof(MailIndex) == 16 && sizeof(PcMailEntry) == 6, "EUR mail records");
PcMailList pc_mail_list;
static const ScrollBarArea listArea = {12, 36, 220, 187};

/* Ov015_GetMailPath uses the same JEGFIS substitution as card.c. */
static void Ov015_LoadSubjects(MailIndex **index, char **subjects) {
    *index = File_Load("/Mail/Mail_Indx_#.bin", 4, 0);
    *subjects = File_Load("/Mail/Mail_Subject_#.bin", 4, 0);
}

static const MailIndex *entry(int message) {
    if (!pc_mail_list.index || (unsigned)message >= duel_block_length(pc_mail_list.index) / sizeof(MailIndex))
        return NULL;
    return &pc_mail_list.index[message];
}

char *Ov015_GetSubject(int message) {
    const MailIndex *row = entry(message);
    if (!row || !pc_mail_list.subjects || !row->subjectSize)
        return NULL;
    if (row->subjectOffset < 0 || row->subjectSize < 0 ||
        (size_t)row->subjectOffset + row->subjectSize > duel_block_length(pc_mail_list.subjects))
        abort();
    char *subject = pc_mail_list.subjects + row->subjectOffset;
    if (!memchr(subject, 0, row->subjectSize)) abort();
    return subject;
}

int Ov015_ReadMessage(int message, void *dest) {
    const MailIndex *row = entry(message);
    if (!row) return 0;
    int size = row->textSize;
    if (size < 0 || row->textOffset < 0) abort();
    if (!dest || !size) return size;
    _Alignas(void *) unsigned char file[0x48];
    FS_InitFile(file);
    if (!card_open_localized(file, "/Mail/Mail_Text_#.bin") || !FS_SeekFile(file, row->textOffset, 0) ||
        File_Read(file, dest, size) != size || !FS_CloseFile(file) || !memchr(dest, 0, size))
        abort();
    return size;
}

int Ov015_InsertPlayerName(char *dest, const char *src) {
    int length = 0;
    while (*src) {
        if (gSave.language == LANGUAGE_JAPANESE && (*src & 0x80)) {
            if (!src[1]) abort();
            if (dest) {
                dest[0] = src[0];
                dest[1] = src[1];
                dest += 2;
            }
            src += 2;
            length += 2;
        } else if (src[0] == '^' && src[1] == 'p') {
            int nameLength = (int)strlen(gSave.name);
            if (dest) {
                memcpy(dest, gSave.name, nameLength);
                dest += nameLength;
            }
            length += nameLength;
            src += 2;
        } else {
            if (dest) *dest++ = *src;
            src++;
            length++;
        }
    }
    return length;
}

char *Ov015_GetMailRow(int id, int *newIcon, int *letterIcon) {
    if (!id) return NULL;
    PcMailEntry *mail = Mail_Get(id - 1);
    if (!mail) abort();
    if (newIcon) *newIcon = mail->flags & MAIL_DAY ? ICON_NEW : NO_ICON;
    if (letterIcon) *letterIcon = mail->flags & MAIL_READ ? ICON_OPENED : ICON_CLOSED;
    return Ov015_GetSubject(mail->kind);
}

int Ov015_GetListScrollMax(void) {
    int rowHeight = Ov005_GetRowHeight(pc_mail_list.list);
    int rows = Ov005_CountShownItems(pc_mail_list.tree, 1);
    int max = rowHeight * rows - (listArea.bottom - listArea.top);
    return max < 0 ? 0 : max + rowHeight - max % rowHeight;
}

/* The list portion of Ov015_StartMail. The scene installs its own callbacks. */
void pc_start_mail_list(void) {
    PcMailList *screen = &pc_mail_list;
    if (screen->index || pc_mail.count > MAIL_CAPACITY) abort();
    Ov015_LoadSubjects(&screen->index, &screen->subjects);
    screen->tree = &gOv005_Tree;
    screen->list = &gOv005_TreeList;
    Ov005_ClearTree(screen->tree);
    screen->bar = &gOv015_ScrollBar;
    Ov015_ClearScrollBar(screen->bar);
    int count = pc_mail.count;
    if (!count) return;
    screen->file = Ov005_MakeFlatTree(screen->tree, count);
    if (!screen->file) abort();
    for (int i = 1; i <= count; i++) {
        PcMailEntry *mail = Mail_Get(i - 1);
        if (!mail || !Ov015_GetSubject(mail->kind)) abort();
        Ov005_SetItemValue(screen->tree, i, mail->kind, mail->extra);
        Ov005_SetItemState(screen->tree, i, ITEM_SHOWN);
        if (mail->flags & MAIL_DAY) Ov005_SetItemState(screen->tree, i, ITEM_NEW);
        mail->flags |= MAIL_LISTED;
    }
    Ov005_InitTreeList(screen->list, screen->tree, &listArea, 0, 15, Ov015_GetMailRow);
}

/* EUR DataRoom parts: the first icon is a NANR sequence, the other
 * two are NCER cell indices. All three borrow the same bank. */
static void set_icon(int slot, unsigned index) {
    if (!pc_bank_cell(pc_mail_list.animations, index, &pc_mail_list.icons[slot]))
        abort();
}

void pc_load_list_parts(AnimationBank **animations, CellBank **cells, CellAnimation **sequences,
                        void **loaded) {
    static const SpriteFiles files = {
        "/DataRoom/parts.LZncer", "/DataRoom/parts.LZnanr",
        "/DataRoom/parts.LZncgr", "/DataRoom/parts.LZnclr"
    };
    pc_load_cell_set(animations, cells, sequences, 6, 0, 0, ENGINE_SUB, &files, 0, 512, loaded);
}

void pc_load_mail_sprites(void) {
    static const unsigned spacing[LANGUAGES] = {20, 20, 19, 20, 24, 24};
    static const unsigned sequence[LANGUAGES] = {1, 1, 2, 3, 4, 5};
    PcMailList *screen = &pc_mail_list;
    if (screen->animations || gSave.language >= LANGUAGES) abort();
    pc_load_list_parts(&screen->animations, &screen->cells, screen->sequences, screen->loaded);
    if (!screen->file) return;
    screen->newIcon = screen->sequences[sequence[gSave.language]];
    if (!screen->newIcon) abort();
    CellAnimation_SetActive(screen->newIcon, 1);
    set_icon(ICON_NEW, screen->newIcon->cell);
    set_icon(ICON_OPENED, 50);
    set_icon(ICON_CLOSED, 49);
    Ov005_SetTreeListIcons(screen->list, 2, screen->icons, screen->animations, screen->cells);
    screen->list->iconSpacing = spacing[gSave.language];
    Ov015_PlaceScrollBarPart(screen->bar, BAR_PART_BACK, 228, 35);
    Ov015_PlaceScrollBarPart(screen->bar, BAR_PART_ON, 228, 164);
    Ov015_PlaceScrollBarPart(screen->bar, BAR_PART_TRACK, 228, 35);
    Ov015_SetScrollRange(screen->bar, 0, Ov015_GetListScrollMax());
    Ov015_SetScrollPage(screen->bar, listArea.bottom - listArea.top);
    static const u16 barCells[] = {2, 3, 4, 5, 6, 7};
    Ov015_SetScrollBarCells(screen->bar, screen->animations, barCells);
}

void pc_tick_mail_icon(void) {
    if (!pc_mail_list.file) return;
    NNS_G2dTickCellAnimation(pc_mail_list.newIcon, ONE_FRAME);
    set_icon(ICON_NEW, pc_mail_list.newIcon->cell);
}

void pc_finish_mail_list(void) {
    PcMailList *screen = &pc_mail_list;
    if (screen->animations)
        SpriteSet_Free(screen->animations, screen->sequences, screen->loaded);
    if (screen->file) {
        Task_InvokeLocked(screen->file);
        Ov005_FreeTreeList(screen->list);
    }
    Ov005_FreeTree(screen->tree);
    if (screen->index) Task_Invoke(screen->index);
    if (screen->subjects) Task_Invoke(screen->subjects);
    *screen = (PcMailList){0};
}
