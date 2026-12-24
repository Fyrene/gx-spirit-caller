#include "keyboard_refs.h"
#include <stdlib.h>

// EUR 021b1e6c..021b2240, including inline text and width tables.
_Alignas(16) char data_ov005_021b1e6c[0x3d4];
static char *name_buffer,*font_buffer;
uint32_t keyboard_bind_name(char *name) {
    if (!name) abort();
    name_buffer=name;
    return 1;
}
uint32_t keyboard_bind_font(char *font) {
    font_buffer=font;
    return font?2:0;
}
char *keyboard_name(uint32_t ref) {
    if (ref!=1 || !name_buffer) abort();
    return name_buffer;
}
char *keyboard_font(uint32_t ref) {
    if (!ref) return NULL;
    if (ref!=2 || !font_buffer) abort();
    return font_buffer;
}
