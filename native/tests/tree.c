#include "list/game/ov005_core.h"
#include "card.h"
#include "resources.h"
#include "save/mail.h"
#include <stdio.h>
#include <string.h>
#include "display_regs.h"

#define CHECK(x) do { if (!(x)) { fprintf(stderr, "tree:%d %s\n", __LINE__, #x); return 1; } } while (0)

static char *label(int id, int *first, int *second) {
    *first = id;
    *second = NO_ICON;
    return "row";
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
        Ov005_FreeTreeList(list);
    }
    return 0;
}

int main(int argc, char **argv) {
    CHECK(argc == 2 && card_open_eur(argv[1]));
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
        Task_InvokeLocked(file);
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
    return 0;
}
