#include "../pc/card_text.h"
static void check_card_text(void)
{
    PcCardText *state = CardText_GetState();
    CHECK(state == &gCardText);
    *state = (PcCardText){.more=1, .width=3, .end=97};
    CardText_SetView(2);
    CHECK(state->dirty && state->mode==2 && !CardText_IsEnabled());
    CHECK(!CardText_Update() && !state->ticks);
    state->active=1;
    CHECK(CardText_Update() && state->ticks==1 && state->end==97);
    CHECK(!CardText_HasMore());
    state->enabled=1;
    CHECK(CardText_IsEnabled()==1 && CardText_HasMore());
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

static uint16_t card_map[32*32];
static int draws[4], draw_count;
static void *test_card_map(int layer) { CHECK(layer==2); return card_map; }
static void observe_language(int language) { CHECK(draw_count==0); draws[draw_count++]=language; }
static void observe_name(void) { CHECK(draw_count==1); draws[draw_count++]=gCardText.id; }
static void observe_data(void) { CHECK(draw_count==2); draws[draw_count++]=gCardText.id; }
static void observe_page(int next) {
    CHECK(!next && draw_count==3);
    draws[draw_count++]=gCardText.id;
    gCardText.phase=1;
}
static void check_card_selection(void)
{
    const PcCardTextRender render={test_card_map,observe_language,observe_name,observe_data,observe_page};
    for (int mode=0; mode<3; ++mode) {
        gCardText=(PcCardText){.active=1,.background=2,.mode=mode};
        draw_count=0;
        pc_set_card(&gCardText,4350,2,&render);
        CHECK(draw_count==4 && draws[0]==2 && draws[1]==4350);
        CHECK(draws[2]==(mode==1 ? 0 : 4350) && draws[3]==(mode ? 0 : 4350));
        CHECK(gCardText.id==4350 && gCardText.phase==!mode && !gCardText.dirty);
        pc_set_card(&gCardText,4350,2,&render);
        CHECK(draw_count==4);
    }
    memset(card_map,0xff,sizeof card_map);
    pc_card_indicator(card_map,32,1);
    CHECK(card_map[0x27b]==0x42db && card_map[0x2bf]==0x42e9);
    CHECK(card_map[0x27a]==0xffff && card_map[0x280]==0xffff);
    pc_card_indicator(card_map,36,1);
    CHECK(!card_map[0x27b] && !card_map[0x2bf]);
    pc_card_indicator(card_map,80,1);
    CHECK(card_map[0x27b]==0x4290);
    pc_set_card(&gCardText,-1,2,&render);
    CHECK(!card_map[0x27b] && !card_map[95] && card_map[96]==0xffff);
    CHECK(gCardText.id==-1 && !gCardText.enabled);
    gCardText=(PcCardText){0};
}
