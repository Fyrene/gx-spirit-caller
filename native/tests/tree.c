#include "list/game/ov005_core.h"
#include "game/scene2d.h"
#include "card.h"
#include "list/mail.h"
#include <stdlib.h>
extern void Mail_Add(int id, int value);
#include "resources.h"
#include "save/mail.h"
#include <stdio.h>
#include <string.h>
#include "display_regs.h"

#define CHECK(x) do { if (!(x)) { fprintf(stderr, "tree:%d %s\n", __LINE__, #x); return 1; } } while (0)

/* Each manager below starts an independent capacity fixture. */
extern void NNS_G2dInitOamManagerModule(void);
#include "review_list_cells.inc"
extern DuelCardTables *gCardData;
_Static_assert(sizeof(PcMailEntry)==6 && offsetof(PcMailEntry,flags)==4 &&
               offsetof(DuelCardTables,language)==0,"mail record and text domain");
static unsigned message_steps, clipped_rows, short_pictures, mapped_clips;
static int check_mail_map(void) {
    MessagePicture *p=&pc_mail_list.picture;
    u16 *map=Ov015_GetLayerMap(SUB_BG0);
    for(int y=0;y<32;y++) for(int x=0;x<32;x++){
        unsigned tile=y<p->height && x>=1 && x<=26 ? y*26+x : 0;
        CHECK(map[32*y+x]==tile);
    }
    return 0;
}
static int check_message_rows(SpriteManager *manager) {
    MessagePicture *picture = &pc_mail_list.picture;
    Sprite sprites[128], *out = sprites;
    unsigned y0=picture->y;
    size_t width=26*64;
    static unsigned char expected[32*26*64+128];
    unsigned char *start=Vram_GetBankBaseCD();
    memcpy(expected,start,sizeof expected);
    int prior[32];
    for(int i=0;i<32;i++) prior[i]=picture->rows[i];
    int used = Ov015_UpdateMessage(manager, &out);
    CHECK(REG_DB_BG0OFS==(((y0-36)&511u)<<16));
    message_steps++;
    if(picture->oldY!=picture->y){
        for(int i=0;i<20;i++){
            int row=picture->y/8+i;
            if(row>=picture->height){
                clipped_rows+=row==picture->height;
                if(row==picture->height){
                    mapped_clips+=row>=32;
                    CHECK(!check_mail_map());
                }
                break;
            }
            int slot=row&31;
            if(prior[slot]==row) continue;
            memcpy(expected+64+slot*width,picture->tiles+row*width,width);
            prior[slot]=row;
        }
    }
    for(int i=0;i<32;i++) CHECK(picture->rows[i]==prior[i]);
    CHECK(!memcmp(expected,start,sizeof expected));
    CHECK(out == sprites + used && !!used == !!Ov015_CanScroll(pc_mail_list.bar));
    int top = picture->y / 8;
    for (int y = top; y < top + 20 && y < picture->height; y++) {
        int slot = y % 32;
        CHECK(picture->rows[slot] == y);
        CHECK(!memcmp((char *)Vram_GetBankBaseCD() + 64 + slot * 26 * 64,
                      picture->tiles + y * 26 * 64, 26 * 64));
    }
    return 0;
}

