struct SlotId {
    unsigned int id     : 13;
    unsigned int flag13 : 1;
    unsigned int _pad14 : 8;
    unsigned int val8   : 8;
    unsigned int _pad30 : 2;
};

extern void *Ov002_GetCardWord(int player, int kind, int arg1);
extern void Ov002_QueueRemoveFromPlayByHandCopy(int player, struct SlotId *node, int flag);
extern int Ov002_SlotHasEffectValue(int a, int b, int c, int d);
extern void Ov002_QueueShowCardEffect(int player, int a);
extern int Ov002_QueueLoseLifePointsByEffect(int player, int a, int b, int c);

/* Ov002_QueueRemoveHandCardAndCheckPenalty: on arg1>=0, spawn/find a node via
 * Ov002_GetCardWord(self,11,arg1), attach via Ov002_QueueRemoveFromPlayByHandCopy, then
 * decode the node's packed id-word's flag13/val8 composite (same shape as
 * the per-player slot id-word family) and gate Ov002_SlotHasEffectValue(self,11,
 * 0x1379,composite); on success, Ov002_QueueShowCardEffect(self,0x1379) then
 * Ov002_QueueLoseLifePointsByEffect(self,2000,0,0x1379). */
void Ov002_QueueRemoveHandCardAndCheckPenalty(int self, int arg1) {
    if (arg1 < 0)
        return;

    struct SlotId *node = Ov002_GetCardWord(self, 11, arg1);
    Ov002_QueueRemoveFromPlayByHandCopy(self, node, 0);

    struct SlotId *slot = node;
    int composite = slot->flag13 + (slot->val8 << 1);

    if (Ov002_SlotHasEffectValue(self, 11, 0x1379, composite) == 0)
        return;

    Ov002_QueueShowCardEffect(self, 0x1379);
    Ov002_QueueLoseLifePointsByEffect(self, 2000, 0, 0x1379);
}
