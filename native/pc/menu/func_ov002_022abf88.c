#include "menu.h"
extern int func_ov002_021afbd4(int v);
int func_ov002_022abf88(PcMenu *self, int idx) {
    int v = -self->mode;
    switch (v) {
    case 0x4b:
    case 0x4c:
    case 0x4d:
        return self->ids[idx];
    }
    return func_ov002_021afbd4(self->entries[idx]);
}
