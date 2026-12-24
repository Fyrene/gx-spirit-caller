#include <game/ov014_core.h>
#include "card_context.h"
#include <stdlib.h>
#include <string.h>

CharaMakeScene gOv014_Scene;
YesNoDialog gOv014_Dialog;
int gOv014_GameText[15];
_Alignas(16) char gOv014_FontMemory[FONT_MEMORY_SIZE];
char *gOv014_PlayerPalettes[2];
static struct {
    int f_00;
    void *f_04,*f_08,*f_0c,*f_10,*f_14,*f_2c,*f_30,*f_34,*f_38;
} resources;
static struct GameText saved;
static int bound;
static void creation_unbind(void) {
    if (!bound) return;
    *data_0219a93c=saved;
    card_clear_names();
    bound=0;
}
static int creation_tables(void);
#include "build/creation/card_files.inc"

extern int creation_paths(void);
extern void host_set_tile_planes(int);
int creation_begin(void) {
    if (!creation_paths()) return 0;
    memset(&gOv014_Scene,0,sizeof gOv014_Scene);
    memset(&gOv014_Menu,0,sizeof gOv014_Menu);
    memset(&gOv014_Player,0,sizeof gOv014_Player);
    host_set_tile_planes(1);
    return 1;
}
static int creation_tables(void) {
    if (card_length(resources.f_34)!=6080 || card_length(resources.f_30)!=1460*8 ||
        card_length(resources.f_08)!=1461*8 || !card_length(resources.f_04) ||
        !resources.f_0c || !resources.f_10 || !resources.f_14 || !resources.f_2c) return 0;
    saved=*data_0219a93c;
    bound=1;
    card_bind_tables(resources.f_34,resources.f_30);
    return card_bind_dialog(resources.f_10,card_length(resources.f_10),resources.f_14,card_length(resources.f_14)) &&
           card_bind_names(resources.f_08,card_length(resources.f_08),resources.f_04,card_length(resources.f_04));
}
