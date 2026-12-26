#pragma once
#include "card_pool.h"
int pc_decode_card_input(const unsigned *operand, int index, PcCardInput *out);
int func_02025fe4(PcCardObject *, const PcCardInput *, int, int);
int pc_load_card_command(PcCardObject *);
int func_02025880(const PcCardObject *);
int pc_card_occluded(const PcCardObject *);
int pc_card_polygon(const PcCardObject *);
int func_020265e4(PcCardObject *);
int pc_decode_card_shape(const unsigned *,int,PcCardShape *);
int pc_load_shape_command(PcCardObject *);
int func_020258c4(PcCardObject *,const PcCardShape *);
int func_02025f00(PcCardObject *);
