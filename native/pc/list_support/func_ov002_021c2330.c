/* Ov002_CanRemoveSlotFromPlay: guard chain to a shared "return 1" tail; only
 * returns 0 when all three guards pass AND arg1<=4. */
extern char gOv002_Duel_SlotActive[];
extern char gOv002_Duel_SlotFlags[];
extern int Ov002_GetSlotCardId(int self, int arg1);

int Ov002_CanRemoveSlotFromPlay(int self, int arg1, int unused2) {
    (void)unused2;
    int off = (self & 1) * 0x868;
    unsigned short h = *(unsigned short *)(gOv002_Duel_SlotActive + off + arg1 * 20);
    if (h == 0) {
        goto fail;
    }
    if (Ov002_GetSlotCardId(self, arg1) != 0x1a8d) {
        goto fail;
    }
    if ((*(unsigned int *)(gOv002_Duel_SlotFlags + off + arg1 * 20) >> 6) & 1) {
        goto fail;
    }
    if (arg1 <= 4) {
        return 0;
    }
fail:
    return 1;
}
