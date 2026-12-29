extern int Card_GetFlipKind(int id);

typedef struct {
    char _pad[0x30];
    unsigned int id : 13;
} Row0228d9ec;

extern char gOv002_Duel[];
extern char gOv002_Duel_SlotActive[];

int Ov002_AiScoreFaceDownFlipMonster(int player, int idx) {
    int result = 0;
    int off = idx * 0x14;
    int poff = (player & 1) * 0x868;
    char *row = gOv002_Duel + poff;
    Row0228d9ec *slot = (Row0228d9ec *)(row + off);
    if (Card_GetFlipKind(slot->id) != 0) {
        char *row2 = gOv002_Duel_SlotActive + poff;
        if (*(unsigned short *)(off + row2) == 0)
            result = 1;
    }
    return result;
}
