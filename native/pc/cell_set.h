#pragma once
#include "game/scene2d.h"
#include <stddef.h>

void pc_load_cell_set(AnimationBank **animations, CellBank **cells, CellAnimation **sprites,
                      size_t capacity, int picture, int palette, int engine,
                      const SpriteFiles *files, int extended, int palette_size, void **loaded);
void pc_submit_cell(int engine, CellAnimation *sprite, unsigned offset, const int position[2],
                    int order, int priority, unsigned picture, unsigned palette);
void pc_submit_cell_mode(int engine, CellAnimation *sprite, unsigned offset, const int position[2],
                         int order, int priority, unsigned picture, unsigned palette, int mode);
void NNS_G2dTickCellAnimation(CellAnimation *, int);
void pc_load_list_parts(AnimationBank **animations, CellBank **cells, CellAnimation **sequences,
                        void **loaded);
