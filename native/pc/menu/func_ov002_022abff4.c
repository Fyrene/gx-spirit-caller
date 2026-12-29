#include "menu.h"
extern int Ov002_GetListCardArea(int v);
int Ov002_GetDisplayedListCardArea(PcMenu *self, int idx) {
    int n = -self->mode;
    switch (n) {
    case 0x4b:
    case 0x4c:
    case 0x4d:
        return 0;
    }
    return Ov002_GetListCardArea(self->entries[idx]);
}
