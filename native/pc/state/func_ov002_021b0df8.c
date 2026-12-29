extern struct { int pad; int side; } gOv002_DuelInfo;
extern int Card_HasSameName(int a, int b);
extern int Card_IsToken(int unused0);
extern void Ov002_SetDuelRecord(int id, int value);
extern void Ov002_UpdateDuelRecordMax(int self, int arg);
extern int Ov002_GetSlotCardId(int side, int index);
extern int Ov002_IsZoneUsable(int side, int index);
extern int Ov002_GetSlotAttack(int a, int b);

void Ov002_UpdateFieldRecords(void) {
    int cards[5];
    int count = 0;
    int empty = 0;
    int i, j;
    int n;
    for (i = 0; i <= 4; i++) {
        int found = Ov002_GetSlotCardId(gOv002_DuelInfo.side, i);
        if (found != 0) {
            cards[count++] = found;
            Ov002_UpdateDuelRecordMax(0, Ov002_GetSlotAttack(gOv002_DuelInfo.side, i));
        }
        if (Ov002_IsZoneUsable(gOv002_DuelInfo.side ^ 1, i) == 0) empty++;
    }
    if (count >= 3) {
        for (i = 0; i <= count - 3; i++) {

            if (Card_IsToken(cards[i]) == 0) {
                n = 0;
                for (j = i + 1; j < count; j++) {
                    if (Card_HasSameName(cards[i], cards[j]) != 0) n++;
                }
                if (n >= 2) Ov002_SetDuelRecord(0x3b, 1);
            }
        }
    }
    if (count == 5) Ov002_SetDuelRecord(0x3c, 1);
    if (empty == 5) Ov002_SetDuelRecord(0x3d, 1);
}
