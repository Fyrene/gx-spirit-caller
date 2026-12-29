#pragma once
#include "board_pool.h"
#include "sound.h"
#include "life_hud.h"
#include <stddef.h>
_Static_assert(
    offsetof(BoardMessage, enabled) == 0xc48 + 8 && offsetof(BoardMessage, mode) == 0xc54 + 8 &&
        offsetof(BoardMessage, value) == 0xc58 + 8 && offsetof(BoardMessage, step) == 0xc60 + 8 &&
        offsetof(BoardMessage, timer) == 0xc64 + 8 && offsetof(BoardMessage, cooldown) == 0xcc8 + 8 &&
        offsetof(BoardMessage, pulse) == 0xcdc + 8 && offsetof(BoardMessage, pulseTarget) == 0xce0 + 8,
    "EUR message fields after two native pointers");
static inline int pc_effect_active(int id) {
    for (int i = 0; i < 16; i++)
        if (gOv002_SpriteEffects.slots[i].script && gOv002_SpriteEffects.slots[i].id == id)
            return 1;
    return 0;
}
int Ov002_UpdateSummonEffect(BoardMessage *);
int Ov002_UpdateHandShuffleEffect(BoardMessage *);
int Ov002_UpdateDieRollEffect(BoardMessage *);
int Ov002_UpdateCoinTossEffect(BoardMessage *);
int Ov002_UpdateHandshakeEffect(BoardMessage *);
int Ov002_UpdateDuelStartDelay(BoardMessage *);
int Ov002_GetFieldSpellSound(int);
int Ov002_UpdateNegationEffect(BoardMessage *);
int Ov002_UpdateRemovalEffect(BoardMessage *);
int Ov002_UpdateDestructionEffect(BoardMessage *);
int Ov002_UpdateRevealEffect(BoardMessage *);
int Ov002_UpdateDeckShuffleEffect(BoardMessage *);
int Ov002_UpdateMonsterShuffleEffect(BoardMessage *);
int Ov002_UpdatePlacementEffect(BoardMessage *);
int Ov002_UpdateActivationEffect(BoardMessage *);
int Ov002_UpdateSlotLinkEffect(BoardMessage *);
int Ov002_UpdateMaterialEffect(BoardMessage *);
int Ov002_UpdateCounterEffect(BoardMessage *);
int Ov002_UpdateTurnCounterEffect(BoardMessage *);
int Ov002_UpdateBattleDestructionEffect(BoardMessage *);
int Ov002_UpdateFusionEffect(BoardMessage *);
int Ov002_UpdateDestinyBoardEffect(BoardMessage *);
int Ov002_UpdateFinalCountdownEffect(BoardMessage *);
int Ov002_UpdateExodiaEffect(BoardMessage *);
int Ov002_UpdateDuelResultEffect(BoardMessage *);
int Ov002_UpdateFieldSpellEffect(BoardMessage *);
int Ov002_IsBattleSoundTick(BoardMessage *,int,int);
int Ov002_UpdateBattleDamageEffect(BoardMessage *);
void Ov002_UpdateDuelEffects(BoardMessage *);
