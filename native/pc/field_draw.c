/* EUR 022a59ec. State release happens after sprite submission. */
#include "field_draw.h"
#include "game/scene2d.h"
#include <string.h>

extern const short gSinCosTable[];
extern unsigned char data_ov002_022d0f7c[], data_ov002_022d0f98[];
extern int NNS_G2dEntryOamManagerOam(void *,const void *,int);
extern u16 NNS_G2dEntryOamManagerAffine(void *,const void *);
extern void func_ov002_022a3b84(PcFieldSequence *);
extern void func_ov002_022a4250(int *);
extern void func_0208b0f0(int *,int,int);

typedef struct { u32 attr; u16 tile, pad; } FieldSprite;
_Static_assert(sizeof(FieldSprite)==8,"OAM entry");

static void position(FieldSprite *o, int x, int y)
{
    o->attr = (o->attr & 0xfe00ff00u) | (y & 255) | ((x & 511) << 16);
}

void pc_draw_field(PcFieldSequence *sequence)
{
    int tick = sequence->step;
    FieldSprite sprite = {0};
    switch (sequence->state) {
    case 1: func_ov002_022a3b84(sequence); break;
    case 2: func_ov002_022a4250(&sequence->state); break;
    case 5: {
        int angle = (tick >= 32 ? 32 : tick) * 64;
        int y = ((gSinCosTable[angle*2+1] * 128) >> 12) - 32;
        sprite.attr = 0xc0002000;
        sprite.tile = 0x7593;
        if (y - 40 > -64) {
            u32 options;
            memcpy(&options,(const unsigned char *)&gSave+sizeof gSave.playTime,sizeof options);
            position(&sprite,96 + ((options & 8) ? -12 : 12),y-40);
            NNS_G2dEntryOamManagerOam(data_ov002_022d0f98,&sprite,1);
        } else {
            position(&sprite,96,y+224);
            sprite.attr &= ~0xc00u;
            sprite.tile = (sprite.tile & 0xc00) | 0x23c;
            NNS_G2dEntryOamManagerOam(data_ov002_022d0f7c,&sprite,1);
        }
        if (tick >= 48) sequence->state = 0;
        break;
    }
    case 10: {
        int wide = gSave.language == 4 || gSave.language == 5;
        int frame = (tick/4) % (wide ? 2 : 4);
        int width = wide ? 64 : 32;
        sprite.attr = (wide ? 0xc0000000u : 0xc0004000u) | 0x2000;
        if (tick < 16 || tick > 80) {
            int matrix[4];
            func_0208b0f0(matrix,0x1000,0x10000/(tick<16 ? tick+1 : 97-tick));
            u32 slot = NNS_G2dEntryOamManagerAffine(data_ov002_022d0f98,matrix);
            sprite.attr = (sprite.attr & 0xc1fffcff) | 0x100 | (slot << 25);
        }
        for (int k=0; k<2; ++k) {
            int address = 0xb980 + (width << 6)*(frame*2+k);
            position(&sprite,64+k*64,78-width/2);
            sprite.tile = 0x1000 | (address/128);
            NNS_G2dEntryOamManagerOam(data_ov002_022d0f98,&sprite,1);
        }
        if (tick >= 96) sequence->state = 0;
        break;
    }
    }
}
