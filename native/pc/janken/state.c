#include "game/ov003_core.h"
#include <stddef.h>
#include <string.h>

JankenData gOv003_SceneState;
_Static_assert(offsetof(SharedState, controls) == 0xc40 && offsetof(SharedState, padc4c) == 0xc4c,
               "control and deck storage");
_Static_assert(offsetof(SharedState, nameLanguages) == 0xbcc && offsetof(SharedState, names) == 0xbce &&
                   offsetof(SharedState, deckNameLanguages) == 0xc02 && offsetof(SharedState, deckNames) == 0xc04,
               "player and deck labels");

/* The setter writes the same single word consumed by func_020a991c. */
extern int data_02102aa0;
void func_020a9950(u32 seed) {
    memcpy(&data_02102aa0, &seed, sizeof seed);
}
