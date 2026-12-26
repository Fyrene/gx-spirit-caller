/* func_ov002_02264030: accept on either Ov002_CountActiveCards query, else report
 * 02263f04(arg0, 0x1481). */
extern int Ov002_CountActiveCards(int code);
extern int func_ov002_02263f04(unsigned int arg0, int code);

int func_ov002_02264030(int arg0) {
    if (Ov002_CountActiveCards(0x148E) != 0)
        return 1;
    if (Ov002_CountActiveCards(0x14DA) != 0)
        return 1;
    return func_ov002_02263f04(arg0, 0x1481);
}

/* func_ov002_02264da0: gate on Ov002_SlotHasEffect(self,0xb,0x18fe)==0
 * (return 1); else run a fixed sequence of 4 more calls threading the
 * first's result through, then return 0. */
extern int Ov002_SlotHasEffect(int self, int a, int b);
extern int Ov002_GetSlotEffectValue(int self, int a, int b);
extern void Ov002_QueueShowCardEffect(int self, int a);
extern int Ov002_QueueLoseLifePointsByEffect(int self, int a, int b, int c);
extern void Ov002_QueueRemoveSlotEffect(int self, int a, int b, int c);

int func_ov002_02264da0(int self) {
    int r4;
    if (Ov002_SlotHasEffect(self, 0xb, 0x18fe) == 0) {
        return 1;
    }
    r4 = Ov002_GetSlotEffectValue(self, 0xb, 0x18fe);
    Ov002_QueueShowCardEffect(self, 0x18fe);
    Ov002_QueueLoseLifePointsByEffect(self, r4, 0, 0x18fe);
    Ov002_QueueRemoveSlotEffect(self, 0xb, 0x18fe, 0);
    return 0;
}
