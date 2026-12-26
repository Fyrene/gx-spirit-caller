#pragma once
#include "script_sprite.h"
#include "game/scene2d.h"

/* Non-affine NNS_G2dMakeCellToOams. Keep the 12 fractional bits until
 * the final rounding and leave the interleaved matrix words untouched. */
unsigned pc_cell_oams(Sprite *out, unsigned capacity, PcCellParts cell, int x, int y);
