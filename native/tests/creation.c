#include "game/ov014_core.h"
#include "keyboard_refs.h"
#include <stdio.h>
#include <string.h>

#define CHECK(expr) do { if (!(expr)) { fprintf(stderr, "failed: %s\n", #expr); return 1; } } while (0)

extern char data_ov005_021b1e6c[],data_ov005_021b1e4c[];
static uint32_t word(const char *p) {
    uint32_t value;
    memcpy(&value,p,sizeof value);
    return value;
}
static CharaMakeMenu menu;
static char font[FONT_MEMORY_SIZE];
int main(void) {
    CHECK((uintptr_t)menu.name>UINT32_MAX && (uintptr_t)font>UINT32_MAX);
    strcpy(menu.name,"Fyrene");
    CHECK(func_ov005_021ad018(menu.name,KEYBOARD_FIRST_NAME)==1);
    CHECK(word(data_ov005_021b1e6c+8)==KEYBOARD_FIRST_NAME);
    CHECK(func_ov005_021ad030(font,sizeof font)==1);
    CHECK(keyboard_font(word(data_ov005_021b1e4c+8))==font);
    CHECK(word(data_ov005_021b1e4c+12)==sizeof font);
    CHECK(keyboard_name(word(data_ov005_021b1e6c+0x44))==menu.name);
    CHECK(!word(data_ov005_021b1e6c+0x48));
    CHECK(func_ov005_021ad018(menu.name,KEYBOARD_NAME)==1);
    CHECK(word(data_ov005_021b1e6c+8)==KEYBOARD_NAME);
    CHECK(!strcmp(keyboard_name(word(data_ov005_021b1e6c+0x44)),"Fyrene"));
    puts("Keyboard name and font references above 4 GiB passed");
    CharaMakePlayer player = {.hair=33, .face=2, .clothes=3, .disk=4};
    CHECK(Ov014_GetLooks(&player) == (1 | 2<<5 | 3<<10 | 4<<15));
    const u16 palette[] = {31, 992, 31744};
    u16 out[3];
    for (int t=0;t<=64;t++) {
        data_021040ac.frame=t;
        CHECK(Ov014_PulseColours(NULL,out,palette,3,0)==3);
        int gray=31*(t>32?64-t:t)/32;
        for (int i=0;i<3;i++) CHECK(out[i]==(palette[i] | gray*1057));
    }
    REG_DB_DISPCNT=PLANES(31)|1;
    REG_DB_BG0OFS=REG_DB_BG1OFS=123;
    CHECK(Ov014_CloseDialog(NULL)==1);
    CHECK(REG_DB_DISPCNT==(PLANES(28)|1));
    CHECK(!REG_DB_BG0OFS && !REG_DB_BG1OFS);
    GX_SetBankForLCDC(511);
    GX_SetBankForOBJExtPltt(32);
    GX_BeginLoadOBJExtPltt();
    CHECK(host_io[0x245]==0x80);
    GX_LoadOBJExtPltt(palette,512,sizeof palette);
    Vram_EndSpritePaletteLoad();
    CHECK(!memcmp(extended_obj[0]+512,palette,sizeof palette) && host_io[0x245]==0x85);
    GXx_SetMasterBrightness_(REG_MASTER_BRIGHT,-16);
    CHECK(*REG_MASTER_BRIGHT==0x8010);
    puts("Character looks, palette cycle, dialog layers, OBJ bank and brightness passed");
    return 0;
}
