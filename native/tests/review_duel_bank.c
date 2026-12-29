/* Independent byte addresses from EUR overlays, including 02263b54. */
#include "game/ov002_duel.h"
#include "request/request.h"
#include <stdio.h>
extern int Ov002_GetOwnListableHandAction(int,int,int),Ov002_FilterManticoreOfDarknessCost(int,int,int);
#include <string.h>
#include <stddef.h>

_Static_assert(sizeof(Ov002Duel)==0x1dc0 && sizeof(Ov002Player)==0x868 &&
               sizeof(Ov002Slot)==20 && sizeof(Ov002CardWord)==4 &&
               sizeof(gOv002_Duel.players[0].slots)==12*20,
               "EUR slot stride");
_Static_assert(offsetof(Ov002Duel,players[0].slots[0].card)==0x30 &&
               offsetof(Ov002Duel,players[0].slots[0].active)==0x38 &&
               offsetof(Ov002Duel,players[0].slots[0].flags)==0x40,
               "EUR card members");
#define CHECK(x) do { if (!(x)) { fprintf(stderr, "line %d\n", __LINE__); return 1; } } while (0)
int main(void)
{
    Ov002Duel *duel=&gOv002_Duel;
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
            unsigned counter=0x5a5a0000u+(j<<9)+v;
            memcpy(p+12,&counter,4);
            memcpy(p+16,&flags,4);
        }
        for (unsigned j=0;j<24;j++) {
            Ov002Slot *slot=&duel->players[j/12].slots[j%12];
            unsigned word;
            memcpy(&word,raw+(j/12)*0x868+0x30+(j%12)*20,4);
            CHECK(slot->card.id==j+1 && slot->active==0x5a00+j);
            CHECK(slot->counter==0x5a5a0000u+(j<<9)+v);
            CHECK(slot->flags==0x80800000u+(j<<9)+v);
            CHECK(slot->card.index==((word<<2)>>24));
            CHECK(slot->card.player==((word<<18)>>31));
            count++;
        }
    }
    for(unsigned side=0;side<2;side++) {
        for(unsigned i=0;i<80;i++) {
            unsigned word=0x2000*side+(i<<22)+1+i+80*side;
            memcpy(raw+side*0x868+0x120+i*4,&word,4);
        }
    }
    for(int side=0;side<2;side++) for(int i=0;i<80;i++) {
        unsigned area=11;
        memcpy(raw+0x1d70,&side,4);
        memcpy(raw+0x1d74,&area,4);
        memcpy(raw+0x1d78,&i,4);
        CHECK(duel->selectedArea==area && duel->selectedPlayer==side && duel->selectedIndex==i);
        Ov002CardWord card=duel->players[duel->selectedPlayer].hand[duel->selectedIndex];
        CHECK(card.id==1+i+80*side && card.player==side && card.index==i);
    }
    CHECK(pc_request_reference(Ov002_FilterManticoreOfDarknessCost)==0x021f8a14);
    CHECK(pc_request_reference(Ov002_GetOwnListableHandAction)==0x022107b4);
    CHECK(pc_request_filter(7,0x021f8a14)==Ov002_FilterManticoreOfDarknessCost);
    CHECK(pc_request_filter(7,0x022107b4)==Ov002_GetOwnListableHandAction);
    CHECK(!pc_request_filter(9,0x021f8a14) && !pc_request_filter(9,0x022107b4));
    puts("160 selected hand entries, two filter round trips and two wrong kinds rejected");
    printf("%u packed cards, 2 players x 12 slots x 512 copies\n",count);
    return 0;
}
