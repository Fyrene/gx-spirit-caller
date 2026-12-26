/* EUR Save_SetOwnerName. The caller supplies the console profile
 * explicitly rather than reading a host account or device name. */
#include "game/scene2d.h"
#include "game_save.h"
#include <string.h>

static struct {
    uint16_t text[10];
    unsigned count;
    unsigned language;
} info = {.language = 2};

int pc_set_owner(unsigned language, const uint16_t *name, unsigned count) {
    if (language < 1 || language > 5 || count > 10 || (count && !name))
        return 0;
    info.language = language;
    info.count = count;
    if (count)
        memcpy(info.text, name, count * sizeof(*name));
    return 1;
}

int Save_GetConsoleLanguage(void) {
    if (gSharedState.version != 2)
        return 1;
    return info.language == 2 ? 3 : info.language == 3 ? 2 : (int)info.language;
}

void Save_SetOwnerName(void) {
    char out[0x20];
    char *p = out;
    unsigned i;

    if (gSave.language == 0) {
        for (i = 0; i < info.count; i++) {
            unsigned c = info.text[i];
            if (c >= 0x30u && c <= 0x39u) {
                int v = c - 0x30;
                v += 0x824f;
                p[0] = (unsigned short)v >> 8; p[1] = v; p += 2;
            } else if (c >= 0x41u && c <= 0x5au) {
                int v = c - 0x41;
                v += 0x8260;
                p[0] = (unsigned short)v >> 8; p[1] = v; p += 2;
            } else if (c >= 0x61u && c <= 0x7au) {
                int v = c - 0x61;
                v += 0x8281;
                p[0] = (unsigned short)v >> 8; p[1] = v; p += 2;
            } else if (c >= 0x3041u && c <= 0x3093u) {
                int v = c - 0x3041;
                v += 0x829f;
                p[0] = (unsigned short)v >> 8; p[1] = v; p += 2;
            } else if (c >= 0x30a1u && c <= 0x30f6u) {
                int v = c - 0x30a1;
                v += 0x8340;
                v += (v > 0x837e);
                p[0] = (unsigned short)v >> 8; p[1] = v; p += 2;
            } else {
                int v = 0x8148;
                switch(c) {
                case 0x20: v = 0x8140; break;
                case 0x21: v = 0x8149; break;
                case 0x22: v = 0x8168; break;
                case 0x23: v = 0x8194; break;
                case 0x24: v = 0x8190; break;
                case 0x25: v = 0x8193; break;
                case 0x26: v = 0x8195; break;
                case 0x27: v = 0x8166; break;
                case 0x28: v = 0x8169; break;
                case 0x29: v = 0x816a; break;
                case 0x2a: v = 0x8196; break;
                case 0x2b: v = 0x817b; break;
                case 0x2c: v = 0x8143; break;
                case 0x2d: v = 0x817c; break;
                case 0x2e: v = 0x8144; break;
                case 0x2f: v = 0x815e; break;
                case 0x3a: v = 0x8146; break;
                case 0x3b: v = 0x8147; break;
                case 0x3c: v = 0x8183; break;
                case 0x3d: v = 0x8181; break;
                case 0x3e: v = 0x8184; break;
                case 0x3f: v = 0x8148; break;
                case 0x40: v = 0x8197; break;
                case 0x5b: v = 0x816d; break;
                case 0x5c: v = 0x815f; break;
                case 0x5d: v = 0x816e; break;
                case 0x5e: v = 0x814f; break;
                case 0x5f: v = 0x8151; break;
                case 0x7b: v = 0x816f; break;
                case 0x7d: v = 0x8170; break;
                case 0x3000: v = 0x8140; break;
                case 0x3001: v = 0x8141; break;
                case 0x3002: v = 0x8142; break;
                case 0xff1f: v = 0x8148; break;
                case 0xff01: v = 0x8149; break;
                case 0xff3e: v = 0x814f; break;
                case 0x30fc: v = 0x815b; break;
                case 0xff0f: v = 0x815e; break;
                case 0xff3c: v = 0x815f; break;
                case 0xff5e: v = 0x8160; break;
                case 0xff5c: v = 0x8162; break;
                case 0xff5b: v = 0x816f; break;
                case 0xff5d: v = 0x8170; break;
                case 0x300c: v = 0x8175; break;
                case 0x300d: v = 0x8176; break;
                case 0xd7: v = 0x817e; break;
                case 0xf7: v = 0x8180; break;
                case 0x221e: v = 0x8187; break;
                case 0x2234: v = 0x8188; break;
                case 0x2606: v = 0x8199; break;
                case 0x2605: v = 0x819a; break;
                case 0x25cb: v = 0x819b; break;
                case 0x25cf: v = 0x819c; break;
                case 0x25ce: v = 0x819d; break;
                case 0x25c7: v = 0x819e; break;
                case 0x25c6: v = 0x819f; break;
                case 0x25a1: v = 0x81a0; break;
                case 0x25a0: v = 0x81a1; break;
                case 0x25b3: v = 0x81a2; break;
                case 0x25b2: v = 0x81a3; break;
                case 0x25bd: v = 0x81a4; break;
                case 0x25bc: v = 0x81a5; break;
                case 0x203b: v = 0x81a6; break;
                case 0x3012: v = 0x81a7; break;
                case 0x2192: v = 0x81a8; break;
                case 0x2190: v = 0x81a9; break;
                case 0x2191: v = 0x81aa; break;
                case 0x2193: v = 0x81ab; break;
                case 0x266d: v = 0x81f3; break;
                case 0x266a: v = 0x81f4; break;
                }
                p[0] = (unsigned short)v >> 8; p[1] = v; p += 2;
            }
        }
    } else {
        for (i = 0; i < info.count; i++) {
            unsigned c = info.text[i];
            int v;
            if (c >= 0x20u && c <= 0x7eu) {
                switch (c) {
                case 0x40:
                case 0x60:
                    *p++ = 0x3f;
                    break;
                default:
                    *p++ = c;
                    break;
                }
            } else if (c >= 0xa0u && c <= 0xfcu) {
                *p++ = c;
            } else {
                v = 0x3f;
                switch (c) {
                case 0x20ac: v = 0x80; break;
                case 0x152: v = 0x8c; break;
                case 0x201c: v = 0x93; break;
                case 0x201d: v = 0x94; break;
                case 0x2122: v = 0x99; break;
                case 0x153: v = 0x9c; break;
                }
                *p++ = v;
            }
        }
    }
    *p = 0;
    if (out[0] == 0) {
        if (gSave.language == 0)
            memcpy(gSave.name, "\x81\x48", 3);
        else
            memcpy(gSave.name, "?", 2);
    } else {
        memset(gSave.name, 0, sizeof gSave.name);
        memcpy(gSave.name, out, (size_t)(p - out));
    }
    gSave.nameLanguage = gSave.language;
}
