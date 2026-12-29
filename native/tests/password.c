#include "game/ov009_core.h"
#include "controls.h"
#include <stdio.h>
#include "card.h"
#include "resources.h"
#include "shop/catalog.h"
#include "effect_audio.h"
#include <nitro/gx.h>
extern int Card_GetOwnedCount(int card);
extern unsigned short Card_GetIndex(int id);

#define CHECK(x) do { if (!(x)) { fprintf(stderr, "password line %d\n", __LINE__); return 1; } } while (0)

#include <string.h>
extern unsigned int Card_GetId(int index);
extern int pc_password_resources(void);
extern u16 gOv009_CursorColours[6];
extern u8 gOv009_CursorTiles[16];

_Static_assert(offsetof(Save,spiritStates[12].level)==0xa00+2*0x70 &&
               sizeof gSave.spiritStates[12].level==2,"discount level alias");
_Static_assert(offsetof(Save,unk1864)==0x1864 && sizeof gSave.collectedPacks==4,"pack bits");
_Static_assert(sizeof(Button)==12 && offsetof(Button,x)==0 && offsetof(Button,y)==2 &&
               offsetof(Button,priority)==8 && offsetof(Button,list)==10,"EUR picture halfwords");

#include "script_data.h"

static int password_art(const char *scripts) {
    CHECK(duel_script_data_load(scripts));
    u16 icons[12], colours[5];
    u8 tiles[16];
    CHECK(pc_password_resources());
    CHECK(card_overlay_data(9,0x21adad8-0x21aa4a0,icons,sizeof icons));
    CHECK(!memcmp(icons,&gOv009_MoneyIcon,sizeof(Button)));
    CHECK(!memcmp(icons+6,&gOv009_MoneyBox,sizeof(Button)));
    CHECK(card_overlay_data(9,0x21ad84c-0x21aa4a0,colours,sizeof colours));
    CHECK(card_overlay_data(9,0x21ad82c-0x21aa4a0,tiles,sizeof tiles));
    CHECK(!memcmp(colours,gOv009_CursorColours,sizeof colours));
    CHECK(!memcmp(tiles,gOv009_CursorTiles,sizeof tiles));
    puts("password: EUR cursor and money icons OK");
    return 0;
}

static int password_views(Keypad *keypad) {
    static Save before;
    memcpy(&before,&gSave,sizeof before);
    int zero=0;
    for(int i=1;i<1460;i++){
        int id=Card_GetId(i);
        unsigned pack=Card_GetPack(id);
        CHECK(pack<=31);
        zero+=pack==0;
        Card_SetMark(id,0,0);
        /* EUR TST at 021ad1f4 shifts 1 by the low byte of pack-1.
           For pack zero this gives shift 255 and a clear test. */
        for(unsigned bit=0;bit<32;bit++){
            u32 mask=1u<<bit;
            memcpy((unsigned char*)&gSave+0x1864,&mask,sizeof mask);
            CHECK(Ov009_IsCardAvailable(keypad,id)==(pack==bit+1));
        }
        gSave.collectedPacks=0;
        Card_SetMark(id,0,1);
        CHECK(Ov009_IsCardAvailable(keypad,id));
    }
    memcpy(&gSave,&before,sizeof before);
    printf("password: 48147 availability checks, %d without a pack\n",zero);
    return 0;
}

