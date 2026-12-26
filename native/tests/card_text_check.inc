#include "../pc/card_text.h"
static void check_card_text(void)
{
    PcCardText *state = CardText_GetState();
    CHECK(state == &gCardText);
    *state = (PcCardText){.more=1, .width=3, .end=97};
    func_0202cc8c(2);
    CHECK(state->dirty && state->mode==2 && !func_0202c9a0());
    CHECK(!CardText_Update() && !state->ticks);
    state->active=1;
    CHECK(CardText_Update() && state->ticks==1 && state->end==97);
    CHECK(!CardText_HasMore());
    state->enabled=1;
    CHECK(func_0202c9a0()==1 && CardText_HasMore());
    CHECK(CardText_Update() && state->end==98);
    CHECK(CardText_Update() && state->end==0 && state->ticks==3);
    unsigned char tiles[0x5201];
    memset(tiles,0xaa,sizeof tiles);
    pc_start_page(state,tiles,0);
    CHECK(!CardText_HasMore() && state->phase==1);
    for (size_t i=0; i<sizeof tiles; ++i)
        CHECK(tiles[i]==((i>=0x24e0 && i<0x5200)?0:0xaa));
    *state=(PcCardText){0};
}
