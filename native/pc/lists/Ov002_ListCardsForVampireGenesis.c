#include "../list_owner.h"
struct Slot { unsigned id:13; unsigned flag:1; unsigned unused:8; unsigned category:8; unsigned rest:2; };
struct CountRow { unsigned int count; char pad[0x864]; };
extern struct CountRow gOv002_Duel_GraveCount[];
extern int Card_IsMonster(int x);
extern unsigned int Card_GetType(int id);
extern unsigned int Card_GetLevel(int id);
extern int Ov002_GoesToGrave(int arg0);
extern int Ov002_CanSpecialSummonFromGrave(int a, int b, int c);
extern void Ov002_AddToCardList(int player, int kind, int idx);
void Ov002_ListCardsForVampireGenesis(int player, int unused, int idx) {
    (void)unused;
    int id;
    int value = pc_list_owner()->target_slots[2];
    if (value == 0) {
        unsigned int offset = ((unsigned int)player & 1) * 0x868;
        char *base = (char *)&gOv002_Duel + offset;
        id = ((struct Slot *)(base + idx * 4 + 0x120))->id;
        unsigned int i;
        struct Slot *row;
        char *countbase;
        if (Card_IsMonster(id) == 0) return;
        if (Card_GetType(id) != 2) return;
        if ((int)Card_GetLevel(id) <= 1) return;
        countbase = (char *)&gOv002_Duel + offset;
        if (Ov002_GoesToGrave(((struct Slot *)(countbase + 0x120))[idx].category * 2 + ((struct Slot *)(countbase + 0x120))[idx].flag) == 0) return;
        id = Card_GetLevel(id);
        i = 0;
        if (*(unsigned int *)((char *)gOv002_Duel_GraveCount + offset) > i) {
            row = (struct Slot *)(base + 0x418);
            do {
                int other = row->id;
                if (Card_GetType(other) == 2 && (int)Card_GetLevel(other) < id && Ov002_CanSpecialSummonFromGrave(player, player, i) != 0) {
                    Ov002_AddToCardList(player, 11, idx);
                    return;
                }
                i++;
                row++;
            } while (i < *(unsigned int *)(countbase + 0x14));
        }
    } else {
        int side = player & 1;
        unsigned int i = 0;
        if (gOv002_Duel_GraveCount[side].count > i) {
            struct Slot *row;
            char *base = (char *)&gOv002_Duel + side * 0x868;
            row = (struct Slot *)(base + 0x418);
            do {
                int id = row->id;
                if (Card_IsMonster(id) != 0 && Card_GetType(id) == 2 && (int)Card_GetLevel(id) < value && Ov002_CanSpecialSummonFromGrave(player, player, i) != 0) {
                    Ov002_AddToCardList(player, 14, i);
                }
                i++;
                row++;
            } while (i < *(unsigned int *)(base + 0x14));
        }
    }
}
