#pragma once
#include "card_list.h"

/* In duel_storage.S these are views at +0x10 and +0x410 from the
 * list header. Both addresses are 8 modulo 16. An unqualified fixed
 * array declaration can make Win64 Clang emit aligned 16-byte stores. */
_Alignas(8) extern Ov002CardWord data_ov002_022cdc88[256];
_Alignas(8) extern u16 data_ov002_022ce088[256];
