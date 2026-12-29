extern struct { char _pad[0xd0]; unsigned int f_d0; } data_ov002_022d016c;
extern int Ov002_ResolveRedirectEffectTarget(void *a, void *b);
extern int Ov002_ResolveRedirectAttackToStoredTarget(void *);

struct S {
    char _pad[4];
    unsigned short f_4_0 : 2;
    unsigned short f_4_2 : 1;
    unsigned short f_4_3 : 13;
    char _pad2[4];
    unsigned short f_a;
};

int Ov002_ResolveShift(struct S *a, void *b) {
    unsigned int v;
    if (a->f_4_2) {
        return 0;
    }
    switch (a->f_a) {
    case 1:
        return Ov002_ResolveRedirectEffectTarget(a, b);
    case 2:
        v = data_ov002_022d016c.f_d0;
        if (v & 1) {
            return 0;
        }
        if (((v >> 1) & 1) == 0) {
            return 0;
        }
        return Ov002_ResolveRedirectAttackToStoredTarget(a);
    default:
        return 0;
    }
}

#include "adapter.h"

GX_RECORDS(Ov002_ResolveShift, 0)
