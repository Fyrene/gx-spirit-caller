#include "states.h"
#include "script_player.h"
#include "game/scene2d.h"
#include "game/ov002_duel.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
extern char gOv002_BoardView[], gOv002_CardPictureNameFormat[], gOv002_SharedCardEffectPath[];
extern int gOv002_DuelInfo[];
extern void *Ov002_FetchBoardCardEntry(char *, int, int, int);
typedef struct {
    signed char active;
    unsigned char pad[9];
    uint16_t flags;
    int id;
} Face;
static Face selected(BoardCard b) {
    Face face;
    void *entry = Ov002_FetchBoardCardEntry(gOv002_BoardView, b.side, b.slot, b.index);
    if (!entry)
        abort();
    memcpy(&face, entry, sizeof face);
    return face;
}
static void card_path(BoardPath *path, int id) {
    if ((unsigned)snprintf(path->name, sizeof path->name, gOv002_CardPictureNameFormat, id) >= sizeof path->name)
        abort();
}
static void frame_path(BoardPath *path) {
    if ((unsigned)snprintf(path->name, sizeof path->name, "%s", gOv002_SharedCardEffectPath) >=
        sizeof path->name)
        abort();
}
static int advance(BoardMessage *s) {
    s->step++;
    s->timer = 1;
    return 1;
}
static int end_message(BoardMessage *s) {
    s->cooldown = 12;
    s->mode = 0;
    return 0;
}
static int wait_for(BoardMessage *s, int effect) {
    if (!pc_effect_active(effect))
        return advance(s);
    s->timer++;
    return 1;
}
int Ov002_UpdateNegationEffect(BoardMessage *s) {
    switch (s->step) {
    case 0: {
        unsigned flags = (selected(s->selected).flags >> 15) | (s->overlap ? 2 : 0);
        Ov002_StartSpriteEffect(gOv002_SpriteEffects.slots, 0x35, flags, s->position, NULL);
        Sound_PlayEffect(0x93, -1, 0, 1);
        return advance(s);
    }
    case 1:
        return wait_for(s, 0x35);
    case 2:
        return end_message(s);
    }
    s->timer++;
    return 1;
}
int Ov002_UpdateRemovalEffect(BoardMessage *s) {
    switch (s->step) {
    case 0: {
        Face f = selected(s->selected);
        Ov002_StartSpriteEffect(gOv002_SpriteEffects.slots, 0x34, 0, s->position, NULL);
        card_path(s->paths + BOARD_ACTIVATION, f.active && !(f.flags & 0x4000) ? 0 : s->card_id);
        gOv002_DuelStatus.visible = 0;
        return advance(s);
    }
    case 1:
        if (s->timer == 15)
            Sound_PlayEffect(0x4e, -1, 0, 1);
        return wait_for(s, 0x34);
    case 2:
        gOv002_DuelStatus.visible = 1;
        s->reserved3[1] = 3;
        return end_message(s);
    }
    s->timer++;
    return 1;
}
int Ov002_UpdateDestructionEffect(BoardMessage *s) {
    switch (s->step) {
    case 0:
        Ov002_StartSpriteEffect(gOv002_SpriteEffects.slots, 0x33, 0, s->position, NULL);
        card_path(s->paths + BOARD_ACTIVATION, s->card_id);
        frame_path(s->paths + BOARD_FRAME);
        gOv002_DuelStatus.visible = 0;
        return advance(s);
    case 1:
        if (s->timer == 15)
            Sound_PlayEffect(0x34, -1, 0, 1);
        return wait_for(s, 0x33);
    case 2:
        gOv002_DuelStatus.visible = 1;
        s->reserved3[1] = 3;
        return end_message(s);
    }
    s->timer++;
    return 1;
}
int Ov002_UpdateRevealEffect(BoardMessage *s) {
    switch (s->step) {
    case 0: {
        Face f = selected(s->selected);
        Ov002_StartSpriteEffect(gOv002_SpriteEffects.slots, 0x4b, 0, s->position, NULL);
        card_path(s->paths + 61, f.active ? f.id : 0xfe0);
        frame_path(s->paths + 62);
        gOv002_DuelStatus.visible = 0;
        s->unused[1] = 0;
        return advance(s);
    }
    case 1:
        if (s->timer == 33)
            Sound_PlayEffect(0x33, -1, 0, 1);
        if (s->timer == 45)
            s->unused[1] = 1;
        return wait_for(s, 0x4b);
    case 2:
        gOv002_DuelStatus.visible = 1;
        s->unused[1] = 0;
        return end_message(s);
    }
    s->timer++;
    return 1;
}
int Ov002_UpdateDeckShuffleEffect(BoardMessage *s) {
    switch (s->step) {
    case 0:
        gOv002_DuelStatus.visible = 0;
        return advance(s);
    case 1:
        if (s->timer < 15)
            break;
        Ov002_StartSpriteEffect(gOv002_SpriteEffects.slots, 0x38, s->selected.side, s->position, NULL);
        frame_path(s->paths + BOARD_ACTIVATION);
        return advance(s);
    case 2:
        if (s->timer == 10 || s->timer == 25 || s->timer == 40)
            Sound_PlayEffect(0x33, -1, 0, 1);
        return wait_for(s, 0x38);
    case 3:
        if (s->timer < 15)
            break;
        return advance(s);
    case 4:
        gOv002_DuelStatus.visible = 1;
        return end_message(s);
    }
    s->timer++;
    return 1;
}
int Ov002_UpdateMonsterShuffleEffect(BoardMessage *s) {
    switch (s->step) {
    case 0:
        s->effectSide = (uint16_t)s->value;
        s->effectKind = (unsigned)s->value >> 16;
        Ov002_StartSpriteEffect(gOv002_SpriteEffects.slots, 0x4a,
                            (s->effectKind & 255) | (s->effectSide == gOv002_DuelInfo[1] ? 0 : 256),
                            s->position, NULL);
        frame_path(s->paths + BOARD_ACTIVATION);
        s->effectVisible = 1;
        return advance(s);
    case 1:
        if (s->timer == 60) {
            s->effectVisible = 0;
            Sound_PlayEffect(0x33, -1, 0, 1);
        }
        return wait_for(s, 0x4a);
    case 2:
        s->effectVisible = 1;
        return end_message(s);
    }
    s->timer++;
    return 1;
}

