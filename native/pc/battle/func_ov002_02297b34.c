#include "ai.h"
struct D524 {
    char _pad[8];
    int field_8;
};

extern const CardFunctionEntry data_ov002_022c9038[67];
extern struct D524 data_ov002_022cd524;

extern int func_ov002_022979bc(int self, int x);
extern int func_ov002_02298768(int self);
extern int func_ov002_02297d68(int self);
extern int func_ov002_022974bc(int self, int x);

int func_ov002_02297b34(void) {
    int self = data_ov002_022cf16c.turnPlayer;
    unsigned int i;
    const CardFunctionEntry *rec;

    switch (data_ov002_022cd524.field_8) {
    case 0:
        rec = data_ov002_022c9038;
        for (i = 0; i < 0x43; i++) {
            if (func_ov002_02297158(self, rec) != 0) {
                return 0;
            }
            rec++;
        }
        (data_ov002_022cd524.field_8)++;
        /* fallthrough */
    case 1:
        if (func_ov002_022979bc(self, 0) != 0) {
            if (func_ov002_02298768(self) != 0) {
                return 0;
            }
        }
        (data_ov002_022cd524.field_8)++;
        /* fallthrough */
    case 2:
        if (func_ov002_02297d68(self) != 0) {
            return 0;
        }
        (data_ov002_022cd524.field_8)++;
        /* fallthrough */
    case 3:
        if (func_ov002_022974bc(self, 0) != 0) {
            return 0;
        }
        (data_ov002_022cd524.field_8)++;
        /* fallthrough */
    default:
        return 1;
    }
}
