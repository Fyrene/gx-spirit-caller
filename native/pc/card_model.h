#pragma once
#include "card_pool.h"
int pc_decode_card_input(const unsigned *operand, int index, PcCardInput *out);
int Script_LoadModel(PcCardObject *, const PcCardInput *, int, int);
int pc_load_card_command(PcCardObject *);
int Script_IsModelBusy(const PcCardObject *);
int pc_card_occluded(const PcCardObject *);
int pc_card_polygon(const PcCardObject *);
int Script_ApplyModelTransform(PcCardObject *);
int pc_decode_card_shape(const unsigned *, int, PcCardShape *);
int pc_load_shape_command(PcCardObject *);
int Script_ResetModel(PcCardObject *, const PcCardShape *);
int Script_QueueModelLoad(PcCardObject *);
void Script_SetAnimationModes(PcCardObject *, int, unsigned, int);
int Script_LoadModelAnimation(PcCardObject *, int, unsigned, const PcCardInput *);
int Script_UnloadModelAnimation(PcCardObject *, int, unsigned);
#include "script_lifecycle.h"
int pc_decode_card_track(const unsigned *, int, PcCardInput *);
int pc_update_card(PcCardObject *, const PcScriptPools *);