extern int Ov002_GetDuelEffectPosition(char *, int, int, int, void *);
extern void ScriptObject_SetValue(void *, int, int);
int Ov002_UpdatePlacementEffect(BoardMessage *s) { return pc_place_message(s, Sound_PlayEffect); }
int Ov002_UpdateActivationEffect(BoardMessage *s) { return pc_activation_message(s, Sound_PlayEffect); }
static void locate(BoardMessage *s, BoardCard card, int *out) {
    Ov002_GetDuelEffectPosition((char *)s, card.side, card.slot, card.index, out);
}
int Ov002_UpdateSlotLinkEffect(BoardMessage *s) {
    switch (s->step) {
    case 0: {
        if (s->timer < 15)
            break;
        Face f = selected(s->destination);
        int start[3], end[3];
        locate(s, s->source, start);
        locate(s, s->destination, end);
        Ov002_StartSpriteEffect(gOv002_SpriteEffects.slots, 0x39, f.flags >> 15, start, end);
        void *obj = Script_FindObject(s->scripts[0], 1, 0);
        ScriptObject_SetValue(obj, 6, end[0]);
        ScriptObject_SetValue(obj, 7, end[1]);
        ScriptObject_SetValue(obj, 8, end[2] - 64);
        ScriptObject_SetValue(obj, 9, end[0]);
        ScriptObject_SetValue(obj, 10, 96);
        ScriptObject_SetValue(obj, 11, end[2] + 96);
        return advance(s);
    }
    case 1:
        if (s->timer == 60)
            Sound_PlayEffect(0x3c, -1, 0, 1);
        return wait_for(s, 0x39);
    case 2:
        return end_message(s);
    }
    s->timer++;
    return 1;
}
_Static_assert(offsetof(BoardMessage, recentCards) == 0xcb0 + 8 &&
                   offsetof(BoardMessage, nextCard) == 0xcc4 + 8,
               "five card ring");
