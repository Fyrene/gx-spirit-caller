#include <string.h>
#include <stdlib.h>
#include "../../src/main/data_020b4d60.c"
extern const unsigned char data_020b4b1c[184];
_Static_assert(sizeof(Record020b4d60) == 16, "deck choices");
extern int func_020a991c(void);
int Deck_ChooseForPerson(int a, int b, int c, int d, int e) {
    if ((unsigned)a >= 87 || (unsigned)b >= 8)
        abort();
    short row[8];
    unsigned short choices[92];
    memcpy(row, &data_020b4d60[a], sizeof row);
    int value = row[b];
    unsigned short index;
    unsigned short *p;
    int i;
    unsigned short count;
    if (value >= 0) return value;
    index = -value;
    memcpy(choices, data_020b4b1c, sizeof choices);
    p = choices;
    for (i = 0; i < index; i++) {
        value = *p;
        p = p + 1;
        p = p + value;
    }
    count = *p;
    if (e == 1) return p[1];
    switch (index) {
    default:
        return (p + func_020a991c() % count)[1];
    case 8:
    case 9:
        if (c == 4 && d == 7) return p[2];
        return p[1];
    case 10:
        if (c == 19 && d == 3) return p[2];
        return p[1];
    case 13:
        if (c == 22 && d == 1) return p[2];
        return p[1];
    case 21:
        if (c == 33) {
            if (d == 2) return p[2];
            if (d == 3) return p[1];
            if (d == 4) return p[3];
            return (p + func_020a991c() % count)[1];
        }
        return (p + func_020a991c() % count)[1];
    case 24:
        if (c == 23 && d >= 5) return p[2];
        return p[1];
    case 25:
        if (c > 32 || (c == 32 && d >= 3)) return p[2];
        return p[1];
    case 26:
        if (c > 8 || (c == 8 && d >= 3)) return p[2];
        return p[1];
    case 27:
        if (c >= 11) return p[2];
        return p[1];
    }
}
