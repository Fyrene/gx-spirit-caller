#include "menu.h"
#include "controls.h"
#include "sound.h"
#include "card_list.h"
#include "game/scene2d.h"
#include "game/ov002_duel.h"
extern int func_ov002_021afaf0(void), func_ov002_021afbc4(void);
extern int func_ov002_0229f160(PcMenuButton *, int, int);
extern int func_ov002_022a16b0(void *);
extern void func_ov002_022aeb60(void *);
extern unsigned char data_ov002_022d1a9c[];
extern struct {
    char pad[0xd0];
    int state, busy;
} data_ov002_022d0f2c;
extern int data_ov002_022ca3d0[2];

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
        sound = b->kind == 1 || (b->kind == 15 && (unsigned)b->value == data_ov002_022cf16c.phase)
                    ? 0x42
                    : 0x3a;
    }
    if (data_ov002_022d0f2c.busy < delay)
        data_ov002_022d0f2c.busy = delay;
    Sound_PlayEffect(sound, -1, 0, delay == 2 ? 3 : 1);
}
static void dismiss(void) {
    func_ov002_022aeb60(data_ov002_022d1a9c);
    data_ov002_022d0f2c.state = 2;
}
static void tick(void) { Sound_PlayEffect(0x38, -1, 0, 3); }
static void moved(PcMenu *s) { Sound_PlayEffect(s->mode == 3 ? 0x48 : 0x38, -1, 0, 3); }
static int multi(PcMenu *s) { return func_ov002_021afaf0() > 1 || s->mode == -72; }
/* EUR 022ad134 */
static void list_keys(PcMenu *p) {
    if (gKeys.pressed & 1) {
        switch (p->cursor) {
        case 0:
            if (multi(p)) {
                p->selection = 1;
                if (func_ov002_022a0f8c(p, p->index))
                    press(p->buttons + p->selection);
            } else if (-p->mode > 5)
                press(p->buttons + p->selection);
            break;
        case 1:
            if (p->selection >= 0 && func_ov002_022a0f8c(p, p->index))
                press(p->buttons + p->selection);
            break;
        default:
            func_ov002_022ac9ec(p, p->cursor - 2);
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
            if (func_ov002_022a0f8c(p, p->index))
                press(p->buttons + p->selection);
        }
    } else if (gKeys.pressed & 0x400)
        dismiss();
    else if (gKeys.pressed & 4) {
        func_ov002_022ac9ec(p, (p->sort + 1) % 8);
        Sound_PlayEffect(0x3a, -1, 0, 1);
    } else if (gKeys.repeated & 0x30) {
        int delta = (gKeys.repeated & 0x20) ? -1 : 1;
        switch (p->cursor) {
        case 0:
            p->index += delta;
            if (p->index < 0)
                p->index = func_ov002_021afbc4() - 1;
            else if (delta > 0 && p->index >= func_ov002_021afbc4())
                p->index = 0;
            func_ov002_022a10fc(p, p->index);
            tick();
            break;
        case 1:
            if (multi(p)) {
                p->selection = !p->selection;
                if (p->selection == 1 && func_ov002_022ac028(p, p->index) > 0)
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
                p->selection = (func_ov002_022ac028(p, p->index) > 0) + 1;
            tick();
        } else if (p->cursor != 1) {
            p->cursor = 0;
            tick();
        }
    }
}
/* EUR 022a1e60 */
void func_ov002_022a1e60(PcMenu *s) {
    if (s->mode < 0) {
        list_keys(s);
        return;
    }
    int index = s->index, choice = s->selection;
    if ((gKeys.pressed & 1) || (gSharedState.padd58[0xe64 - 0xd58] & 2)) {
        if (choice < 0 || (s->f40 && !func_ov002_022a0f8c(s, index)))
            return;
        press(s->buttons + choice);
        return;
    }
    if (gKeys.pressed & 2) {
        if (s->cancel < 0 || (s->f40 && !func_ov002_022a0f8c(s, index)))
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
            func_ov002_022a10fc(s, s->index);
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
    if (func_ov002_022afcf0(slider)) {
        int index = slider->active ? slider->position : 0;
        if (s->scroll != index) {
            s->scroll = index;
            func_ov002_022ac67c(s);
        }
        return;
    }
    int n = func_ov002_021afbc4();
    if (n > 6)
        n = 6;
    if (y >= 24 && y < 40 && x >= 36 && x < 228 && Touch_IsPressed()) {
        func_ov002_022ac9ec(s, (x - 36) / 24);
        s->cursor = 0;
        Sound_PlayEffect(0x3a, -1, 0, 1);
        return;
    }
    PcMenuPoint pos, last;
    func_ov002_022a2a40(&pos, s, 0);
    if (y >= pos.y - 16 && y < pos.y + 16) {
        if (x < pos.x - 16) {
            if (s->scroll > 0 && --s->f50 <= -16) {
                s->f50 = -8;
                func_ov002_022a10fc(s, s->scroll - 1);
                tick();
                s->cursor = 0;
            }
            return;
        }
        func_ov002_022a2a40(&last, s, n - 1);
        if (x < last.x + 16) {
            if ((x - (pos.x - 20)) % 32 < 8)
                s->invalid = 1;
            else {
                int index = s->scroll + (x - (pos.x - 16)) / 32;
                if (s->index != index) {
                    func_ov002_022a10fc(s, index);
                    tick();
                    s->cursor = 0;
                } else if (Touch_IsPressedTwice()) {
                    n = func_ov002_021afaf0();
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
        if (s->scroll + 6 < func_ov002_021afbc4() && ++s->f50 >= 16) {
            s->f50 = 8;
            func_ov002_022a10fc(s, s->scroll + 6);
            tick();
            s->cursor = 0;
        }
        return;
    }
    s->f50 = 0;
    for (int i = 0; i < s->options; i++) {
        PcMenuButton *b = s->buttons + i;
        if (func_ov002_0229f160(b, x, y)) {
            s->selection = i;
            s->cursor = 1;
            if (func_ov002_022a0f8c(s, s->index)) {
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
        func_ov002_022a10fc(s, i);
    s->index = i;
}
/* EUR 022a19a8 */
void func_ov002_022a19a8(PcMenu *s) {
    int x, y;
    Touch_GetPoint(&x, &y);
    y -= func_ov002_022a16b0(s);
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
            if (y >= data_ov002_022ca3d0[i] && y < data_ov002_022ca3d0[i] + 16)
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
        if (func_ov002_0229f160(b, x, y)) {
            if (!s->f40)
                s->selection = j;
            else if (j == s->selection && !func_ov002_022a0f8c(s, s->index))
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