static int mail_test(int language) {
    int before = duel_live_bytes(0);
    gSave.language = language;
    Text_SetLanguage(language);
    strcpy(gSave.name, "Test");
    pc_mail = (PcMailbox){0};
    Mail_ResetOpen();
    pc_start_mail_list();
    CHECK(!pc_mail_list.file && !Mail_HasUnread());
    CHECK(duel_block_length(pc_mail_list.index) == 122 * sizeof(MailIndex));
    CHECK(!Ov015_GetSubject(-1) && !Ov015_ReadMessage(122, NULL));
    int messages = 0, substitutions = 0;
    for (int id = 0; id < 122; id++) {
        int size = Ov015_ReadMessage(id, NULL);
        int available = (pc_mail.open[id >> 5] >> (id & 31)) & 1;
        CHECK(!!size == available && !!Ov015_GetSubject(id) == available);
        if (!available) continue;
        char *source = malloc(size);
        CHECK(source && Ov015_ReadMessage(id, source) == size);
        int length = Ov015_InsertPlayerName(NULL, source);
        char *text = calloc(length + 1, 1);
        CHECK(text && Ov015_InsertPlayerName(text, source) == length);
        CHECK(strlen(text) == (size_t)length);
        if (strstr(source, "^p")) {
            CHECK(strstr(text, "Test") && !strstr(text, "^p"));
            ++substitutions;
        }
        free(text);
        free(source);
        messages++;
    }
    static const int personalized[] = {18, 15, 15, 2, 15, 14};
    CHECK(messages == 72 && substitutions == personalized[language]);
    pc_finish_mail_list();
    CHECK(!Ov015_GetSubject(1) && duel_live_bytes(0) == before);
    for (int id = 1; id < 122; id++) Mail_Add(id, id & 1);
    CHECK(pc_mail.count == 72 && Mail_HasUnread());
    pc_start_mail_list();
    CHECK(!Mail_TakeNew() && Mail_HasUnread() && Ov015_GetListScrollMax() == 1008);
    TreeList *list = pc_mail_list.list;
    pc_load_mail_sprites();
    SpriteManager manager;
    NNS_G2dInitOamManagerModule();
    CHECK(G2d_ReserveSpriteSlots(&manager, 0, 128, 1));
    unsigned changes = 0;
    const unsigned char *last = pc_mail_list.icons[ICON_NEW].data;
    for (int age = 0; age < messages; age++) {
        PcMailEntry *mail = Mail_Get(age);
        ListRow *row = list->rows + age;
        CHECK(mail && (mail->flags >> 3) == (mail->kind & 1));
        CHECK(row->id == age + 1 && Ov005_GetItemValue(list->tree, row->id) == mail->kind);
        CHECK(row->text == Ov015_GetSubject(mail->kind));
        CHECK(row->icons[0] == (mail->kind == 121 ? NO_ICON : ICON_NEW));
        CHECK(row->icons[1] == (mail->kind == 121 ? ICON_OPENED : ICON_CLOSED));
    }
    for (int y = 0; y <= Ov015_GetListScrollMax(); y += 16) {
        Ov005_SetTreeListPosition(list, 0, y);
        Ov005_DrawTreeList(list);
        CHECK(Ov005_GetItemInRow(list, 0) == y / 16 + 1);
        Sprite sprites[128], *out = sprites;
        CHECK(!Ov005_UpdateTreeList(list, 1, &manager, &out));
        CHECK(list->spriteCount && out == sprites + list->spriteCount);
        pc_tick_mail_icon();
        changes += last != pc_mail_list.icons[ICON_NEW].data;
        last = pc_mail_list.icons[ICON_NEW].data;
    }
    int scrollable = 0, tall = 0;
    unsigned hash = 2166136261u;
    for (int id = 1; id <= messages; id++) {
        MessagePicture *picture = &pc_mail_list.picture;
        u16 prior_ctrl=REG_DB_BG0CNT;
        Ov015_OpenMail(id, &picture->tiles);
        CHECK(gCardData==&pc_mail_list.gameText && gCardData->language==language);
        CHECK(REG_DB_BG0CNT==(prior_ctrl|128) && REG_DB_BG0OFS==(476u<<16));
        CHECK(!check_mail_map());
        short_pictures+=picture->height<32;
        CHECK(picture->width == 26 && picture->height && (REG_DB_BG0CNT & 128));
        unsigned bytes = picture->width * picture->height * 64u;
        CHECK(bytes == duel_block_length(picture->tiles));
        CHECK(!memcmp(picture->tiles, (char *)Vram_GetBankBaseCD() + 64,
                      picture->height > 32 ? 32 * 26 * 64 : bytes));
        for (unsigned i = 0; i < bytes; i++)
            hash = (hash ^ (unsigned char)picture->tiles[i]) * 16777619u;
        int max = Ov015_GetScrollMax(pc_mail_list.bar);
        scrollable += max > 0;
        tall += picture->height > 32;
        gKeys.held = KEY_DOWN;
        for (int frame = 0; frame < 500 && picture->y < max; frame++) {
            Ov015_ReadMessageKeys();
            CHECK(!check_message_rows(&manager));
        }
        CHECK(picture->y == max && Ov015_GetScrollValue(pc_mail_list.bar) == max);
        gKeys.held = KEY_UP;
        for (int frame = 0; frame < 500 && picture->y > 0; frame++) {
            Ov015_ReadMessageKeys();
            CHECK(!check_message_rows(&manager));
        }
        CHECK(!picture->y);
        gKeys.held = 0;
        Ov015_ReadMessageKeys();
        CHECK(picture->speed == 1);
        u16 control=REG_DB_BG0CNT;
        int live=duel_live_bytes(0);
        int length=(int)duel_block_length(picture->tiles);
        pc_mail_list.redraw=0;
        Ov015_CloseMail(&picture->tiles);
        CHECK(REG_DB_BG0CNT==(control&~128) && pc_mail_list.redraw);
        CHECK(duel_live_bytes(0)==live-length);
        pc_mail_list.redraw=0;
        Ov015_CloseMail(&picture->tiles);
        CHECK(pc_mail_list.redraw && REG_DB_BG0CNT==(control&~128));
        CHECK(duel_live_bytes(0)==live-length);
        CHECK(!picture->tiles && !(REG_DB_BG0CNT & 128));
    }
    printf("pictures %d: %d scrollable, %d tall, %08x\n", language, scrollable, tall, hash);
    pc_finish_mail_list();
    CHECK(duel_live_bytes(0) == before && Mail_HasUnread());
    printf("mail %d: %d subjects, %d personalized, 64 positions, %u icon changes\n",
           language, messages, substitutions, changes);
    CHECK(changes > 0);
    return 0;
}