int Ov002_UpdateMaterialEffect(BoardMessage *s) {
    int id = s->value ? 0x36 : 0x3a;
    switch (s->step) {
    case 0: {
        Face f = selected(s->selected);
        if (s->timer < 15)
            break;
        locate(s, s->selected, s->position);
        int flags = s->selected.slot == 11;
        if (!s->value)
            flags |= !f.active ? 4 : (f.flags & 0x8000) ? 2 : 0;
        Ov002_StartSpriteEffect(gOv002_SpriteEffects.slots, id, flags, s->position, NULL);
        s->recentCards[s->nextCard++] = f.active ? f.id : 0xfe0;
        if (s->nextCard >= 5)
            s->nextCard = 0;
        s->unused[0] = 0;
        return advance(s);
    }
    case 1:
        if (s->timer == 3)
            Sound_PlayEffect(0x3f, -1, 0, 1);
        else if (s->timer == (s->value ? 25 : 45))
            s->unused[0] = 1;
        return wait_for(s, id);
    case 2:
        s->unused[0] = 0;
        s->reserved3[1] = 3;
        return end_message(s);
    }
    s->timer++;
    return 1;
}
int Ov002_UpdateCounterEffect(BoardMessage *s) {
    int id = s->variant ? 63 : 15;
    switch (s->step) {
    case 0: {
        if (s->timer < 15)
            break;
        unsigned count = s->value & 255, other = ((unsigned)s->value >> 16) & 255;
        if (count > 99)
            count = 99;
        if (other > 99) {
            other = 99;
            count = 0;
        }
        Face f = selected(s->selected);
        unsigned flags = count | (s->value & 0xff00 ? 0x100 : 0) | (f.flags & 0x8000 ? 0x200 : 0) |
                         (s->variant == 2 ? 0x400 : 0);
        Ov002_StartSpriteEffect(gOv002_SpriteEffects.slots, id, (other << 16) | flags, s->position, NULL);
        gOv002_DuelStatus.visible = 0;
        return advance(s);
    }
    case 1:
        if (s->value & 0xff00) {
            if (s->timer == 27)
                Sound_PlayEffect(0x58, -1, 0, 1);
        } else if (s->timer == 72)
            Sound_PlayEffect(0x59, -1, 0, 1);
        return wait_for(s, id);
    case 2:
        gOv002_DuelStatus.visible = 1;
        return end_message(s);
    }
    s->timer++;
    return 1;
}
int Ov002_UpdateTurnCounterEffect(BoardMessage *s) {
    switch (s->step) {
    case 0: {
        int flags = s->value;
        if (s->card_id == 0x169c) {
            flags = 20 - flags;
            if (flags > 98)
                flags = 98;
            else if (flags < 0)
                flags = 0;
        } else {
            if (flags > 99)
                flags = 99;
            else if (flags < 1)
                flags = 1;
        }
        int good = s->selected.slot < 16;
        if (!good)
            flags |= 0x100;
        else if (s->selected.slot < 4)
            flags |= 0x200;
        if (s->card_id == 0x169c)
            flags |= 0x400;
        Ov002_StartSpriteEffect(gOv002_SpriteEffects.slots, 14, flags, s->position, NULL);
        card_path(s->paths + BOARD_ACTIVATION, s->card_id);
        gOv002_DuelStatus.visible = 0;
        s->off_board = !good;
        return advance(s);
    }
    case 1:
        if (s->card_id == 0x169c) {
            if (s->timer == 18)
                Sound_PlayEffect(0x5b, -1, 0, 1);
        } else if (s->timer == 48)
            Sound_PlayEffect(0x5d, -1, 0, 1);
        return wait_for(s, 14);
    case 2:
        gOv002_DuelStatus.visible = 1;
        s->off_board = 0;
        return end_message(s);
    }
    s->timer++;
    return 1;
}

