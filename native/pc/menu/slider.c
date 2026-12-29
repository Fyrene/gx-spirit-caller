/* EUR 022afb8c, 022afc0c and 022afcf0. The owner's C++ vtable precedes
 * PcSliderState. Handle pointer events through that same state as draw. */
#include "menu.h"
#include "controls.h"
static int position(PcSliderState *s) {
    if (s->mode == 3)
        return s->value;
    return ((s->max - s->min) * (s->position - s->start) + (s->end - s->start) / 2) /
           (s->end - s->start);
}
static void drag(PcSliderState *s, int n) {
    int span = s->max - s->min;
    if (n <= 0) {
        s->value = 0;
        s->position = s->start;
    } else if (n >= span) {
        s->value = span;
        s->position = s->end;
    } else {
        s->value = n;
        s->position = s->start + (n * (s->end - s->start) + span / 2) / span;
    }
}
static int hit(PcSliderState *s, int x, int y) {
    x -= s->x;
    y -= s->y;
    if (s->enabled) {
        int t = x;
        x = y;
        y = t;
    }
    if (x < 0 || x >= s->extent || y < 0 || y >= s->max + 2 * s->offset)
        return 0;
    if (y < s->offset)
        return -1;
    if (y >= s->max + s->offset)
        return 1;
    int pos = position(s);
    if (y < s->offset + pos)
        return -2;
    if (y >= s->offset + pos + s->min)
        return 2;
    return 3;
}
int Ov002_HandleSliderTouch(PcSliderState *s) {
    if (!s->active)
        return 0;
    int x, y;
    Touch_GetStartPoint(&x, &y);
    if (!hit(s, x, y))
        return 0;
    Touch_GetPoint(&x, &y);
    s->unkC = hit(s, x, y);
    if (s->unkC == 3)
        s->value = position(s);
    int axis = s->enabled ? x - s->x : y - s->y;
    s->choice = 0;
    if (Touch_IsHeld()) {
        if (s->mode == 3) {
            s->unkC = 3;
            drag(s, axis - s->offset - s->selected);
        } else {
            if (s->unkC && Touch_IsPressed()) {
                s->mode = s->unkC;
                s->unk20 = 0;
                if (s->unkC == 3)
                    s->selected = axis - s->offset - position(s);
            }
            if (s->mode == s->unkC) {
                if (!(s->unk20 & 15)) {
                    switch (s->unkC) {
                    case 1:
                        s->position += s->position < s->end;
                        break;
                    case -1:
                        s->position -= s->position > s->start;
                        break;
                    case 2:
                        s->position += s->page;
                        if (s->position > s->end)
                            s->position = s->end;
                        break;
                    case -2:
                        s->position -= s->page;
                        if (s->position < s->start)
                            s->position = s->start;
                        break;
                    }
                }
                s->choice = s->unkC;
                s->unk20 = s->unk20 < 16 ? s->unk20 + 1 : 14;
            }
        }
    } else {
        s->mode = 0;
        s->value = 0;
        s->selected = -1;
    }
    return 1;
}
