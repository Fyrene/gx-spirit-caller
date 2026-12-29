#include "dispatch.h"
#include "effects/effects.h"
/* 02257db4 tests handler identity without ever calling the ARM address. */
int pc_chain_highlight(PcTrigger *self) {
    if (self->mode == 0 || self->mode == 3)
        return 0;
    const PcEffect *record = Ov002_FindEffectRecord(self);
    if (record) {
        switch (record->start) {
        case Start_Ov002_StartOptionalActivation:
        case Start_Ov002_StartOptionalLifePointCost:
        case Start_Ov002_StartOptionalSpecialSummon:
        case Start_Ov002_StartOfferEffectModesAndActivate:
        case Start_Ov002_StartOptionalExtraAttack:
        case Start_Ov002_StartOptionalSummonFromHand:
        case Start_Ov002_StartOptionalAfterCardChecks:
        case Start_Ov002_StartOptionalLevelUp:
            return 1;
        default:
            break;
        }
        switch (self->id) {
        case 0x1147:
        case 0x1181:
        case 0x16c1:
        case 0x16f8:
        case 0x16f9:
        case 0x17c5:
        case 0x18e0:
        case 0x18ec:
        case 0x19cb:
        case 0x1a28:
        case 0x1a58:
            return 1;
        case 0x10d6:
        case 0x16cd:
        case 0x1a61:
            return 1;
        case 0x13c7:
        case 0x188f:
            if (self->kind == 0x16)
                return 1;
            break;
        case 0x1503:
            if (self->kind != 5)
                return 1;
            break;
        case 0x15d0:
            if (self->kind != 0xf)
                return 1;
            break;
        case 0x17d5:
        case 0x1817:
            if (self->kind == 2)
                return 1;
            break;
        case 0x11cf:
        case 0x17d7:
        case 0x17d8:
            if (self->kind == 5)
                return 1;
            break;
        case 0x19d3:
            if (self->kind == 0xf)
                return 1;
            break;
        case 0x1a6d:
        case 0x1a6e:
        case 0x1a6f:
        case 0x1b4c:
        case 0x1b4d:
        case 0x1b4e:
            if (self->value == 0)
                return 1;
            break;
        }
    }
    return 0;
}
