#include "menu.h"
extern int func_ov002_021afc6c(int v);
int func_ov002_022abfc0(PcMenu *self, int idx) {
    int n = -self->mode;
    switch (n) {
    case 0x4b:
    case 0x4c:
    case 0x4d:
        return 0;
    }
    return func_ov002_021afc6c(self->entries[idx]);
}
