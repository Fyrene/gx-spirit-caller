/* Overlay 5 and 6 have separate private Dialog types. */
#include "game/ov005_local.h"
char *review_name_buffer(int recipe){
    Keyboard *k=&gOv005_Keyboard;
    if(k->kind!=(unsigned)(recipe?KEYBOARD_RECIPE:KEYBOARD_DECK) || getMaxLetters(k)!=12)
        return 0;
    return k->source;
}
void review_name_accept(int accept){
    gOv005_KeyboardState.isTextEntered=accept;
}
