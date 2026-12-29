#include "game/ov002_duel_bytes.h"
#include <string.h>
static int turn_player(void) { int side; memcpy(&side, gOv002_Duel + 0x1cec, sizeof side); return side; }
#include "game/ov002_effect.h"
#include "../../../src/overlay002/ov002_core.h"

extern int Ov002_DrawCards(int player, int kind);
extern void Ov002_AddPlayerEffect(int bit0, int f0, int kind, int fld);

struct SelfF4Bit2 { u16 pad:2; u16 bit2:1; u16 rest:13; };

int Ov002_ResolveRecklessGreed(Ov002Effect *self) {
    struct SelfF4Bit2 *f4bits = (struct SelfF4Bit2 *)((char *)self + 4);
    if (f4bits->bit2 != 0) return 0;
    if (Ov002_DrawCards(self->player, 2) != 0) {
        int match = (turn_player() == self->player) ? 1 : 0;
        unsigned char tmp = (unsigned char)(match + 3);
        u16 packed = (tmp << 4) | 1;
        Ov002_AddPlayerEffect(self->player, self->id, packed, 0);
    }
    return 0;
}

#include "adapter.h"
GX_TRIGGER(Ov002_ResolveRecklessGreed)