static char *label(int id, int *first, int *second) {
    *first = id;
    *second = NO_ICON;
    return id == 4 ? "A long subject that should not fit on a single row of the display" : "row";
}

static int advances;
static int scrolled(void) { return ++advances; }

static int icons(TreeList *list, int bg) {
    static const unsigned char records[] = {2,0,3,0,7,0, 4,0,5,0,8,0};
    PcCellParts cells[MAIL_CAPACITY + 1];
    for (int i = 0; i <= MAIL_CAPACITY; i++) cells[i] = (PcCellParts){records, 2};
    SpriteManager manager;
    Sprite sprites[3] = {0};
    Sprite *out = sprites;
    NNS_G2dInitOamManagerModule();
    CHECK(G2d_ReserveSpriteSlots(&manager, 0, 1, bg % 2));
    Ov005_SetTreeListIcons(list, 1, cells, NULL, NULL);
    for (int i = 0; i < list->height / 2 + 2; i++)
        list->icons[i].icon = NO_ICON;
    list->icons[1] = (ListIcon){.icon = 0, .x = -4, .y = 12};
    list->icons[2] = (ListIcon){.icon = 0, .x = 15, .y = 16};
    advances = 0;
    Ov005_SetScrollCallback(list, scrolled);
    CHECK(Ov005_UpdateTreeList(list, 1, &manager, &out));
    CHECK(out == sprites + 1 && list->spriteCount == 1 && !sprites[1].attr2);
    CHECK(sprites[0].attr01 == 0x01ff000e && sprites[0].attr2 == 7);
    CHECK(list->y == 36 && !advances);
    CHECK(NNS_G2dEntryOamManagerOam(&manager, sprites, 1));
    CHECK(Ov005_UpdateTreeList(list, 5, &manager, &out));
    CHECK(out == sprites + 1 && !list->spriteCount && list->y == 48 && advances == 1);
    CHECK(!Ov005_UpdateTreeList(list, 1, &manager, &out) && advances == 1);
    Ov005_DrawTreeList(list);
    CHECK(Ov005_GetItemInRow(list, 0) == 4 && list->rowAreas[0].id == 4);
    CHECK(list->rows[3].drawnY == 48 && list->icons[0].icon == 4);
    unsigned char *row = list->tiles[0] + 6 * 32 * list->width;
    unsigned char copy[20 * 32 * 2] = {0};
    CHECK(memcmp(copy, row, sizeof copy));
    memcpy(copy, row, sizeof copy);
    Ov005_DrawTreeList(list);
    CHECK(!memcmp(copy, row, sizeof copy));
    NNS_G2dInitOamManagerModule();
    CHECK(G2d_ReserveSpriteSlots(&manager, 0, 2, bg % 2));
    out = sprites;
    CHECK(!Ov005_UpdateTreeList(list, 1, &manager, &out));
    CHECK(out == sprites + 2 && sprites[0].attr01 == 0x000b0013 && sprites[1].attr2 == 8);
    return 0;
}

static int pages(Tree *tree) {
    TreeList *list = &gOv005_TreeList;
    ScrollBarArea area = {8, 16, 168, 144};
    for (int bg = 0; bg < 4; bg++) {
        unsigned short ctrl = (bg << 8) | ((bg + 1) << 2);
        memcpy(host_io + 4104 + bg * 2, &ctrl, 2);
        Ov005_InitTreeList(list, tree, &area, bg, 3, label);
        CHECK(list->tiles[0] == pc_bg_base(1) + (bg + 1) * 16384 + 32);
        CHECK((unsigned char *)list->map == pc_bg_base(1) + bg * 2048);
        CHECK(Ov005_GetVisibleRowCount(list) == 8 && Ov005_GetRowHeight(list) == 16);
        CHECK(list->rows[79].id == 80 && list->rows[79].icons[0] == 80);
        CHECK(list->rows[80].id == 0 && Ov005_FindItemRow(list, 80) == 79);
        Ov005_WriteTreeListMap(list);
        CHECK(list->map[0] == 0 && list->map[1] == 0x3001 && list->map[31 * 32 + 20] == 0x3280);
        Ov005_SetTreeListPosition(list, 2, 32);
        Ov005_SendTreeListScroll(list);
        unsigned offset;
        memcpy(&offset, host_io + 4112 + bg * 4, 4);
        CHECK(offset == 0x100002);
        Ov005_ScrollTreeListDown(list, 4);
        Ov005_ScrollTreeListUp(list, 3);
        CHECK(list->direction == LIST_GOES_DOWN && list->timer == 4);
        CHECK(!icons(list, bg));
        Ov005_FreeTreeList(list);
    }
    return 0;
}

