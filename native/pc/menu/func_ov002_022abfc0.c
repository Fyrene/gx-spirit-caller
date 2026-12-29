#include "menu.h"
extern int Ov002_GetListCardDisplayFlags(int v);
int Ov002_GetDisplayedListCardFlags(PcMenu *self, int idx) {
    int n = -self->mode;
    switch (n) {
    case 0x4b:
    case 0x4c:
    case 0x4d:
        return 0;
    }
    return Ov002_GetListCardDisplayFlags(self->entries[idx]);
}
