#include "menu.h"
extern int Ov002_GetVisibleListCardId(int v);
int Ov002_GetDisplayedListCardId(PcMenu *self, int idx) {
    int v = -self->mode;
    switch (v) {
    case 0x4b:
    case 0x4c:
    case 0x4d:
        return self->ids[idx];
    }
    return Ov002_GetVisibleListCardId(self->entries[idx]);
}
