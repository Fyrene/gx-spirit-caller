#include "menu.h"
extern int Ov002_GetListSelectionOrder(int x);
int Ov002_GetDisplayedListSelectionOrder(PcMenu *p, int idx) { return Ov002_GetListSelectionOrder(p->entries[idx]); }
