#include "game/scene2d.h"
#include "input.h"
#include <stddef.h>
/* Persistent I/O is separate. This owner covers the fields declared by
 * the scene ABI, including both the language and screen options. */
Save gSave;
int gManualSort;
_Static_assert(offsetof(Save, system.chapter) == 0x928 && offsetof(Save, tutorialShown) == 0x1868,
               "EUR scene save prefix");
_Static_assert(sizeof(SharedState) == 0xe70 && offsetof(SharedState, unkbbc) == 0xbbc &&
                   offsetof(SharedState, duelResult) == 0xb9c &&
                   offsetof(SharedState, gameNumber) + 4 == 0xb94,
               "EUR shared scene storage");
_Static_assert(offsetof(Keys, held) == 0x50 + offsetof(PcKeys, current) &&
                   offsetof(Keys, repeatedFast) == 0x50 + offsetof(PcKeys, rapid) &&
                   0x50 + sizeof(PcKeys) <= 0x94,
               "EUR key readers");

/* The system work starts after the three persistent header words. */
_Static_assert(offsetof(Save,system.chapter)-0x91c==12,"EUR system work");
SavedSystem *GetSystemWork(void) {return &gSave.system;}
