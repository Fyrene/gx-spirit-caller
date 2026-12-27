/* Compile the EUR sources unchanged with local names and recording sinks.
 * The 32-bit trigger token is never converted into a PC pointer. */
#include <stdlib.h>
#include <string.h>
#define data_ov002_022cf16c eur_state
_Alignas(8) char eur_state[0x868*2];
void eur_card(int p,int slot,unsigned word)
{
    memcpy(eur_state+0x868*p+0x30+slot*20, &word, 4);
}

extern int observe_move(unsigned,int,int);
int eur_unsigned(int token,unsigned mask,int dest,int flags)
{
    if (token!=73) abort();
    return observe_move(mask,dest,flags);
}
int eur_signed(int token,int mask,int dest,int flags)
{
    return eur_unsigned(token,(unsigned)mask,dest,flags);
}

#define Ov002_MoveSlotsByEffect eur_unsigned
#define Ov002_ReturnSlotToDeck eur_deck
#define Ov002_ReturnSlotToHand eur_hand
#define Ov002_SendSlotToGrave eur_grave
#define Ov002_TributeSlot eur_tribute
#define func_ov002_021dea04 eur_extra
#define func_ov002_021deac8 eur_owner
#include "../../src/overlay002/Ov002_ReturnSlotToDeck.c"
#include "../../src/overlay002/Ov002_ReturnSlotToHand.c"
#include "../../src/overlay002/Ov002_SendSlotToGrave.c"
#include "../../src/overlay002/Ov002_TributeSlot.c"
#include "../../src/overlay002/func_ov002_021dea04.c"
#include "../../src/overlay002/func_ov002_021deac8.c"

#undef Ov002_MoveSlotsByEffect
#define Ov002_MoveSlotsByEffect eur_signed
#define Ov002_ReturnSlotsToHand eur_hands
#define Ov002_ReturnSlotsToDeck eur_decks
#define Ov002_SendSlotsToGrave eur_graves
#define func_ov002_021dec10 eur_masked
#define func_ov002_021de528 eur_fusion
#define func_ov002_021de598 eur_guard
#define func_ov002_021ded54 eur_other
#include "../../src/overlay002/Ov002_ReturnSlotsToHand.c"
#include "../../src/overlay002/Ov002_ReturnSlotsToDeck.c"
#include "../../src/overlay002/Ov002_SendSlotsToGrave.c"
#include "../../src/overlay002/func_ov002_021dec10.c"
#include "../../src/overlay002/func_ov002_021de528.c"
#include "../../src/overlay002/func_ov002_021de598.c"
#include "../../src/overlay002/func_ov002_021ded54.c"

#undef Ov002_TributeSlot
#define Ov002_TributeSlot eur_cost
#define func_ov002_021deb28 eur_stack
#include "../../src/overlay002/func_ov002_021deb28.c"
int eur_cost(struct S *cost,int p,int slot)
{
    struct S expected={0};
    expected.b0=p;
    if (memcmp(&expected,cost,sizeof expected)) abort();
    return eur_tribute(73,p,slot);
}
