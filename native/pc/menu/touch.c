extern int gOv002_DuelScene[];
extern char gOv002_ActionMenu[];
extern void Touch_GetStartPoint(int *, int *);
extern int Ov002_HitTestActionMenu(void *, int, int);

int Ov002_CanTouchBoard(char *board) {
    (void)board;
    int x;
    int y;

    if (gOv002_DuelScene[0xd0 / 4] == 1) {
        Touch_GetStartPoint(&x, &y);
        if (Ov002_HitTestActionMenu(gOv002_ActionMenu, x, y) >= 0) {
            return 0;
        }
    }
    return 1;
}
