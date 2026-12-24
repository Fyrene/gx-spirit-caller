/* Temporary link boundary to the mixed overlay build. The host modules
 * themselves have no dependency on the overlay storage manifest. */
#include "duel.h"
#include "input.h"
#include <stddef.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

_Static_assert(sizeof(Ov002Duel)==0x1dc0 && sizeof(Ov002CardWord)==4, "EUR duel layout");
_Static_assert(offsetof(Ov002Duel,idle)==0x1d14 &&
               offsetof(Ov002Duel,selectionDone)==0x1d50 &&
               offsetof(Ov002Duel,selectedAction)==0x1d64, "EUR turn and selection");
_Static_assert(sizeof(PcKeys)==16 && offsetof(PcKeys,pressed)==4, "key state");

extern unsigned char gKeys[];
extern int data_ov002_022cd73c[], data_ov002_022cd744[];
extern unsigned char data_ov002_022cd968[];
extern int func_ov002_021b08a8(void);
extern void *Ov002_GetCardWord(int player, int kind, int extra);
extern int Ov002_GetSlotCardId(int player,int slot);

void duel_keys_update(unsigned short held)
{
    PcKeys keys;
    memcpy(&keys,gKeys+0x50,sizeof keys);
    pc_keys_update(&keys,held);
    memcpy(gKeys+0x50,&keys,sizeof keys);
}

void func_ov002_02259774(int player, int area, int index, int action)
{
    Ov002CardWord card;
    memcpy(&card,Ov002_GetCardWord(player,area,index),sizeof card);
    int id = area <= 4 ? Ov002_GetSlotCardId(player,area+index) : (int)card.id;
    pc_select_card(&data_ov002_022cf16c,player,area,index,action,card,id);
}

int func_ov002_021b0930(void)
{
    Ov002Duel *duel = &data_ov002_022cf16c;
    switch (pc_turn_gate(duel,data_ov002_022cd73c[2],data_ov002_022cd968[0x300]&1,
                         data_ov002_022cd744[duel->turnPlayer])) {
    case TURN_LOCAL: func_ov002_021b08a8(); return 0;
    case TURN_WAITING: return 0;
    case TURN_COMPLETE: return 1;
    case TURN_REMOTE: fputs("Unbound remote turn\n",stderr); abort();
    }
    abort();
}

/* Context.timer from the top of each 0229a98c logical update. */
extern unsigned char data_ov002_022d0f2c[];
void duel_tick_timer(void)
{
    int timer;
    memcpy(&timer,data_ov002_022d0f2c+0xd4,sizeof timer);
    if (timer) {
        --timer;
        memcpy(data_ov002_022d0f2c+0xd4,&timer,sizeof timer);
    }
}
