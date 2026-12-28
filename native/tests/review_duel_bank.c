/* Independent byte addresses from EUR overlays, including 02263b54. */
#include "game/ov002_duel.h"
#include <stdio.h>
#include <string.h>
#include <stddef.h>

_Static_assert(sizeof(Ov002Duel)==0x1dc0 && sizeof(Ov002Player)==0x868 &&
               sizeof(Ov002Slot)==20 && sizeof(Ov002CardWord)==4 &&
               sizeof(data_ov002_022cf16c.players[0].slots)==12*20,
               "EUR slot stride");
_Static_assert(offsetof(Ov002Duel,players[0].slots[0].card)==0x30 &&
               offsetof(Ov002Duel,players[0].slots[0].active)==0x38 &&
               offsetof(Ov002Duel,players[0].slots[0].flags)==0x40,
               "EUR card members");
#define CHECK(x) do { if (!(x)) { fprintf(stderr, "line %d\n", __LINE__); return 1; } } while (0)
int main(void)
{
    Ov002Duel *duel=&data_ov002_022cf16c;
    unsigned char *raw=(unsigned char *)duel;
    unsigned count=0;
    for (unsigned v=0;v<512;v++) {
        memset(raw,0xa5,sizeof *duel);
        for (unsigned j=0;j<24;j++) {
            unsigned char *p=raw+(j/12)*0x868+0x30+(j%12)*20;
            unsigned word=0xc03fc000u | ((v+j)&255)<<22 | (((v+j)>>8)&1)<<13 | (j+1);
            unsigned short active=0x5a00+j;
            unsigned flags=0x80800000u+(j<<9)+v;
            memcpy(p,&word,4);
            memcpy(p+8,&active,2);
            memcpy(p+16,&flags,4);
        }
        for (unsigned j=0;j<24;j++) {
            Ov002Slot *slot=&duel->players[j/12].slots[j%12];
            unsigned word;
            memcpy(&word,raw+(j/12)*0x868+0x30+(j%12)*20,4);
            CHECK(slot->card.id==j+1 && slot->active==0x5a00+j);
            CHECK(slot->flags==0x80800000u+(j<<9)+v);
            CHECK(slot->card.index==((word<<2)>>24));
            CHECK(slot->card.player==((word<<18)>>31));
            count++;
        }
    }
    printf("%u packed cards, 2 players x 12 slots x 512 copies\n",count);
    return 0;
}