extern int Script_GetSharedValue(int), Script_SetSharedValue(unsigned, unsigned);
extern void *Ov002_GetListCard(int);
_Static_assert(offsetof(BoardMessage, tracking) == 0xd44 + 8 &&
                   offsetof(BoardMessage, effect_index) == 0xd58 + 16,
               "native effect handles");
int Ov002_UpdateBattleDestructionEffect(BoardMessage *s) {
    switch (s->step) {
    case 0:
        for (int i = 0; i < 2; i++) {
            BoardCard c = s->active[i];
            if (s->effects[i] && c.side == s->selected.side && c.slot == s->selected.slot) {
                Script_SetSharedValue(20, Script_GetSharedValue(20) | (1u << i));
                s->effect_index = i;
                s->waiting = 1;
                return advance(s);
            }
        }
        break;
    case 1:
        if (s->timer == 24)
            Sound_PlayEffect(0x44, -1, 0, 1);
        if (!Script_IsOpen(s->effects[s->effect_index]))
            return advance(s);
        break;
    case 2:
        s->waiting = s->tracking = s->overlap = 0;
        return end_message(s);
    }
    s->timer++;
    return 1;
}
static void list_path(BoardMessage *s, int index, int slot) {
    const Ov002CardWord *card = Ov002_GetListCard(index);
    card_path(&s->paths[BOARD_FRAME + slot], card->id);
}
static int restore_hud(BoardMessage *s) {
    if (s->step == 3 && s->timer >= 15)
        return advance(s);
    if (s->step == 4) {
        gOv002_DuelStatus.visible = 1;
        return end_message(s);
    }
    s->timer++;
    return 1;
}
int Ov002_UpdateFusionEffect(BoardMessage *s) {
    int count = s->value;
    switch (s->step) {
    case 0:
        gOv002_DuelStatus.visible = 0;
        s->rotatingList = count > 5;
        return advance(s);
    case 1:
        if (s->timer >= 45) {
            int flags = s->rotatingList ? count | 0x100 : count > 5 ? 5 : count;
            Ov002_StartSpriteEffect(gOv002_SpriteEffects.slots, 0x37, flags, NULL, NULL);
            if (s->rotatingList && count >= 3)
                count = 3;
            card_path(&s->paths[BOARD_ACTIVATION], s->card_id);
            for (int i = 0; i < count; i++)
                list_path(s, i, i);
            return advance(s);
        }
        break;
    case 2: {
        int delay = s->rotatingList ? count * 20 + 60 : !count ? 75 : 105;
        if (s->timer == 5)
            Sound_PlayEffect(0x3d, -1, 0, 1);
        else if (s->timer == delay)
            Sound_PlayEffect(0x3e, -1, 0, 1);
        int i = s->timer / 20;
        if (s->rotatingList && count > 3 && s->timer % 20 == 0 && i >= 3 && i < count)
            list_path(s, i, i % 3);
        return wait_for(s, 0x37);
    }
    }
    return restore_hud(s);
}
int Ov002_UpdateDestinyBoardEffect(BoardMessage *s) {
    int id = gSharedState.version ? 0x18 : 0x3d;
    switch (s->step) {
    case 0:
        gOv002_DuelStatus.visible = 0;
        return advance(s);
    case 1:
        if (s->timer >= 45) {
            void *script = Ov002_StartSpriteEffect(gOv002_SpriteEffects.slots, id, s->value, NULL, NULL);
            ScriptObject_SetValue(Script_FindObject(script, 6, 0), 13, s->value);
            return advance(s);
        }
        break;
    case 2:
        if (s->value == 5) {
            if (s->timer >= 9 && s->timer <= 69 && (s->timer - 9) % 15 == 0)
                Sound_PlayEffect(0x5b, -1, 0, 1);
            if (s->timer == 180)
                Sound_PlayEffect(0x5c, -1, 0, 1);
        } else if (s->timer == 24)
            Sound_PlayEffect(0x60, -1, 0, 1);
        return wait_for(s, id);
    }
    return restore_hud(s);
}
int Ov002_UpdateFinalCountdownEffect(BoardMessage *s) {
    switch (s->step) {
    case 0:
        gOv002_DuelStatus.visible = 0;
        return advance(s);
    case 1:
        if (s->timer >= 45) {
            Ov002_StartSpriteEffect(gOv002_SpriteEffects.slots, 0x1a, s->value, NULL, NULL);
            return advance(s);
        }
        break;
    case 2: {
        int t = s->timer - 30;
        if (t % 9 == 0 && t / 9 >= 0 && t / 9 < 20)
            Sound_PlayEffect(0x5a, -1, 0, 1);
        if (s->timer == 228)
            Sound_PlayEffect(0x5b, -1, 0, 1);
        return wait_for(s, 0x1a);
    }
    }
    return restore_hud(s);
}

