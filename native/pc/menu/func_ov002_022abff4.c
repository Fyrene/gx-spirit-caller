#include "menu.h"
extern int func_ov002_021afc54(int v);
int func_ov002_022abff4(PcMenu *self, int idx) {
    int n = -self->mode;
    switch (n) {
    case 0x4b:
    case 0x4c:
    case 0x4d:
        return 0;
    }
    return func_ov002_021afc54(self->entries[idx]);
}
