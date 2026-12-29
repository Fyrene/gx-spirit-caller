#include "menu.h"
#include "controls.h"
#include "sound.h"
#include "card_list.h"
#include "game/scene2d.h"
#include "game/ov002_duel.h"
extern int Ov002_GetListSelectionLimit(void), Ov002_GetCardListCount(void);
extern int Ov002_HitTestDialogButton(PcMenuButton *, int, int);
extern int Ov002_GetDialogTop(void *);
extern void Ov002_ToggleCardText(void *);
extern unsigned char gOv002_ActionMenu[];
extern struct {
    char pad[0xd0];
    int state, busy;
} gOv002_DuelScene;
extern int gOv002_ResultTouchRowY[2];

/* EUR 0229f1e0 */
static void press(PcMenuButton *b) {
    int sound, delay;
    if (b->kind >= 16) {
        b->state = 15;
        delay = 2;
        sound = pc_menu_state()->mode == 3 ? 0x56 : 0x38;
    } else {
        b->state = 1;
        delay = 16;
        sound = b->kind == 1 || (b->kind == 15 && (unsigned)b->value == gOv002_Duel.phase)
                    ? 0x42
                    : 0x3a;
    }
    if (gOv002_DuelScene.busy < delay)
        gOv002_DuelScene.busy = delay;
    Sound_PlayEffect(sound, -1, 0, delay == 2 ? 3 : 1);
}
static void dismiss(void) {
    Ov002_ToggleCardText(gOv002_ActionMenu);
    gOv002_DuelScene.state = 2;
}
static void tick(void) { Sound_PlayEffect(0x38, -1, 0, 3); }
static void moved(PcMenu *s) { Sound_PlayEffect(s->mode == 3 ? 0x48 : 0x38, -1, 0, 3); }
static int multi(PcMenu *s) { return Ov002_GetListSelectionLimit() > 1 || s->mode == -72; }
/* EUR 022ad134 */
static void list_keys(PcMenu *p) {
    if (gKeys.pressed & 1) {
        switch (p->cursor) {
        case 0:
            if (multi(p)) {
                p->selection = 1;
                if (Ov002_IsDialogChoiceEnabled(p, p->index))
                    press(p->buttons + p->selection);
            } else if (-p->mode > 5)
                press(p->buttons + p->selection);
            break;
        case 1:
            if (p->selection >= 0 && Ov002_IsDialogChoiceEnabled(p, p->index))
                press(p->buttons + p->selection);
            break;
        default:
            Ov002_SortCardList(p, p->cursor - 2);
            p->cursor = 0;
            Sound_PlayEffect(0x3a, -1, 0, 1);
            break;
        }
    } else if (gKeys.pressed & 2) {
        if (p->cancel >= 0) {
            p->selection = p->cancel;
            press(p->buttons + p->selection);
        }
        if (multi(p)) {
            p->selection = 2;
            if (Ov002_IsDialogChoiceEnabled(p, p->index))
                press(p->buttons + p->selection);
        }
    } else if (gKeys.pressed & 0x400)
        dismiss();
    else if (gKeys.pressed & 4) {
        Ov002_SortCardList(p, (p->sort + 1) % 8);
        Sound_PlayEffect(0x3a, -1, 0, 1);
    } else if (gKeys.repeated & 0x30) {
        int delta = (gKeys.repeated & 0x20) ? -1 : 1;
        switch (p->cursor) {
        case 0:
            p->index += delta;
            if (p->index < 0)
                p->index = Ov002_GetCardListCount() - 1;
            else if (delta > 0 && p->index >= Ov002_GetCardListCount())
                p->index = 0;
            Ov002_DrawDialogChoice(p, p->index);
            tick();
            break;
        case 1:
            if (multi(p)) {
                p->selection = !p->selection;
                if (p->selection == 1 && Ov002_GetDisplayedListSelectionOrder(p, p->index) > 0)
                    p->selection = 2;
                tick();
            }
            break;
        default:
            p->cursor += delta;
            if (p->cursor < 2)
                p->cursor = 9;
            if (p->cursor > 9)
                p->cursor = 2;
            tick();
            break;
        }
    } else if (gKeys.repeated & 0x40) {
        if (p->cursor == 0) {
            p->cursor = 2;
            tick();
        } else if (p->cursor == 1) {
            p->cursor = 0;
            tick();
        }
    } else if (gKeys.repeated & 0x80) {
        if (!p->cursor) {
            p->cursor = 1;
            if (multi(p))
                p->selection = (Ov002_GetDisplayedListSelectionOrder(p, p->index) > 0) + 1;
            tick();
        } else if (p->cursor != 1) {
            p->cursor = 0;
            tick();
        }
    }
}
/* EUR 022a1e60 */
void Ov002_HandleDialogKeys(PcMenu *s) {
    if (s->mode < 0) {
        list_keys(s);
        return;
    }
    int index = s->index, choice = s->selection;
    if ((gKeys.pressed & 1) || (gSharedState.pade60[4] & 2)) {
        if (choice < 0 || (s->f40 && !Ov002_IsDialogChoiceEnabled(s, index)))
            return;
        press(s->buttons + choice);
        return;
    }
    if (gKeys.pressed & 2) {
        if (s->cancel < 0 || (s->f40 && !Ov002_IsDialogChoiceEnabled(s, index)))
            return;
        s->selection = s->cancel;
        press(s->buttons + s->selection);
        return;
    }
    if (gKeys.pressed & 0x400) {
        dismiss();
        return;
    }
    if (gKeys.repeated & 0x30) {
        int left = gKeys.repeated & 0x20;
        if (s->f40) {
            press(s->buttons + (left ? 0 : 2));
            return;
        }
        if (choice < 0)
            s->selection = -(s->options == 0);
        else
            s->selection = (choice + (left ? s->options - 1 : 1)) % s->options;
    } else if (s->mode == 5) {
        if (gKeys.repeated & 0xc0) {
            s->index = (index + s->count / 2) % s->count;
            Ov002_DrawDialogChoice(s, s->index);
        }
    } else if (s->mode == 11) {
        if (gKeys.held & 0x40)
            s->index = index = 1;
        if (gKeys.held & 0x80)
            s->index = index = 2;
    }
    if (index != s->index || choice != s->selection)
        moved(s);
}
/* EUR 022acd4c */
static void list_touch(PcMenu *s, int x, int y) {
    PcSliderState *slider = pc_menu_slider(s);
    if (Ov002_HandleSliderTouch(slider)) {
        int index = slider->active ? slider->position : 0;
        if (s->scroll != index) {
            s->scroll = index;
            Ov002_DrawListCardDetails(s);
        }
        return;
    }
    int n = Ov002_GetCardListCount();
    if (n > 6)
        n = 6;
    if (y >= 24 && y < 40 && x >= 36 && x < 228 && Touch_IsPressed()) {
        Ov002_SortCardList(s, (x - 36) / 24);
        s->cursor = 0;
        Sound_PlayEffect(0x3a, -1, 0, 1);
        return;
    }
    PcMenuPoint pos, last;
    Ov002_GetDialogChoicePosition(&pos, s, 0);
    if (y >= pos.y - 16 && y < pos.y + 16) {
        if (x < pos.x - 16) {
            if (s->scroll > 0 && --s->f50 <= -16) {
                s->f50 = -8;
                Ov002_DrawDialogChoice(s, s->scroll - 1);
                tick();
                s->cursor = 0;
            }
            return;
        }
        Ov002_GetDialogChoicePosition(&last, s, n - 1);
        if (x < last.x + 16) {
            if ((x - (pos.x - 20)) % 32 < 8)
                s->invalid = 1;
            else {
                int index = s->scroll + (x - (pos.x - 16)) / 32;
                if (s->index != index) {
                    Ov002_DrawDialogChoice(s, index);
                    tick();
                    s->cursor = 0;
                } else if (Touch_IsPressedTwice()) {
                    n = Ov002_GetListSelectionLimit();
                    if (n > 1 || s->mode == -72) {
                        if (s->buttons[1].f0)
                            press(s->buttons + 1);
                        else if (s->buttons[2].f0)
                            press(s->buttons + 2);
                    } else if (n)
                        press(s->buttons);
                }
                s->index = index;
            }
            s->f50 = 0;
            return;
        }
        if (s->scroll + 6 < Ov002_GetCardListCount() && ++s->f50 >= 16) {
            s->f50 = 8;
            Ov002_DrawDialogChoice(s, s->scroll + 6);
            tick();
            s->cursor = 0;
        }
        return;
    }
    s->f50 = 0;
    for (int i = 0; i < s->options; i++) {
        PcMenuButton *b = s->buttons + i;
        if (Ov002_HitTestDialogButton(b, x, y)) {
            s->selection = i;
            s->cursor = 1;
            if (Ov002_IsDialogChoiceEnabled(s, s->index)) {
                if (Touch_IsHeld()) {
                    b->f4 = 1;
                    return;
                }
                if (Touch_IsReleased())
                    press(b);
                return;
            }
        }
    }
}
static void select_cell(PcMenu *s, int i) {
    if (s->index != i)
        Ov002_DrawDialogChoice(s, i);
    s->index = i;
}
/* EUR 022a19a8 */
void Ov002_HandleDialogTouch(PcMenu *s) {
    int x, y;
    Touch_GetPoint(&x, &y);
    y -= Ov002_GetDialogTop(s);
    if (s->mode < 0) {
        list_touch(s, x, y);
        return;
    }
    int index = s->index, focus = s->selection, top = s->row * 8;
    switch (s->mode) {
    case 3:
        if (Touch_IsPressed() && y >= top && y < top + 16) {
            int spacing = s->count < 4 ? 64 : 42;
            int left = spacing * s->index + 32;
            if (x >= left && x < left + 64)
                break;
            for (int i = s->index + 1; i < s->count; i++) {
                left = i * spacing + 32;
                if (x >= left && x < left + 64) {
                    select_cell(s, i);
                    break;
                }
            }
            for (int i = s->index - 1; i >= 0; i--) {
                left = i * spacing + 32;
                if (x >= left && x < left + 64) {
                    select_cell(s, i);
                    break;
                }
            }
        }
        break;
    case 5:
        if (y >= top && y < top + 32) {
            if (x >= 48 && x < 208 && (x - 48) % 16 && (y - top) % 16)
                select_cell(s, (y - top) / 16 * 10 + (x - 48) / 16);
            else
                s->invalid = 1;
        }
        break;
    case 6:
    case 9:
        if (y >= top && y < top + 16) {
            if (x >= 52 && x < 196 && (x - 52) % 24 < 20)
                select_cell(s, (x - 52) / 24);
            else
                s->invalid = 1;
        }
        break;
    case 11:
        for (int i = 0; i < 2; i++)
            if (y >= gOv002_ResultTouchRowY[i] && y < gOv002_ResultTouchRowY[i] + 16)
                s->index = index = i + 1;
        if (s->f3c && x >= 224 && x < 240 && y >= 32 && y < 105) {
            s->index = index = 3;
            int max = s->count * 16 - 104;
            s->scroll = y < 40 ? 0 : y > 98 ? max : (y - 40) * max / 57;
            if (s->scroll > max)
                s->scroll = max;
        }
        break;
    }
    for (int j = 0; j < s->options; j++) {
        PcMenuButton *b = s->buttons + j;
        if (Ov002_HitTestDialogButton(b, x, y)) {
            if (!s->f40)
                s->selection = j;
            else if (j == s->selection && !Ov002_IsDialogChoiceEnabled(s, s->index))
                continue;
            if (Touch_IsHeld()) {
                b->f4 = 1;
                break;
            }
            if (Touch_IsReleased())
                press(b);
            break;
        }
    }
    if (index != s->index || focus != s->selection)
        moved(s);
}
