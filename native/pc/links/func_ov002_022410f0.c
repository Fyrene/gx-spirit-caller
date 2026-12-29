extern unsigned short Ov002_GetTargetSlot(void *self, int idx);
extern int Ov002_GetEquippedSlot(int lo, int hi);
extern int Ov002_CanTargetSlot(void *self, int a1, int a2);
extern int Ov002_CanRetargetEquip(int lo, int hi, int a1, int a2);

int Ov002_FitsNewEquipTarget(void *self, int a1, int a2) {
    int lo, hi;
    int r;
    unsigned short v16;
    unsigned short packed;
    int m1, m2;

    lo = Ov002_GetTargetSlot(self, 0) & 0xff;
    v16 = (unsigned short)Ov002_GetTargetSlot(self, 0);
    hi = (v16 >> 8) & 0xff;

    r = Ov002_GetEquippedSlot(lo, hi);

    if (!Ov002_CanTargetSlot(self, a1, a2)) {
        return 0;
    }

    if (r == 0xffff) {
        goto ret0;
    }

    m1 = (unsigned char)a1;
    m2 = (unsigned char)a2;
    packed = (unsigned short)(m1 | (m2 << 8));
    if (r == packed) {
        goto ret0;
    }

    if (Ov002_CanRetargetEquip(lo, hi, a1, a2) != 0) {
        return 1;
    }
ret0:
    return 0;
}
