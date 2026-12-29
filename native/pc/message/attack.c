#include "attack.h"
#include <string.h>
/* 022cce28 has three relocated lists per record. They name the timing
 * tables already loaded by duel_records_load, not an address in the host. */
typedef struct {
    int16_t kind, effect, sounds[3], pad;
    uint32_t lists[3];
} RawAttack;
_Static_assert(sizeof(RawAttack) == 24 && offsetof(RawAttack, lists) == 12, "EUR attack record");
extern int gOv002_AttackSoundTicksAtStart;
extern int16_t gOv002_AttackSoundTicksAt0And9[], gOv002_AttackSoundTicksAt0And6[], gOv002_AttackSoundTicksAt0And16[],
    gOv002_AttackSoundTicksAt0And10[], gOv002_AttackSoundTicksAt0And16And32[], gOv002_AttackSoundTicksAt0And9And17[], gOv002_AttackSoundTicksAt0And7And16And24[],
    gOv002_AttackSoundTicksAt0And13And26And39[];
PcAttackEffect gOv002_AttackAnimations[18];
static const int16_t *timing(uint32_t ref) {
    switch (ref) {
    case 0x022ccbdc:
        return (const int16_t *)&gOv002_AttackSoundTicksAtStart;
    case 0x022ccbe0:
        return gOv002_AttackSoundTicksAt0And9;
    case 0x022ccbe6:
        return gOv002_AttackSoundTicksAt0And6;
    case 0x022ccbec:
        return gOv002_AttackSoundTicksAt0And16;
    case 0x022ccbf2:
        return gOv002_AttackSoundTicksAt0And10;
    case 0x022ccbf8:
        return gOv002_AttackSoundTicksAt0And16And32;
    case 0x022ccc00:
        return gOv002_AttackSoundTicksAt0And9And17;
    case 0x022ccc08:
        return gOv002_AttackSoundTicksAt0And7And16And24;
    case 0x022ccc12:
        return gOv002_AttackSoundTicksAt0And13And26And39;
    default:
        return NULL;
    }
}
int pc_load_attacks(const unsigned char *bytes, size_t size) {
    if (!bytes || size != 18 * sizeof(RawAttack))
        return 0;
    PcAttackEffect rows[18] = {0};
    for (int i = 0; i < 18; i++) {
        RawAttack raw;
        memcpy(&raw, bytes + i * sizeof raw, sizeof raw);
        rows[i].kind = raw.kind;
        rows[i].effect = raw.effect;
        for (int j = 0; j < 3; j++) {
            rows[i].sounds[j] = raw.sounds[j];
            rows[i].lists[j] = timing(raw.lists[j]);
            if (!rows[i].lists[j])
                return 0;
        }
    }
    memcpy(gOv002_AttackAnimations, rows, sizeof rows);
    return 1;
}

#include "states.h"
#include "views.h"
#include "script_data.h"
#include "attack/stats.h"
#include "game/ov002_battle.h"
#include "game/ov002_duel.h"
#include <stdlib.h>
#include <stdio.h>
extern int gOv002_DuelInfo[];
extern char gOv002_BoardView[], gOv002_CardPictureNameFormat[];
extern void *Ov002_FetchBoardCardEntry(char *, int, int, int);
extern int Ov002_GetSlotRelationKind(Ov002CardStats *, int, int, int, int);
extern void ScriptObject_SetValue(void *, int, int);
extern int Script_SetSharedValue(unsigned, unsigned);
_Static_assert(offsetof(BoardMessage, paths[56]) == 0x8d4 + 8 &&
                   offsetof(BoardMessage, attackEffect) == 0xd5c + 16 &&
                   offsetof(PcLifeHud, showLoss) == 0x60,
               "combat message layout");
_Static_assert(offsetof(Ov002Battle, sides[0].mode) == 0x34 &&
                   offsetof(Ov002Battle, sides[0].destroy) == 0x58 &&
                   offsetof(Ov002Battle, sides[1].atk) == 0x80,
               "combat side aliases");