int main(int argc, char **argv) {
    static const int code[4][4] = {
        {1,2,3,KEY_CODE_EMPTY}, {4,5,6,KEY_CODE_ERASE_ALL},
        {7,8,9,KEY_CODE_OK}, {0,KEY_CODE_LEFT,KEY_CODE_RIGHT,KEY_CODE_OK}
    };
    Keypad keypad = {0};
    Button area = {33,21,190,136,0,0};
    /* Probe independent taps. A one-pixel continuous sweep is filtered by
     * the original Touch_Update before the keypad sees it. */
    for (int y = 20; y <= 157; ++y) {
        for (int x = 32; x <= 223; ++x) {
            Touch_Init();
            pc_sample_controls(0, 1, x, y);
            Ov009_FindTouchedKey(&keypad);
            int inside = x >= 33 && x <= 222 && y >= 21 && y <= 156;
            CHECK(Ov009_IsButtonTouched(&keypad, &area) == inside);
            int column = x < 78 ? 0 : x < 123 ? 1 : x < 168 ? 2 : 3;
            int expected = inside ? code[(y-21)/34][column] : KEY_CODE_NONE;
            CHECK(Ov009_GetKeyCode(&keypad) == expected);
        }
    }
    /* A held stylus crossing the column boundary, then a release. */
    Touch_Init();
    pc_sample_controls(0, 1, 77, 21);
    pc_sample_controls(0, 1, 78, 21);
    pc_sample_controls(0, 1, 79, 21);
    Ov009_FindTouchedKey(&keypad);
    CHECK(Ov009_GetKeyCode(&keypad) == 2);
    pc_sample_controls(0, 0, 79, 21);
    CHECK(!Ov009_IsButtonTouched(&keypad, &area));
    u16 colours[] = {0,0x1234,0x7fff}, dest[3];
    for (int f = 0; f <= 64; f += 32) {
        gSharedState.frame = f;
        Ov009_PulseColours(&keypad, dest, colours, 3, 0);
        for (int i = 0; i < 3; ++i)
            CHECK(dest[i] == (f == 32 ? 0x7fff : colours[i]));
    }
    puts("password: 26496 touch positions, release and palette pulse");
    CHECK((argc == 2 || argc == 3) && card_open_eur(argv[1]));
    if(argc==3) CHECK(!password_art(argv[2]));
    DuelCardTables tables = {0};
    pc_bind_card_tables(&tables);
    CardData_Load(1);
    CHECK(!password_views(&keypad));
    const int *codes = func_02006c0c("bin/CARD_Pass.bin", 4, 0);
    const u16 *prices = func_02006c0c("bin/CARD_PwCost.bin", 4, 0);
    CHECK(codes && prices && Card_FindByPassword(0) == -1);
    int allocated = duel_live_bytes(0);
    int ids[] = {4507,5418,4828};
    for (int i = 0; i < 3; ++i) {
        int id = ids[i], index = Card_GetIndex(id);
        CHECK(index && index < (int)(card_length(codes)/sizeof *codes));
        CHECK(index < (int)(card_length(prices)/sizeof *prices));
        CHECK(Card_FindByPassword(codes[index]) == id);
        CHECK(Ov009_GetCardPrice(&keypad,id) == prices[index]);
        unsigned pack = Card_GetPack(id);
        CHECK(pack && pack < 32);
        gSave.collectedPacks = 0;
        Card_SetMark(id,0,0);
        CHECK(!Ov009_IsCardAvailable(&keypad,id));
        gSave.collectedPacks = 1u << (pack-1);
        CHECK(Ov009_IsCardAvailable(&keypad,id));
        gSave.collectedPacks = 0;
        Card_SetMark(id,0,1);
        CHECK(Ov009_IsCardAvailable(&keypad,id));
        CHECK(duel_live_bytes(0) == allocated);
        printf("card %d pack %u price %u\n", id, pack, prices[index]);
    }
    /* The acquired-card dialog still needs the name and index tables. */
    void *sdat = func_02006c0c("sound/sound_data.sdat",4,0);
    CHECK(sdat && pc_effect_attach(sdat,card_length(sdat)));
    void *sounds = func_02006c0c("sound/ds_data_hed.sdat",4,0);
    CHECK(sounds && pc_sound_open(sounds,card_length(sounds),pc_effect_driver()));
    GameText_Load(1);
    Text_SetLanguage(1);
    static char fonts[0x90000];
    Text_LoadFontsTo(0x24,fonts,sizeof fonts);
    GX_SetBankForSubBG(VRAM_H);
    REG_DB_BG0CNT = (2 << 14) | (11 << 8);
    REG_DB_BG1CNT = (2 << 14) | (13 << 8);
    gOv009_Keypad.digits = 0xffffffffu;
    CHECK(!Ov009_CheckPassword(&gOv009_Keypad) && gOv009_Keypad.step == STEP_TYPE);
    int code5418 = codes[Card_GetIndex(5418)];
    gOv009_Keypad.digits = 0;
    for (int i = 0; i < 8; ++i, code5418 /= 10)
        gOv009_Keypad.digits |= (unsigned)(code5418 % 10) << (i * 4);
    const int expectedPrice[] = {960,910,850,1000};
    for (int level = 0; level < 4; ++level) {
        gSave.looks = level < 3 ? 13u << LOOKS_SPIRIT_SHIFT : 0;
        u16 raw=(u16)level;
        memcpy((unsigned char*)&gSave+0xae0,&raw,sizeof raw);
        CHECK(!Ov009_CheckPassword(&gOv009_Keypad));
        CHECK(gOv009_Keypad.step == STEP_CHECK && gOv009_Keypad.card == 5418);
        CHECK(gOv009_Keypad.price == expectedPrice[level]);
        CHECK(gOv009_Dialog.text == TEXT_CHECKING && gOv009_Display.state == DISPLAY_CHECKING);
        Ov009_CloseDialog(&gOv009_Dialog);
    }
    gOv009_Display.card = 5418;
    int price = Ov009_GetCardPrice(&keypad,5418);
    CHECK(gOv009_Keypad.price == price);
    gSave.passwordPointsSpent = 10000 - price;
    gSave.passwordCardsBought = 0x12340009;
    Dialog *dialog = &gOv009_Dialog;
    for (int i = 0; i < 3; ++i) {
        gSave.points = price - (i == 0);
        CHECK(Ov009_OpenDialog(dialog,DIALOG_PRICE));
        CHECK(dialog->type == (i ? DIALOG_YES_NO : DIALOG_OK));
        for (int f = 0; f < 8; ++f) {
            pc_sample_controls(0,0,0,0);
            CHECK(!Ov009_UpdateDialog(dialog));
        }
        CHECK(dialog->phase == DIALOG_WAITS);
        pc_sample_controls(i == 1 ? KEY_B : KEY_A,0,0,0);
        CHECK(!Ov009_UpdateDialog(dialog));
        CHECK(Card_GetOwnedCount(5418) == (i == 2));
        CHECK(Card_HasMark(5418,6) == (i == 2));
        CHECK(gSave.points == (unsigned)(i == 2 ? 0 : price - (i == 0)));
        CHECK(gSave.passwordCardsBought == 0x12340009 + (i == 2));
        CHECK(gSave.passwordPointsSpent == (i == 2 ? 10000 : 10000 - price));
        CHECK((gSave.titles[0] & 12) == (i == 2 ? 12u : 0u));
        pc_sample_controls(0,0,0,0);
        for (int f = 0; f < 8; ++f)
            CHECK(Ov009_UpdateDialog(dialog) == (f == 7 && i != 2));
        if (i == 2)
            CHECK(dialog->text == TEXT_ACQUIRED);
        Ov009_CloseDialog(dialog);
    }
    puts("price refusal, cancel and purchase including both titles");
    Text_FreeFonts();
    GameText_Free();
    CardData_Free();
    pc_sound_close();
    pc_effect_detach();
    return 0;
}
