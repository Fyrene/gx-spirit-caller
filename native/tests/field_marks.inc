#include "field_menu.h"
#include "effect_audio.h"
#include "game/ov002_duel.h"
extern void *Ov002_GetListCard(int);
extern unsigned short gOv002_ActionMenu[];
static int mark_sounds;
static int mark_sound(int id, int b, int c, int d) {
    if (id != 0x36 || b != -1 || c || d != 1)
        abort();
    return ++mark_sounds;
}
static int mark_tiles(const char *name, int offset) {
    u8 *file = File_Load(name, 4, 0);
    CHECK(file);
    size_t n = card_length(file);
    size_t p = 16;
    while (p + 32 <= n && memcmp(file + p, "OBJD", 4)) {
        unsigned length;
        memcpy(&length, file + p + 4, 4);
        CHECK(length >= 8);
        p += length;
    }
    CHECK(p + 32 <= n);
    unsigned metadata, length;
    memcpy(&metadata, file + p + 12, 4);
    memcpy(&length, file + p + 28, 4);
    p += 32 + ((metadata + 3) & ~3u);
    CHECK(length && p + length <= n && offset + length <= 0x20000);
    CHECK(!memcmp(file + p, host_obj_tiles[1] + offset, length));
    Memory_Free(file);
    return 0;
}
/* 022a8084 / 022a8190: index only within the EUR sixteen-entry array.
 * Exercise the actual dispatch targets, including rejected counts. */
