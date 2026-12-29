#include "day.h"
extern int SysWork_CheckFirstShip(void);
extern int SysWork_CheckSecondShip(void);

unsigned int PackShop_GetPacksOnSale(void)
{
    unsigned int flags = 0;
    int i;
    int n;
    for (i = 0; i < 4; i++) {
        flags |= 1 << i;
    }
    n = gSave.level;
    if (n > 28) n = 28;
    if (n % 2 != 0) n--;
    switch (n) {
    case 28: flags |= 0x2000000; /* fall through */
    case 26: flags |= 0x1000000; /* fall through */
    case 24: flags |= 0x800000;  /* fall through */
    case 22: flags |= 0x400000;  /* fall through */
    case 20: flags |= 0x200000;  /* fall through */
    case 18: flags |= 0x80000;   /* fall through */
    case 16: flags |= 0x20000;   /* fall through */
    case 14: flags |= 0x4000;    /* fall through */
    case 12: flags |= 0x1000;    /* fall through */
    case 10: flags |= 0x400;     /* fall through */
    case 8: flags |= 0x200;      /* fall through */
    case 6: flags |= 0x100;      /* fall through */
    case 4: flags |= 0x40;       /* fall through */
    case 2: flags |= 0x10;
    }
    if (gSave.system.chapter >= 7) flags |= 0x80;
    if (gSave.system.chapter >= 24) flags |= 0x800;
    if (gSave.system.chapter >= 40) flags |= 0x40000;
    if (gSave.system.chapter >= 45) flags |= 0x100000;
    if (SysWork_CheckFirstShip()) {
        if (gSave.system.chapter >= 11) flags |= 0x20;
        if (gSave.system.chapter >= 18) flags |= 0x8000;
    }
    if (SysWork_CheckSecondShip()) {
        if (gSave.system.chapter >= 24) flags |= 0x2000;
        if (gSave.system.chapter >= 32) flags |= 0x10000;
    }
    return flags;
}
