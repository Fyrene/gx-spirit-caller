/* game/ov005_local.h: what only the files of overlay 5 share. */
#ifndef GAME_OV005_LOCAL_H_
#define GAME_OV005_LOCAL_H_

#include "ov005_core.h"
#include "game/scene2d.h"

/* Hardware scroll wraps in nine bits. Normalize before shifting negative positions. */
#undef SCROLL_Y
#define SCROLL_Y(y) (((unsigned)(y) & 0x1ffu) << 16)

extern void *Memory_AllocForGroup(int size, int align, int flags);   /* allocates, in fact */

/* The list. */
extern void Ov005_ClearTreeListPage(TreeList *list, int page);
extern void Ov005_ClearLines(TreeList *list, int page, int y, int count);
extern void Ov005_ClearLinesWrapped(TreeList *list, int page, int y, int count);
extern void Ov005_ForgetDrawnRows(TreeList *list, int y, int except, int height);
extern char gOv005_JapaneseEllipsis[], gOv005_Ellipsis[];

#endif /* GAME_OV005_LOCAL_H_ */