static int check_chain_stack(void) {
    _Static_assert(offsetof(PcFieldMenu,chainCount)==0x5e4 &&
                   sizeof(((PcFieldMenu *)0)->chain)==32,"EUR chain stack");
    void *sdat=func_02006c0c("sound/sound_data.sdat",4,0);
    void *sounds=func_02006c0c("sound/ds_data_hed.sdat",4,0);
    CHECK(sdat && sounds && pc_effect_attach(sdat,card_length(sdat)));
    CHECK(pc_sound_open(sounds,card_length(sounds),pc_effect_driver()));
    static int16_t pcm[120000];
    int calls=0,used=duel_live_bytes(0);
    for(int side=0;side<2;side++) for(int kind=0;kind<32;kind++){
        PcFieldMenu actual,expected;
        memset(&actual,0xa7,sizeof actual);
        actual.chainCount=0;
        memcpy(&expected,&actual,sizeof actual);
        for(int count=1;count<=16;count++){
            Ov002_AddChainLinkDisplay(&actual,side,kind,count-1);
            CHECK(!memcmp(&actual,&expected,sizeof actual));
            CHECK(!pc_effect_mix(pcm,1));
            Ov002_AddChainLinkDisplay(&actual,side,kind,count);
            size_t samples=pc_effect_mix(pcm,120000);
            CHECK(samples && samples<120000);
            u16 entry=side+2*kind;
            memcpy((char *)&expected+0x5c4+(count-1)*2,&entry,2);
            expected.chainCount=count;
            expected.chainTimer=16;
            CHECK(!memcmp(&actual,&expected,sizeof actual));
            calls+=2;
        }
        for(int count=16;count>0;count--){
            Ov002_StartResolvingLinkDisplay(&actual,count-1);
            CHECK(!memcmp(&actual,&expected,sizeof actual));
            CHECK(!pc_effect_mix(pcm,1));
            Ov002_StartResolvingLinkDisplay(&actual,count);
            size_t samples=pc_effect_mix(pcm,120000);
            CHECK(samples && samples<120000);
            expected.chainCount=count-1;
            expected.chainTimer=-16;
            CHECK(!memcmp(&actual,&expected,sizeof actual));
            calls+=2;
        }
        CHECK(duel_live_bytes(0)==used);
    }
    pc_sound_close();
    pc_effect_detach();
    printf("chain stack: %d calls\n",calls);
    return 0;
}
static int check_field_marks(void) {
    CHECK(!check_chain_stack());
    PcFieldMenu m = {0};
    unsigned *entry = Ov002_GetListCard(0);
    unsigned saved = *entry;
    *entry = 0x4021;
    Ov002_MarkTributeOrFusionMaterial(&m.marks, 0, 0, 0, 1);
    CHECK(*entry == 0x21 && m.marks.count == 1 && m.marks.active == 1);
    CHECK(!mark_tiles("/Duel2D/fusion.LZ5bg", 0xae80));
    Ov002_ConsumeMaterialMark(&m.marks, 0, 0, 0, 1);
    CHECK(*entry == 0x4021 && !m.marks.count && !m.marks.active && m.marks.selected == 1 &&
          m.marks.timer == 32);
    *entry = saved;
    Ov002_MarkTributeOrFusionMaterial(&m.marks, 1, 0, 0, 0);
    Ov002_MarkTributeOrFusionMaterial(&m.marks, 1, 0, 0, 0);
    CHECK(m.marks.count == 1 && m.marks.selected == -1);
    CHECK(!mark_tiles("/Duel2D/tribute.LZ5bg", 0xae80));
    Ov002_ConsumeMaterialMark(&m.marks, 1, 0, 0, 0);
    CHECK(!m.marks.count && !m.marks.active);
    pc_chain_mark_add(&m, 1, 8, 2, mark_sound);
    CHECK(!mark_sounds && !m.chainCount);
    pc_chain_mark_add(&m, 1, 8, 1, mark_sound);
    pc_chain_mark_add(&m, 0, 3, 2, mark_sound);
    CHECK(mark_sounds == 2 && m.chain[0] == 17 && m.chain[1] == 6 && m.chainTimer == 16);
    CHECK(!mark_tiles("/Duel2D/chain_anime.LZ5bg", 0xb980));
    pc_chain_mark_remove(&m, 1, mark_sound);
    CHECK(mark_sounds == 2 && m.chainCount == 2);
    pc_chain_mark_remove(&m, 2, mark_sound);
    CHECK(mark_sounds == 3 && m.chainCount == 1 && m.chainTimer == -16);
    int old = gOv002_Duel.selectionKind;
    unsigned short first = gOv002_ActionMenu[0];
    gOv002_ActionMenu[0] = 1;
    gOv002_Duel.selectionKind = 1;
    Ov002_LoadSelectionCursor((char *)&m);
    CHECK(!mark_tiles("/Duel2D/draw_icon_#.LZ5bg", 0xb980));
    gOv002_Duel.selectionKind = 0;
    Ov002_LoadSelectionCursor((char *)&m);
    CHECK(!mark_tiles("/Duel2D/cursor_sel.LZ5bg", 0xb980));
    gOv002_Duel.selectionKind = old;
    gOv002_ActionMenu[0] = first;
    Ov002_LoadOpponentWaitIcon((char *)&m);
    CHECK(!mark_tiles("/duel2d/operating.LZ5bg", 0xc980));
    return 0;
}
static int check_cursor(void) {
    extern unsigned char gOv002_DuelScene[];
    PcFieldMenu menu = {0};
    const u8 *oam = host_oam + 1024;
    int mode, old = gOv002_DuelInfo[1];
    memcpy(&mode, gOv002_DuelScene + 0xd0, 4);
    memset(gOv002_DuelScene + 0xd0, 0, 4);
    gOv002_DuelInfo[1] = 0;
    unsigned short saved = gOv002_ActionMenu[0];
    gOv002_ActionMenu[0] = 0;
    for (int side = 0; side < 2; side++) {
        Ov002Slot *slot = &gOv002_Duel.players[side].slots[1];
        Ov002Slot prior = *slot;
        slot->card = (Ov002CardWord){0};
        menu.cursor = 0x4002 | side;
        for (int angle = 0; angle <= 8; angle += 8) {
            menu.angle = angle;
            NNS_G2dInitOamManagerModule();
            CHECK(NNS_G2dGetNewOamManagerInstance(gOv002_BoardOamManager, 0, 128, 0, 32, 1));
            Ov002_DrawBoardCursor(&menu);
            NNS_G2dApplyOamManagerToHW(gOv002_BoardOamManager);
            CHECK(oam[4] == 4 && oam[5] == 4);
            u16 color;
            memcpy(&color, host_palette + 0x61e, 2);
            CHECK(color == (angle  ? 0x7fff
                            : side ? (31 | (24 << 5) | (28 << 10))
                                   : ((31 << 5) | (30 << 10))));
        }
        slot->card = (Ov002CardWord){.id = 4007, .index = 49, .player = side};
        menu.marks = (PcFieldMarks){0};
        Ov002_MarkTributeOrFusionMaterial(&menu.marks, side, 1, 0, 0);
        for (int fade = 0; fade <= 1; fade++) {
            if (fade)
                Ov002_ConsumeMaterialMark(&menu.marks, side, 1, 0, 0);
            NNS_G2dInitOamManagerModule();
            CHECK(NNS_G2dGetNewOamManagerInstance(gOv002_BoardOamManager, 0, 128, 0, 32, 1));
            Ov002_DrawMaterialMarks(&menu);
            NNS_G2dApplyOamManagerToHW(gOv002_BoardOamManager);
            CHECK(oam[4] == 0x5d && oam[5] == 0x15);
            CHECK((oam[1] & 7) == (fade ? 7 : 1));
            if (fade)
                CHECK(host_io[0x1052] == 16 && host_io[0x1053] == 0);
        }
        *slot = prior;
    }
    memcpy(gOv002_DuelScene + 0xd0, &mode, 4);
    gOv002_DuelInfo[1] = old;
    gOv002_ActionMenu[0] = saved;
    return 0;
}
