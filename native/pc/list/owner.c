#include "game/ov005_core.h"
#include <stddef.h>

/* Overlay 5 BSS. Cursor pointers are native, ITTM records remain packed as on disk. */
Tree gOv005_Tree;
_Static_assert(sizeof(TreeItem) == 28 && offsetof(TreeFile, items) == 40, "EUR tree layout");
char gOv005_Ellipsis[4] = "..."; /* EUR Ov005 021b17e4 */