extern int gOv002_ExodiaCardIds[5];
int Ov002_UpdateExodiaEffect(BoardMessage *s) {
    switch (s->step) {
    case 0:
        gOv002_DuelStatus.visible = 0;
        return advance(s);
    case 1:
        if (s->timer == 8)
            Sound_SetVolume(pc_board_music(), 0, 30);
        if (s->timer == 39)
            Sound_PlayEffect(0x2d, -1, 0, 1);
        if (s->timer >= 45) {
            Ov002_StartSpriteEffect(gOv002_SpriteEffects.slots, 0x15, 0, NULL, NULL);
            for (int i = 0; i < 5; i++)
                card_path(&s->paths[BOARD_ACTIVATION + i], gOv002_ExodiaCardIds[i]);
            return advance(s);
        }
        break;
    case 2:
        if (s->timer >= 55 && s->timer <= 115 && (s->timer - 55) % 15 == 0)
            Sound_PlayEffect(0x52, -1, 0, 1);
        if (s->timer == 190)
            Sound_PlayEffect(0x50, -1, 0, 1);
        if (!pc_effect_active(0x15)) {
            Ov002_StartSpriteEffect(gOv002_SpriteEffects.slots, 0x16, 0, NULL, NULL);
            return advance(s);
        }
        break;
    case 3:
        if (s->timer == 225)
            Sound_PlayEffect(0x51, -1, 0, 1);
        if (s->timer >= 300)
            return advance(s);
        break;
    case 4:
        if (s->timer >= 15)
            return advance(s);
        break;
    case 5:
        gOv002_DuelStatus.visible = 1;
        return end_message(s);
    }
    s->timer++;
    return 1;
}
void Ov002_StartResultBanner(PcLifeHud *hud) {
    if (!hud->enabled)
        return;
    int state = gSharedState.duelType;
    int type = 1;
    if (state != 1 && state != 2)
        type = 0;
    if (!((type && gSharedState.duelResult != 0) || state == 3))
        return;
    hud->countdown = 1;
    Ov002_LoadResultBanner(hud, gSharedState.duelResult, 0);
    Sound_PlayEffect(0x5e, -1, 0, 1);
}
int Ov002_UpdateDuelResultEffect(BoardMessage *s) {
    switch (s->step) {
    case 0:
        s->enabled = 0;
        return advance(s);
    case 1:
        if (s->timer == 10) {
            Sound_FadeOut(Ov002_GetFieldSpellSound(gOv002_Duel.fieldSpell), 0);
            Sound_PlayMusic(s->value == 1 ? 42 : s->value == 2 ? 43 : 44, 1, 0, -1);
        }
        if (s->timer == 40)
            Ov002_StartSpriteEffect(gOv002_SpriteEffects.slots, 76,
                                s->value == 1   ? 0
                                : s->value == 2 ? 1
                                                : 2,
                                NULL, NULL);
        if (s->timer >= 300 + 20 * ((s->value == 2) - (s->value == 1)))
            return advance(s);
        break;
    case 2:
        Ov002_StartResultBanner(&gOv002_DuelStatus);
        return end_message(s);
    }
    s->timer++;
    return 1;
}

