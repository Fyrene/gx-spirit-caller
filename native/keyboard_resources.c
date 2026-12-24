#include "host2d.h"
#include "keyboard_refs.h"
#include "card.h"
#include <stdio.h>
#include <stdlib.h>

extern unsigned char host_obj_tiles[2][0x40000];
void *keyboard_obj(unsigned offset) {
    if (offset>=0x20000) abort();
    return host_obj_tiles[1]+offset;
}
char *data_ov005_021b1abc[50];
static char rows[50][128];
static struct {
    AnimationBank *bank;
    CellBank *cells;
    CellAnimation *sprite;
    void *loaded[2];
    int *owner;
} assets;

int keyboard_resources(int *state) {
    if (assets.owner || state[15] || state[16]) return 0;
    FILE *f=fopen("keyboard.bin","rb");
    if (!f) return 0;
    int ok=fread(rows,1,sizeof rows,f)==sizeof rows && fgetc(f)==EOF;
    fclose(f);
    if (!ok) return 0;
    for (unsigned i=0;i<50;i++) {
        if (rows[i][126] || rows[i][127]) return 0;
        data_ov005_021b1abc[i]=rows[i];
    }
    // File names from ov005 021b157c. Its single animation is followed
    // immediately by the two resource handles at offsets 0x3c and 0x40.
    SpriteFiles files={"/Name/bottan.LZncer","/Name/bottan.LZnanr",
                       "/Name/bottan.LZncgr","/Name/bottan.LZnclr"};
    const u8 *bank=func_02006c0c(files.nanr,4,0);
    const u8 *cells=func_02006c0c(files.ncer,4,0);
    const u8 *tiles=func_02006c0c(files.ncgr,4,0);
    const u8 *colors=func_02006c0c(files.nclr,4,0);
    if (card_length(bank)<48 || bank[24]!=1 || bank[25] ||
        card_length(cells)<48 || card_length(tiles)<48 ||
        card_length(tiles)-48>0x20000-0xee80 || card_length(colors)<552) return 0;
    func_0201ef90(&assets.bank,&assets.cells,&assets.sprite,0xee80,0,2,&files,1,512,assets.loaded);
    if (!assets.sprite || assets.bank!=(const void *)bank || assets.cells!=(const void *)cells) abort();
    assets.owner=state;
    for (int i=12;i<=16;i++) state[i]=i;
    return 1;
}

void keyboard_release(int *state) {
    if (assets.owner!=state) abort();
    for (int i=12;i<=16;i++) if (state[i]!=i) abort();
    func_0201ef3c(assets.bank,&assets.sprite,assets.loaded);
    memset(state+12,0,5*sizeof(int));
    memset(&assets,0,sizeof assets);
}

char data_ov005_021b1b84[]="/Name/bg_ue.LZ5bg";
char data_ov005_021b1b98[]="/Duel2D/MOBJ/WF_Icons.LZ5bg";
char data_ov005_021b1bb4[]="/Duel2D/MOBJ/WL_Icons.LZ5bg";
char data_ov005_021b1bd0[]="/Name/bg.LZ5bg";
char data_ov005_021b1be8[]="/Common/dialog_unite02.LZ5bg";
char data_ov005_021b1c08[]="/Name/cursor_01.LZ5bg";
char data_ov005_021b1c20[]="/Name/cursor_02.LZ5bg";
char data_ov005_021b1c38[]="/Name/cursor_03.LZ5bg";
char data_ov005_021b1c50[]="/Name/test_edit_cursor.LZ5bg";
char data_ov005_021b1c70[]="/Name/edit_cursor_e.LZ5bg";
_Alignas(16) char data_ov005_021b224c[32];
char data_ov005_021b1ca0[]="/Bin/BW_Text_J.bin";
char data_ov005_021b1cb4[]="/Bin/BW_Indx_J.bin";
char data_ov005_021b1cc8[]="/Bin/BW_Text_E.bin";
char data_ov005_021b1cdc[]="/Bin/BW_Indx_E.bin";
char data_ov005_021b1cf0[]="/Common/dialog_base%02d.LZ5bg";
char data_ov005_021b1d10[]="/Common/dialog_unite%02d.LZ5bg";
void keyboard_cell(unsigned ref,int cell,int *position,int slot,int priority) {
    if (!assets.owner || ref!=14 || !assets.sprite) abort();
    CellAnimation tmp=*assets.sprite;
    tmp.cell=cell;
    host_obj_cell(&tmp,position[0],position[1],0xee80,0,slot,priority);
}
