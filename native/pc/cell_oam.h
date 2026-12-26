#pragma once
#include "script_sprite.h"
#include "game/scene2d.h"

/* Non-affine NNS_G2dMakeCellToOams. Keep the 12 fractional bits until
 * the final rounding and leave the interleaved matrix words untouched. */
unsigned pc_cell_oams(Sprite *out, unsigned capacity, PcCellParts cell, int x, int y);
/* Borrow until SpriteSet_Free. A menu can index its NCER directly,
 * independently of the current frame of any of its sequences. */
int pc_bank_cell(const AnimationBank *bank, unsigned index, PcCellParts *parts);