#include "views.h"
int Ov002_UpdateFieldSpellEffect(BoardMessage *s) {
    switch (s->step) {
    case 0:
        gOv002_DuelStatus.visible = 0;
        s->enabled = 0;
        return advance(s);
    case 1: {
        if (s->timer == 1 && !s->card_id)
            Sound_PlayEffect(0x8f, -1, 0, 1);
        if (s->timer < 30)
            break;
        if (s->card_id) {
            Ov002_StartSpriteEffect(gOv002_SpriteEffects.slots, 0x3c, 0, NULL, NULL);
            card_path(s->paths + 61, s->card_id);
            frame_path(s->paths + 62);
        }
        const BoardTerrain *entry = Ov002_FindFieldSpellEntry(s->card_id);
        if (!entry)
            entry = Ov002_FindFieldSpellEntry(0);
        s->motion[0] = (int16_t)entry->idx;
        Script_SetSharedValue(8, s->motion[0]);
        int sound = Ov002_GetFieldSpellSound(s->flag);
        if (sound) {
            Sound_FadeOut(sound, 15);
            if (!s->other && Ov002_GetFieldSpellSound(s->card_id))
                Sound_SetVolume(pc_board_music(), 0, 15);
            s->other = 0;
        } else
            Sound_SetVolume(pc_board_music(), 0, 15);
        if (s->card_id)
            Sound_PlayEffect(0x8f, -1, 0, 1);
        return advance(s);
    }
    case 2: {
        if (s->card_id && s->timer == 45)
            Sound_PlayEffect(0x90, -1, 0, 1);
        if (s->timer < (s->card_id ? 90 : 30))
            break;
        s->flag = s->card_id;
        int sound = Ov002_GetFieldSpellSound(s->flag);
        if (sound) {
            Sound_PlayEffect(sound, -1, 30, 1);
            s->other = 240;
        } else
            Sound_SetVolume(pc_board_music(), 127, 15);
        return advance(s);
    }
    case 3:
        if (s->timer >= 30)
            return advance(s);
        break;
    case 4:
        gOv002_DuelStatus.visible = 1;
        s->enabled = 1;
        return end_message(s);
    }
    s->timer++;
    return 1;
}

extern int Card_IsToon(int);
_Static_assert(offsetof(BoardMessage, modelId) == 0xd14 + 8 &&
                   offsetof(BoardMessage, followCard) == 0xd2c + 8,
               "summon animation fields");
