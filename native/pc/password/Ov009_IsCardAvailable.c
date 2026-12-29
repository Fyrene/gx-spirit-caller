#include "game/ov009_core.h"

extern u32 Card_GetPack(int card);         /* a number from the data of the card, up to 31 */
extern int Card_WasObtained(int card);         /* a flag of the card in the saved game */
_Static_assert(offsetof(Save, collectedPacks) == 0x1864, "EUR password pack flags");

/* Can the card be bought? Yes if its flag is set, or the bit for its number in the saved game. */
int Ov009_IsCardAvailable(Keypad *keypad, int card) {
    (void)keypad;
    int number = Card_GetPack(card);

    if (Card_WasObtained(card) != 0) {
        return 1;
    }
    /* A card outside the packs (zero) has no pack bit. */
    return number > 0 && ((1u << (number - 1)) & (u32)gSave.collectedPacks) != 0;
}