int main(int argc, char **argv) {
    CHECK(argc == 2 && card_open_eur(argv[1]));
    CHECK(!list_cells());
    gSave.language = 2;
    Text_SetLanguage(gSave.language);
    Text_LoadHalfWidthFonts((1 << 3) | (1 << 2));
    Tree *tree = &gOv005_Tree;
    int before = duel_live_bytes(0);
    for (int count = 0; count <= MAIL_CAPACITY; count++) {
        Ov005_ClearTree(tree);
        TreeFile *file = Ov005_MakeFlatTree(tree, count);
        CHECK(file && !tree->file && Ov005_GetChildCount(tree, 0) == count);
        for (int i = 1; i <= count; i++) {
            Ov005_SetItemValue(tree, i, count - i, i % 3);
            Ov005_SetItemState(tree, i, ITEM_SHOWN | ITEM_NEW);
        }
        ChildCursor cursor;
        int id = Ov005_GetFirstChild(tree, 0, &cursor);
        for (int i = 1; i <= count; i++) {
            CHECK(id == i && Ov005_GetItemValue(tree, id) == count - i);
            CHECK(Ov005_GetItemGroup(tree, id) == i % 3);
            Ov005_ClearItemState(tree, id, ITEM_NEW);
            CHECK(!Ov005_GetItemState(tree, id, ITEM_NEW));
            id = Ov005_GetNextChild(tree, &cursor);
        }
        CHECK(!id && Ov005_CountShownItems(tree, 1) == count);
        CHECK(!tree->changed && Ov005_CountShownItems(tree, 1) == count);
        if (count == MAIL_CAPACITY) CHECK(!pages(tree));
        Ov005_FreeTree(tree);
        Memory_FreeBlock(file);
        CHECK(duel_live_bytes(0) == before);
    }
    const char *paths[] = {"/DataRoom/tutotree.bin", "/DataRoom/puzzletree.bin"};
    for (int f = 0; f < 2; f++) {
        Ov005_ClearTree(tree);
        Ov005_LoadTree(tree, paths[f]);
        CHECK(tree->file && !memcmp(tree->header->tag, "ITTM", 4));
        int count = Ov005_GetTreeItemCount(tree);
        CHECK(count > 0 && duel_block_length(tree->file) >= 40 + sizeof(TreeItem) * count);
        int edges = 0;
        for (int i = 0; i <= count; i++) {
            ChildCursor cursor;
            int children = 0;
            for (int id = Ov005_GetFirstChild(tree, i, &cursor); id; id = Ov005_GetNextChild(tree, &cursor)) {
                CHECK(id > 0 && id <= count && Ov005_GetItemParent(tree, id) == i);
                CHECK(++children <= count);
            }
            CHECK(children == Ov005_GetChildCount(tree, i));
            edges += children;
            Ov005_SetItemState(tree, i, ITEM_SHOWN);
        }
        CHECK(edges == count && Ov005_CountShownItems(tree, count) == Ov005_GetChildCount(tree, 0));
        for (int i = 1; i <= count; i++) Ov005_SetItemState(tree, i, ITEM_OPEN);
        CHECK(Ov005_CountShownItems(tree, count) == count);
        printf("%s %d entries, %d root children\n", paths[f], count, Ov005_GetChildCount(tree, 0));
        Ov005_FreeTree(tree);
        CHECK(duel_live_bytes(0) == before);
    }
    Ov005_ClearTree(tree);
    for (int language = 0; language < 6; language++)
        CHECK(!mail_test(language));
    CHECK(short_pictures==425 && clipped_rows==4 && !mapped_clips);
    printf("%u short pictures, %u mapped end-row slots\n",short_pictures,mapped_clips);
    printf("%u message updates, %u end-row guards\n",message_steps,clipped_rows);
    Text_FreeFonts();
    return 0;
}