static int special_model(unsigned id) { return id - 0x1386 <= 2 || id - 0x19a3 <= 2; }
static int popup_effect(int id) {
    switch (id) {
    case 0x129e:
        return 64;
    case 0x1386:
        return 66;
    case 0x1387:
        return 67;
    case 0x1388:
        return 68;
    case 0x154b:
        return 69;
    case 0x19a3:
        return 70;
    case 0x19a4:
        return 71;
    case 0x19a5:
        return 72;
    default:
        return -1;
    }
}
static const BoardPopup *summon_popup(BoardMessage *s) {
    return Ov002_GetSummonView(s, s->modelId, 0, s->selected.side, s->selected.slot);
}
int Ov002_UpdateSummonEffect(BoardMessage *s) {
    int id = s->modelId;
    switch (s->step) {
    case 0: {
        Face face = selected(s->selected);
        gOv002_DuelStatus.visible = 0;
        s->modelId = face.active ? face.id : 0xfe0;
        s->showingPopup = s->startPopup = 0;
        s->hasPopup = summon_popup(s) != NULL;
        s->showingModel = s->startModel = s->followCard = 0;
        s->special = s->value == 2;
        return advance(s);
    }
    case 1: {
        if (s->timer < 15)
            break;
        int enabled =
            s->value == 2 ? s->selected.side != gOv002_DuelInfo[1] : Card_IsToon(id) && s->hasPopup;
        int msg = s->value == 2       ? 65
                  : special_model(id) ? 29
                  : Card_IsToon(id)   ? 16
                  : s->value == 1     ? 59
                                      : 62;
        Ov002_StartSpriteEffect(gOv002_SpriteEffects.slots, msg, enabled, s->position, NULL);
        if (s->value == 2) {
            card_path(s->paths + BOARD_ACTIVATION, id);
            frame_path(s->paths + BOARD_FRAME);
            s->step = 5;
            s->timer = 1;
            return 1;
        }
        return advance(s);
    }
    case 2: {
        int delay = special_model(id) ? 72 : Card_IsToon(id) ? 24 : s->value == 1 ? 18 : 24;
        if (s->timer == 30 && s->hasPopup && special_model(id))
            Sound_PlayEffect(0x4f, -1, 0, 1);
        if (s->timer == delay - 16 && s->hasPopup && !special_model(id))
            Sound_SetVolume(pc_board_music(), 0, 15);
        if (s->timer < delay)
            break;
        const BoardPopup *p = summon_popup(s);
        if (!p) {
            Ov002_GetCardViewInfo(s, id, 1, s->selected.side, s->selected.slot);
            Sound_PlayEffect(s->value == 0 ? 0x4c : 0x4d, -1, 0, 1);
            s->showingModel = s->startModel = 1;
            s->step = 4;
            s->timer = 1;
            return 1;
        }
        void *camera = Script_FindObject(s->scripts[0], 1, 0);
        for (int i = 0; i < 6; i++)
            ScriptObject_SetValue(camera, 6 + i, p->camera[i]);
        if (!special_model(id))
            Sound_PlayEffect(0x28, -1, 0, 1);
        int effect = popup_effect(id);
        if (effect >= 0)
            Ov002_StartSpriteEffect(gOv002_SpriteEffects.slots, effect, 0, s->position, NULL);
        s->startPopup = s->showingPopup = 1;
        return advance(s);
    }
    case 3:
        if ((unsigned)(id - 0x1386) <= 2) {
            if (s->timer == 14)
                Sound_SetVolume(pc_board_music(), 0, 15);
            else if (s->timer == 30)
                Sound_PlayEffect(0x29, -1, 0, 1);
        }
        if ((unsigned)(id - 0x19a3) <= 2 && s->timer == 1) {
            Sound_SetVolume(pc_board_music(), 0, 15);
            Sound_PlayEffect(0x2f, -1, 0, 1);
        }
        if (Script_GetSharedValue(1) & 2)
            break;
        Sound_SetVolume(pc_board_music(), 127, 15);
        s->showingPopup = 0;
        s->step = 6;
        s->timer = 1;
        return 1;
    case 4:
        if (s->timer < (Card_IsToon(id) ? 60 : 36))
            break;
        s->step = 6;
        s->timer = 1;
        return 1;
    case 5:
        if (s->timer == 16) {
            s->followCard = 1;
            Sound_PlayEffect(0x4d, -1, 0, 1);
        } else if (s->timer == 63)
            s->followCard = 0;
        else if (s->timer == 75) {
            s->special = 0;
            Sound_PlayEffect(0x92, -1, 0, 1);
        }
        return wait_for(s, 65);
    case 6:
        gOv002_DuelStatus.visible = 1;
        s->showingModel = s->startModel = s->followCard = s->special = 0;
        return end_message(s);
    }
    s->timer++;
    return 1;
}
