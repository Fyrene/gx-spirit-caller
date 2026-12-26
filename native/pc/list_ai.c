#include "card_list.h"

extern int data_ov002_022cd524[];
extern int Ov002_ListCards(int player,int id,int arg);
extern int func_ov002_0227f03c(int player,int id,int arg);
extern int Ov002_CountSpellsAndTraps(int player);

int func_ov002_022806a4(int a, int b, int c) {
    int r;
    if (Ov002_ListCards(a, b, c) == 0) return -1;
    data_ov002_022cd524[0] = a;
    r = func_ov002_0227f03c(a, b, c);
    if (r < 0) return -1;
    func_ov002_021afb64(r);
    func_ov002_021aff4c(r, 1);
    data_ov002_022cf16c.dialogResult = 1;
    return r;
}

int func_ov002_02280714(int arg0, int arg1, int arg2, int limit) {
    int result = Ov002_ListCards(arg0, arg1, arg2);
    if (limit >= result)
        limit = result;
    data_ov002_022cd524[0] = arg0;
    int i;
    for (i = 0; i < limit; i++) {
        int v = func_ov002_0227f03c(arg0, arg1, arg2);
        if (v < 0)
            break;
        func_ov002_021afb64(v);
        func_ov002_021aff4c(v, i + 1);
    }
    data_ov002_022cf16c.dialogResult = i;
    return i;
}

int func_ov002_02280794(int arg0, int arg1, int arg2, int arg3) {
    int limit = arg3;
    int callResult = Ov002_ListCards(arg0, arg1, arg2);
    int counter;

    if (limit >= callResult)
        limit = callResult;

    data_ov002_022cd524[0] = arg0;

    if (arg1 == 0x18e0) {
        int r = Ov002_CountSpellsAndTraps(1 - arg0);
        if (limit >= r)
            limit = r;
    }

    if (limit == 0)
        limit = 1;

    counter = 0;
    if (limit > 0) {
        do {
            int result = func_ov002_0227f03c(arg0, arg1, arg2);
            if (result < 0)
                break;
            func_ov002_021afb64(result);
            func_ov002_021aff4c(result, counter + 1);
            counter++;
        } while (counter < limit);
    }

    data_ov002_022cf16c.dialogResult = counter;
    return counter;
}