int Ov002_IsBattleSoundTick(BoardMessage *s, int side, int frame) {
    for (int i = 0; i < 18; i++) {
        PcAttackEffect *row = gOv002_AttackAnimations + i;
        if (row->effect != s->attackEffect[side])
            continue;
        int level = s->strength[side];
        if ((unsigned)level >= 3)
            abort();
        const int16_t *list = row->lists[level];
        if (!list)
            return 0;
        for (int j = 0; j < 5; j++) {
            int16_t v;
            memcpy(&v, (const char *)list + 2 * j, sizeof v);
            if (v < 0)
                return 0;
            if (v == frame)
                return 1;
        }
        abort();
    }
    return 0;
}
static void choose_effect(BoardMessage *s, int side, int power, int kind) {
    int level = power >= 2500 ? 2 : power >= 1300 ? 1 : 0;
    s->strength[side] = level;
    for (int i = 0; i < 18; i++) {
        PcAttackEffect *row = gOv002_AttackAnimations + i;
        if (row->kind == kind) {
            s->attackEffect[side] = row->effect;
            s->attackSound[side] = row->sounds[level];
            break;
        }
    }
}
typedef struct {
    int8_t active;
    char pad[9];
    uint16_t flags;
    int id;
} AttackFace;
static AttackFace face(int player, int slot) {
    AttackFace f;
    memcpy(&f, Ov002_FetchBoardCardEntry(gOv002_BoardView, player, slot, 0), sizeof f);
    return f;
}
static void *start_script(unsigned index) {
    void *slot = Script_Open(duel_script_header(index));
    if (!slot || !Script_Start(slot))
        abort();
    return slot;
}
static int damage(BoardMessage *s, int side) { return (uint16_t)((unsigned)s->value >> (side * 16)); }
static void position(void *part, int x, int y, int z) {
    ScriptObject_SetValue(part, 3, x);
    ScriptObject_SetValue(part, 4, y);
    ScriptObject_SetValue(part, 5, z);
}
static int show_cards(BoardMessage *s) {
    Ov002Battle *b = &gOv002_Battle;
    int first = b->player, second = 1 - first, me = gOv002_DuelInfo[1];
    int local = first == s->selected.side;
    int side = local ? first : b->other, slot = local ? b->slot : b->otherSlot;
    AttackFace card = face(side, slot);
    int id = card.id, other = 0;
    const BoardView *view = Ov002_GetCardViewInfo(s, id, 1, side, slot);
    if (s->first != view->id)
        return 0;
    for (int i = 0; i < 2; i++) {
        s->attackEffect[i] = 20;
        s->strength[i] = 0;
        s->attackSound[i] = 97;
    }
    choose_effect(s, first, b->sides[first].atk, view->kind);
    s->cutIn = start_script(PC_CUTIN_SCRIPT);
    int flags = !!b->direct;
    if (!b->direct) {
        side = local ? b->other : first;
        slot = local ? b->otherSlot : b->slot;
        card = face(side, slot);
        other = card.active ? card.id : 0xfe0;
        view = Ov002_GetCardViewInfo(s, other, 1, side, slot);
        Ov002BattleCard *reply = &b->sides[second];
        choose_effect(s, second, local && reply->mode ? reply->def : reply->atk, view->kind);
    }
    for (int i = 0; i < 3; i++) {
        void *part = Script_FindObject(s->cutIn, 3, i);
        int x = s->position[0], y = s->position[1], z = s->position[2];
        if (i == 2) {
            if (!b->direct) {
                int rot = card.flags & 0x8000;
                ScriptObject_SetValue(part, 0, rot ? 16 : 0);
                ScriptObject_SetValue(part, 14, view->frame);
                ScriptObject_SetValue(part, 15, view->palette);
                ScriptObject_SetValue(part, 10, view->scale);
                ScriptObject_SetValue(part, 13, view->sub);
                x += rot ? view->rotX : view->x;
                y += rot ? view->rotY : view->y;
                z += rot ? view->rotZ : view->z;
            }
            z -= 23;
            x += s->selected.side == me ? 30 : -30;
        } else {
            ScriptObject_SetValue(part, 0, b->sides[i].mode ? 16 : 0);
            z -= 26;
            x += i ? 32 : -32;
        }
        position(part, x, y, z);
    }
    for (int i = 0; i < 2; i++) {
        s->hit[i] = b->sides[i].destroy || damage(s, i);
        if (s->hit[i]) {
            flags |= i == me ? 2 : 4;
            flags |= i == s->selected.side ? 8 : 16;
        }
        if (!b->sides[i].destroy && damage(s, i))
            flags |= i == first ? 32 : 64;
    }
    s->answered = s->hit[first];
    Script_SetSharedValue(18, flags);
    Script_SetSharedValue(19, s->selected.side != me);
    for (int i = 0; i < 2; i++) {
        char *name = s->paths[56 + i].name;
        int shown = i == (s->selected.side != me) ? id : other;
        if ((unsigned)snprintf(name, sizeof s->paths[0].name, gOv002_CardPictureNameFormat, shown) >=
            sizeof s->paths[0].name)
            abort();
    }
    s->waiting = 1;
    s->tracking = 0;
    s->effects[0] = s->effects[1] = NULL;
    return 1;
}
static unsigned serial(BoardCard c) { return gOv002_Duel.players[c.side].slots[c.slot].serial; }
static void show_supports(BoardMessage *s) {
    Ov002Battle *b = &gOv002_Battle;
    gOv002_DuelStatus.showLoss = 1;
    s->supports = start_script(PC_SUPPORT_SCRIPT);
    for (int side = 0; side < 2; side++) {
        int player = side ? b->other : b->player, type = side ? b->otherSlot : b->slot;
        Ov002CardStats stats;
        Ov002_ComputeCardStats(player, type, &stats);
        BoardCard list[10];
        int count = 0;
        for (int owner = 0; owner < 2; owner++) {
            for (int j = 0; j < 11 && count < 10; j++) {
                int zone = (j + 5) % 11;
                if (!face(owner, zone).active ||
                    Ov002_GetSlotRelationKind(&stats, player, type, owner, zone) != 1)
                    continue;
                list[count++] =
                    (BoardCard){.side = owner, .slot = zone, .index = owner * 15 + zone + 16};
            }
        }
        for (int limit = count - 1; limit > 0; limit--) {
            int changed = 0;
            for (int j = 0; j < limit; j++) {
                if (serial(list[j]) > serial(list[j + 1])) {
                    BoardCard prev = list[j];
                    list[j] = list[j + 1];
                    list[j + 1] = prev;
                    changed = 1;
                }
            }
            if (!changed)
                break;
        }
        for (int i = 0; i < count; i++) {
            void *part = Script_FindObject(s->supports, 3, i + side * 10);
            int x = s->position[0] + ((b->player == gOv002_DuelInfo[1]) == (side == 0) ? -54 : 54);
            int y = s->position[1] + (count <= 5 ? i * 16 : i * 80 / count);
            position(part, x, y, s->position[2] - 14);
            ScriptObject_SetValue(part, 0, 1);
            ScriptObject_SetValue(part, 13, list[i].index);
        }
    }
}
static int impacts(BoardMessage *s) {
    Ov002Battle *b = &gOv002_Battle;
    int first = b->player, second = 1 - first;
    int sign = first == gOv002_DuelInfo[1] ? -1 : 1;
    int from[] = {s->position[0] + sign * 32, 0, s->position[2] - 26};
    int to[] = {s->position[0] - sign * 32, 0, s->position[2] - 26};
    if (s->timer == 12)
        Ov002_StartSpriteEffect(gOv002_SpriteEffects.slots, s->attackEffect[first],
                            s->strength[first] | ((1 - sign) << 8), to, NULL);
    if (s->timer == 27 && s->answered)
        Ov002_StartSpriteEffect(gOv002_SpriteEffects.slots, s->attackEffect[second],
                            s->strength[second] | ((1 + sign) << 8), from, NULL);
    if (Ov002_IsBattleSoundTick(s, first, s->timer - 12))
        Sound_PlayEffect(s->attackSound[first], -1, 0, 1);
    if (s->answered && Ov002_IsBattleSoundTick(s, second, s->timer - 27))
        Sound_PlayEffect(s->attackSound[second], -1, 0, 1);
    if (s->timer == 15 && !s->hit[second])
        Ov002_StartSpriteEffect(gOv002_SpriteEffects.slots, 19, !!b->direct, to, NULL);
    if (s->timer == 27)
        Ov002_StartLifePointChange(&gOv002_DuelStatus, second, -damage(s, second), 4);
    if (s->timer == 42)
        Ov002_StartLifePointChange(&gOv002_DuelStatus, first, -damage(s, first), 4);
    if (s->timer < (b->direct ? 84 : 114))
        return 0;
    gOv002_DuelStatus.showLoss = 0;
    Script_Close(s->supports);
    s->supports = NULL;
    return 1;
}
int Ov002_UpdateBattleDamageEffect(BoardMessage *s) {
    Ov002Battle *b = &gOv002_Battle;
    int advance = 0;
    switch (s->step) {
    case 0:
        if (s->timer >= 12)
            advance = show_cards(s);
        break;
    case 1:
        if (s->timer >= 15) {
            gOv002_DuelStatus.visible = 0;
            advance = 1;
        }
        break;
    case 2:
        if (s->timer >= 33) {
            show_supports(s);
            advance = 1;
        }
        break;
    case 3:
        advance = impacts(s);
        break;
    case 4:
        if (s->timer >= 21) {
            gOv002_DuelStatus.visible = 1;
            advance = 1;
        }
        break;
    case 5:
        advance = s->timer >= 15;
        break;
    case 6:
        Script_Close(s->cutIn);
        s->cutIn = NULL;
        if (b->direct || (!b->sides[0].destroy && !b->sides[1].destroy))
            s->waiting = 0;
        else {
            Script_SetSharedValue(20, 0);
            s->tracking = 1;
        }
        s->cooldown = 12;
        s->reserved3[0] = 10;
        s->mode = 0;
        return 0;
    }
    if (advance) {
        s->step++;
        s->timer = 0;
    }
    s->timer++;
    return 1;
}
