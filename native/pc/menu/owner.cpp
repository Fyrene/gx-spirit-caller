/* The duel menu's card strip and its slider.
 * The static constructor __sinit_func_ov002_022ad5d8.cpp stores the slider's vtable (022cc4ec, its
 * functions from 022cc4f4) in data_ov002_022d11bc, the vtable holds 022ad5d8, and 022ad7e4 draws
 * the slider through it. Slider, Control and Menu are our names. */
#include "sprite.h"
#include <stddef.h>
#include <stdlib.h>

struct Control {
    virtual void draw() = 0;
};
struct Slider : Control, PcSliderState {
    void draw() override;
};
struct Menu {
    PcMenu state;
    Slider slider;
};
Menu data_ov002_022d11bc;

static_assert(offsetof(PcMenu,entries)==0x68 && offsetof(PcMenu,ids)==0x78 &&
              offsetof(PcMenu,work)==0xa0 && offsetof(PcMenu,buttons)==0x1a4 &&
              sizeof(PcMenu)==0x208, "x64 menu prefix");

PcMenu *pc_menu_state() { return &data_ov002_022d11bc.state; }
PcSliderState *pc_menu_slider(PcMenu *menu) {
    if(menu!=pc_menu_state()) abort();
    return &data_ov002_022d11bc.slider;
}
void pc_draw_menu_slider(PcMenu *menu) {
    if(menu!=pc_menu_state()) abort();
    data_ov002_022d11bc.slider.draw();
}

/* Draw the knob and the two arrows. */
void Slider::draw() {
    Sprite s{};
    int moved, knob;
    if (!active) return;
    s.attr = 0x80006400;
    s.tile = 0x5000;
    if (mode == 3) moved = value;
    else moved = ((max - min) * (position - start) + (end - start) / 2) / (end - start);
    knob = x + offset;
    knob += moved;
    setPosition(&s, knob, y + 3);
    setTile(&s, 0x11200 + ((selected != -1) << 9));
    drawSprite(&s);
    setPosition(&s, x, y + 3);
    setTile(&s, 0x11600 + ((choice == -1) << 9));
    drawSprite(&s);
    setPosition(&s, x + offset + max, y + 3);
    setTile(&s, 0x11a00 + ((choice == 1) << 9));
    drawSprite(&s);
}
