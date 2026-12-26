#include "game/ov005_local.h"

Keyboard gOv005_Keyboard;
Dialog gOv005_Dialog;
SpriteFiles gOv005_ButtonFiles = {
    "/Name/bottan.LZncer", "/Name/bottan.LZnanr", "/Name/bottan.LZncgr", "/Name/bottan.LZnclr"
};
char gOv005_PathBgUe[] = "/Name/bg_ue.LZ5bg";
char gOv005_PathWfIcons[] = "/Duel2D/MOBJ/WF_Icons.LZ5bg";
char gOv005_PathWlIcons[] = "/Duel2D/MOBJ/WL_Icons.LZ5bg";
char gOv005_PathBg[] = "/Name/bg.LZ5bg";
char gOv005_PathDialogUnite02[] = "/Common/dialog_unite02.LZ5bg";
char gOv005_PathCursor01[] = "/Name/cursor_01.LZ5bg";
char gOv005_PathCursor02[] = "/Name/cursor_02.LZ5bg";
char gOv005_PathCursor03[] = "/Name/cursor_03.LZ5bg";
char gOv005_PathTestEditCursor[] = "/Name/test_edit_cursor.LZ5bg";
char gOv005_PathEditCursorE[] = "/Name/edit_cursor_e.LZ5bg";
char gOv005_PathBwTextJ[] = "/Bin/BW_Text_J.bin";
char gOv005_PathBwIndxJ[] = "/Bin/BW_Indx_J.bin";
char gOv005_PathBwTextE[] = "/Bin/BW_Text_E.bin";
char gOv005_PathBwIndxE[] = "/Bin/BW_Indx_E.bin";
char gOv005_DialogBaseFormat[] = "/Common/dialog_base%02d.LZ5bg";
char gOv005_DialogUniteFormat[] = "/Common/dialog_unite%02d.LZ5bg";

/* Shift-JIS letter variants for the original gOv005_KanaOfKeys table. */
#define KANA(name, bytes) char gOv005_Kana##name[] = bytes
KANA(None, "");
KANA(A, "\x82\xa0\x82\x9f\x83\x41\x83\x40");
KANA(I, "\x82\xa2\x82\xa1\x83\x43\x83\x42\x82\xee");
KANA(U, "\x82\xa4\x82\xa3\x83\x45\x83\x44\x83\x94");
KANA(E, "\x82\xa6\x82\xa5\x83\x47\x83\x46\x82\xef");
KANA(O, "\x82\xa8\x82\xa7\x83\x49\x83\x48");
KANA(Ka, "\x82\xa9\x82\xaa\x83\x4a\x83\x4b");
KANA(Ki, "\x82\xab\x82\xac\x83\x4c\x83\x4d");
KANA(Ku, "\x82\xad\x82\xae\x83\x4e\x83\x4f");
KANA(Ke, "\x82\xaf\x82\xb0\x83\x50\x83\x51");
KANA(Ko, "\x82\xb1\x82\xb2\x83\x52\x83\x53");
KANA(Sa, "\x82\xb3\x82\xb4\x83\x54\x83\x55");
KANA(Shi, "\x82\xb5\x82\xb6\x83\x56\x83\x57");
KANA(Su, "\x82\xb7\x82\xb8\x83\x58\x83\x59");
KANA(Se, "\x82\xb9\x82\xba\x83\x5a\x83\x5b");
KANA(So, "\x82\xbb\x82\xbc\x83\x5c\x83\x5d");
KANA(Ta, "\x82\xbd\x82\xbe\x83\x5e\x83\x5f");
KANA(Chi, "\x82\xbf\x82\xc0\x83\x60\x83\x61");
KANA(Tsu, "\x82\xc2\x82\xc3\x82\xc1\x83\x63\x83\x64\x83\x62");
KANA(Te, "\x82\xc4\x82\xc5\x83\x65\x83\x66");
KANA(To, "\x82\xc6\x82\xc7\x83\x67\x83\x68");
KANA(Na, "\x82\xc8\x83\x69");
KANA(Ni, "\x82\xc9\x83\x6a");
KANA(Nu, "\x82\xca\x83\x6b");
KANA(Ne, "\x82\xcb\x83\x6c");
KANA(No, "\x82\xcc\x83\x6d");
KANA(Ha, "\x82\xcd\x82\xce\x82\xcf\x83\x6e\x83\x6f\x83\x70");
KANA(Hi, "\x82\xd0\x82\xd1\x82\xd2\x83\x71\x83\x72\x83\x73");
KANA(Fu, "\x82\xd3\x82\xd4\x82\xd5\x83\x74\x83\x75\x83\x76");
KANA(He, "\x82\xd6\x82\xd7\x82\xd8\x83\x77\x83\x78\x83\x79");
KANA(Ho, "\x82\xd9\x82\xda\x82\xdb\x83\x7a\x83\x7b\x83\x7c");
KANA(Ma, "\x82\xdc\x83\x7d");
KANA(Mi, "\x82\xdd\x83\x7e");
KANA(Mu, "\x82\xde\x83\x80");
KANA(Me, "\x82\xdf\x83\x81");
KANA(Mo, "\x82\xe0\x83\x82");
KANA(Ya, "\x82\xe2\x82\xe1\x83\x84\x83\x83");
KANA(Yu, "\x82\xe4\x82\xe3\x83\x86\x83\x85");
KANA(Yo, "\x82\xe6\x82\xe5\x83\x88\x83\x87");
KANA(Ra, "\x82\xe7\x83\x89");
KANA(Ri, "\x82\xe8\x83\x8a");
KANA(Ru, "\x82\xe9\x83\x8b");
KANA(Re, "\x82\xea\x83\x8c");
KANA(Ro, "\x82\xeb\x83\x8d");
KANA(Wa, "\x82\xed\x83\x8f");
KANA(Wo, "\x82\xf0\x83\x92");
KANA(N, "\x82\xf1\x83\x93");

void pc_init_keyboard(void) {
    gOv005_Keyboard = (Keyboard){0};
    gOv005_KeyboardState = (KeyboardState){0};
    gOv005_Dialog = (Dialog){0};
}

void pc_release_keyboard(void) {
    if (gOv005_KeyboardState.step == 1 || gOv005_KeyboardState.step == 2) {
        Keyboard *key = &gOv005_Keyboard;
        if (key->files[0])
            SpriteSet_Free(key->animationBank, &key->sprite, key->files);
        SpriteList_Free(ENGINE_MAIN);
        SpriteList_Free(ENGINE_SUB);
        Text_FreeFonts();
    }
}
