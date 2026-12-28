/* EUR GX and G2 accessors. Use the SDK mode tables, independent of the
 * renderer. Test only offsets inside the selected physical backing. */
#include "nitro/g2.h"
#include "nitro/gx.h"
#include "nitro/gx_load.h"
#include "nitro/mi.h"
#include "bg_banks.h"
#include <stdio.h>
#include <stdlib.h>

#define CHECK(x) do { if (!(x)) { fprintf(stderr, "%d: %s\n", __LINE__, #x); return 1; } } while (0)
typedef unsigned short *(*Screen)(void);
typedef void *(*Tiles)(void);
extern void *Layer_GetTiles(int);
extern unsigned char host_obj_tiles[2][0x40000];
static const Screen maps[2][4] = {
    {G2_GetBG0ScrPtr,G2_GetBG1ScrPtr,G2_GetBG2ScrPtr,G2_GetBG3ScrPtr},
    {G2S_GetBG0ScrPtr,G2S_GetBG1ScrPtr,G2S_GetBG2ScrPtr,G2S_GetBG3ScrPtr}
};
static const Tiles chars[2][4] = {
    {G2_GetBG0CharPtr,G2_GetBG1CharPtr,G2_GetBG2CharPtr,G2_GetBG3CharPtr},
    {Vram_GetBankBaseCD,Vram_GetBankBaseE,G2S_GetBG2CharPtr,G2S_GetBG3CharPtr}
};

static unsigned check_bases(int sub, unsigned layer, int tiles) {
    /* T ordinary screen, B bitmap when bit 7 set, L large bitmap, - absent. */
    static const char *const modes[2][4] = {
        {"TTTTTTTT","TTTTTTTT","TTTTTBL-","TTTBBB--"},
        {"TTTTTTTT","TTTTTTTT","TTTTTB--","TTTBBB--"}
    };
    unsigned char *io = host_io + 4096*sub;
    unsigned char *base = host_vram + (sub ? 0x80000 : 0);
    unsigned mismatches = 0, checks = 0;
    for (unsigned mode=0; mode<8; mode++)
        for (unsigned bit=0; bit<2; bit++)
            for (unsigned page=0; page<8; page++)
                for (unsigned index=0; index<(tiles ? 16u : 32u); index++) {
                    uint32_t display = mode | (page << (tiles ? 24 : 27));
                    uint16_t cnt = (bit << 7) | (index << (tiles ? 2 : 8));
                    memcpy(io, &display, 4);
                    memcpy(io+8+2*layer, &cnt, 2);
                    unsigned off = sub ? 0 : page * 65536;
                    int valid = 1;
                    if (tiles) {
                        /* The BG2 character getter uses bit 7 also in modes 6/7. */
                        if (layer==2 && bit && mode>=5) valid = 0;
                        if (layer==3 && (mode>=6 || (bit && mode>=3))) valid = 0;
                        off += index * 16384;
                    } else {
                        switch (modes[sub][layer][mode]) {
                        case '-': valid = 0; break;
                        case 'L': off = 0; break;
                        case 'B': off = bit ? index*16384 : off+index*2048; break;
                        default: off += index*2048; break;
                        }
                    }
                    if (off >= (sub ? 0x20000u : 0x80000u)) continue;
                    /* Stay in range on the pre-fix implementation too. */
                    if (tiles && index*16384+(sub?0:page*65536) >= (sub?0x20000u:0x80000u)) continue;
                    void *got = tiles ? chars[sub][layer]() : (void *)maps[sub][layer]();
                    if (tiles && Layer_GetTiles(sub*5+layer)!=got) mismatches++;
                    checks++;
                    if (got != (valid ? base+off : NULL)) mismatches++;
                }
    printf("engine=%d BG%u %s checks=%u mismatches=%u\n",sub,layer,tiles?"tiles":"map",checks,mismatches);
    return mismatches;
}

int main(void) {
    unsigned differences = 0;
    CHECK(Layer_GetTiles(4)==host_obj_tiles[0] && Layer_GetTiles(9)==host_obj_tiles[1]);
    CHECK(!Layer_GetTiles(-1) && !Layer_GetTiles(10) && !Layer_GetTiles(255));
    for (int sub=0; sub<2; sub++) {
        unsigned char *io = host_io + sub*4096;
        for (unsigned layer=0; layer<4; layer++)
            for (int tiles=0; tiles<2; tiles++)
                differences += check_bases(sub,layer,tiles);
        for (int level=-16; level<=16; level++) {
            GXx_SetMasterBrightness_((volatile unsigned short *)(io+0x6c),level);
            unsigned short raw;
            memcpy(&raw,io+0x6c,2);
            CHECK(raw == (level<0 ? 32768-level : level ? 16384+level : 0));
        }
        for (int a=0; a<=16; a++)
            for (int mask=0; mask<64; mask++) {
                G2x_SetBlendAlpha_(io+0x50,mask,63-mask,a,16-a);
                CHECK(io[0x50] == (64|mask) && io[0x51]==63-mask);
                CHECK(io[0x52]==a && io[0x53]==16-a);
            }
    }
    for (unsigned m=0; m<8; ++m) {
        uint32_t value = 0xa5a55a58u;
        memcpy(host_io+4096, &value, 4);
        GXS_SetGraphicsMode(m);
        uint32_t actual;
        memcpy(&actual, host_io+4096, 4);
        CHECK(actual == (value|m));
    }
    printf("total differences=%u\n", differences);
    return differences != 0;
}
