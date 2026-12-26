#pragma once
#include "duel.h"
void Ov002_AddToExtraDeck(int player, const Ov002CardWord *card);
void Ov002_PutOnBottomOfDeck(int player, const Ov002CardWord *card);
int Ov002_AddToHand(int player,const void *word);
int func_ov002_021ba4ec(int player);
