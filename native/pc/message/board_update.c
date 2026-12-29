/* EUR 022b595c. Read the selected card and camera before advancing the
 * message. Publish the resulting display state to both running scripts. */
#include "states.h"
#include "views.h"
#include "script_camera.h"
#include "card_model.h"
#include "card_text.h"
#include "field_menu.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

typedef PcMotionVector Vec;
typedef struct {
    signed char active;
    char pad[9];
    uint16_t bits : 14, faceUp : 1, rotated : 1;
    int id, extra;
} Card;
typedef struct {
    short neighbour[2], order;
} Zone;
_Static_assert(sizeof(Card) == 20 && offsetof(Card, id) == 12 && sizeof(Zone) == 6,
               "packed board records");
extern int gOv002_AreaNeighbours, gOv002_Duel_DuelKind, gOv002_DuelInfo[];
extern char gOv002_PictureIndexByArea[98], gOv002_CardPictureNameFormat[], gOv002_SharedCardEffectPath[],
    gOv002_SmallCardPictureNameFormat[];
extern PcFieldMenu gOv002_BoardView;
extern char gOv002_Dialog[];
extern int ScriptObject_GetValueThunk(void *, int);
extern void ScriptObject_SetValue(void *, int, int);
extern int Script_GetSharedValue(int), Script_SetSharedValue(unsigned, unsigned);
extern int Card_IsToon(int), Ov002_IsDialogVisible(void *);
extern int Ov002_IsCursorOnOpponentCard(void *), Ov002_GetBoardCursorAlpha(char *);
extern void *Ov002_FetchBoardCardEntry(char *, int, int, int);
extern int Ov002_GetDuelEffectPosition(char *, int, int, int, void *);
extern int Ov002_UpdateCardMoveEffect(char *);
#define SET ScriptObject_SetValue
static int me(void) { return gOv002_DuelInfo[1]; }
static Card *at(int side, int slot, int index) {
    return Ov002_FetchBoardCardEntry((char *)&gOv002_BoardView, side, slot, index);
}
static Vec locate(BoardMessage *s, int side, int slot, int index) {
    Vec p;
    Ov002_GetDuelEffectPosition((char *)s, side, slot, index, &p);
    return p;
}
static int same(BoardCard a, BoardCard b) { return a.side == b.side && a.slot == b.slot; }
static int matches(BoardCard a, int side, int slot) { return a.side == side && a.slot == slot; }
static int moved(BoardCard a, BoardCard b) { return !same(a, b) || a.index != b.index; }
static int moving(BoardMessage *s, int side, int slot) {
    return s->duration > 0 && (matches(s->source, side, slot) || matches(s->destination, side, slot));
}
static int special(int id) { return (unsigned)id - 4998 <= 2 || (unsigned)id - 6563 <= 2; }
static int any_effect(void) {
    for (int i = 0; i < 16; i++)
        if (gOv002_SpriteEffects.slots[i].script)
            return 1;
    return 0;
}
static void path(BoardPath *p, const char *fmt, int id) {
    if ((unsigned)snprintf(p->name, sizeof p->name, fmt, id) >= sizeof p->name)
        abort();
}
static void clear(BoardPath *p) {
    p->name[0] = 0;
    p->id = -1;
    p->value = 0;
}
static int shown(int side) {
    int n = gOv002_BoardView.hands[side].count;
    return n >= 8 ? 8 : n;
}
static void *part(BoardMessage *s, int sub, int index) {
    void *o = Script_FindObject(s->scripts[sub], 3, index);
    if (!o)
        abort();
    return o;
}
static void xyz(void *h, Vec p) {
    SET(h, 3, p.x);
    SET(h, 4, p.y);
    SET(h, 5, p.z);
}
static void dispatch_message(BoardMessage *s) {
    switch (s->mode) {
    case 1:
        Ov002_UpdateSummonEffect(s);
        break;
    case 2:
        Ov002_UpdateBattleDamageEffect(s);
        break;
    case 3:
        Ov002_UpdateBattleDestructionEffect(s);
        break;
    case 4:
        Ov002_UpdatePlacementEffect(s);
        break;
    case 5:
        Ov002_UpdateActivationEffect(s);
        break;
    case 6:
        Ov002_UpdateSlotLinkEffect(s);
        break;
    case 7:
        Ov002_UpdateMaterialEffect(s);
        break;
    case 8:
        Ov002_UpdateNegationEffect(s);
        break;
    case 9:
        Ov002_UpdateRemovalEffect(s);
        break;
    case 10:
        Ov002_UpdateDestructionEffect(s);
        break;
    case 11:
        Ov002_UpdateRevealEffect(s);
        break;
    case 12:
        Ov002_UpdateCardMoveEffect((char *)s);
        break;
    case 13:
        Ov002_UpdateCounterEffect(s);
        break;
    case 14:
        Ov002_UpdateTurnCounterEffect(s);
        break;
    case 15:
        Ov002_UpdateFieldSpellEffect(s);
        break;
    case 16:
        Ov002_UpdateFusionEffect(s);
        break;
    case 17:
        Ov002_UpdateExodiaEffect(s);
        break;
    case 18:
        Ov002_UpdateDestinyBoardEffect(s);
        break;
    case 19:
        Ov002_UpdateFinalCountdownEffect(s);
        break;
    case 20:
        Ov002_UpdateDeckShuffleEffect(s);
        break;
    case 21:
        Ov002_UpdateHandShuffleEffect(s);
        break;
    case 22:
        Ov002_UpdateMonsterShuffleEffect(s);
        break;
    case 23:
        Ov002_UpdateDieRollEffect(s);
        break;
    case 24:
        Ov002_UpdateCoinTossEffect(s);
        break;
    case 25:
        Ov002_UpdateHandshakeEffect(s);
        break;
    case 26:
        Ov002_UpdateDuelStartDelay(s);
        break;
    case 27:
        Ov002_UpdateDuelResultEffect(s);
        break;
    }
}
static void track_cards(BoardMessage *s, int old) {
    int m = s->mode;
    if (s->tracking && !s->reserved3[0]) {
        for (int i = 0; i < 2; i++) {
            BoardCard *cur = s->active + i, *last = s->previous + i;
            int cancel =
                ((m == 10 || m == 9 || m == 7 || old == 12) && same(s->source, *cur)) || m == 17;
            void *task = s->effects[i];
            if (task && (task == (void *)(intptr_t)-1 || !Script_IsOpen(task)))
                continue;
            if (cancel) {
                if (task) {
                    Script_Close(task);
                    cur->side = i;
                    cur->slot = 31;
                } else
                    s->tracking = 0;
                s->effects[i] = (void *)(intptr_t)-1;
                last->side = s->source.side;
                last->slot = s->source.slot;
            } else if (task) {
                int hide = m == 5 && pc_effect_active(48) && same(s->selected, *cur);
                SET(Script_FindObject(task, 3, 2), 11, hide ? 0 : 31);
            } else
                for (int j = 0; j < 10; j++) {
                    int a = j / 5, b = j % 5;
                    if ((i == 1 && matches(s->active[0], a, b)) || matches(s->previous[0], a, b) ||
                        matches(s->previous[1], a, b))
                        continue;
                    Card *c = at(a, b, 256);
                    if (!c || !c->active)
                        continue;
                    Vec pos = locate(s, a, b, 0);
                    s->effects[i] =
                        Ov002_StartSpriteEffect(gOv002_SpriteEffects.slots, 50, i, pos.components, NULL);
                    *cur = (BoardCard){.side = a, .slot = b};
                    path(s->paths + 61 + i, gOv002_CardPictureNameFormat, c->id);
                    if ((unsigned)snprintf(s->paths[60].name, 32, "%s", gOv002_SharedCardEffectPath) >= 32)
                        abort();
                    s->tracking = 1;
                    break;
                }
        }
    }
    if (!s->tracking) {
        for (int i = 0; i < 2; i++)
            for (int j = 0; j < 5; j++) {
                Card *c = at(i, j, 256);
                if (c && c->active)
                    return;
            }
        for (int i = 0; i < 2; i++) {
            s->effects[i] = NULL;
            s->active[i].side = s->previous[i].side = i;
            s->active[i].slot = s->previous[i].slot = 31;
        }
    }
}
static void camera_target(BoardMessage *s, PcCameraScript *scene, BoardCard sel, Vec p, int face,
                          int id) {
    if (s->cooldown > 0)
        s->cooldown--;
    for (int i = 0; i < 2; i++)
        if (s->reserved3[i] > 0)
            s->reserved3[i]--;
    if (s->other > 0 && --s->other == 0) {
        Sound_FadeOut(Ov002_GetFieldSpellSound(s->flag), 480);
        Sound_SetVolume(pc_board_music(), 127, 480);
    }
    if (s->duration > 0)
        s->duration--;
    if (moved(sel, s->priorChoice))
        s->reservedState = 3;
    if (s->reservedState > 0)
        s->reservedState--;
    int flags = Script_GetSharedValue(0);
    if (!(flags & 1)) {
        int m = s->mode;
        int x = p.x, y = p.y, z = p.z - 64, y2 = 96, z2 = p.z + 96;
        s->priorChoice = sel;
        s->stage = 0;
        s->reserved4 = 0;
        if (m == 1 && s->showingPopup) {
            z = p.z;
            y2 = y;
            z2 = z;
        } else if (m == 0 && !s->cooldown && !s->reserved3[0] && s->waiting) {
            x = y = 0;
            z = -32;
            y2 = z2 = 192;
            s->reserved4 = 1;
        } else if ((m == 5 || m == 14) && s->off_board) {
            x = y = 0;
            z = 32;
            y2 = 192;
            z2 = 288;
            s->reserved4 = 1;
        } else if (m == 2 || m == 3 || m == 5 || m == 6 || m == 10 || m == 11 ||
                   (m == 13 && !s->variant) || m == 14 || (m == 1 && s->followCard) || s->overlap ||
                   (s->waiting && m != 20)) {
            y += m == 5 && s->selected.slot == 14 ? 56 : 40;
            z = p.z - 48;
            y2 = y;
            z2 = p.z + 64;
        } else if (m == 13) {
            y += 24;
            y2 = p.y + 32;
            z = p.z - 48;
            z2 = p.z + 64;
        } else if (m == 9) {
            y += 96;
            z = p.z - 48;
            y2 = y;
        } else if (face && !(m == 1 && !s->showingModel) && m != 22) {
            if (s->pending >= 30) {
                y = 52;
                z2 = p.z + 40;
                y2 = 76;
            } else {
                y = 32;
                z = p.z - 48;
                z2 = p.z + 56;
                y2 = 56;
            }
            s->stage = 1;
        } else if (sel.slot == 11) {
            y = 16;
            if (sel.side == me()) {
                z2 = p.z + 88;
                y2 = 88;
            } else {
                z2 = p.z + 110;
                y2 = 62;
            }
        }
        SET(scene, 0, x);
        SET(scene, 1, y);
        SET(scene, 2, z);
        SET(scene, 3, x);
        SET(scene, 4, y2);
        SET(scene, 5, z2);
        Script_SetSharedValue(0, (flags & ~2) | 1 | (s->reserved4 ? 2 : 0));
    }
    if (s->stage && special(id))
        s->pending++;
    else
        s->pending = 0;
}
static void markers(BoardMessage *s, BoardCard sel, Vec p) {
    int target = Ov002_IsCursorOnOpponentCard(&gOv002_BoardView);
    int blend = Ov002_GetBoardCursorAlpha((char *)&gOv002_BoardView);
    p.z++;
    if (sel.slot != 11)
        p.y += 2;
    for (int n = 0; n < 2; n++) {
        void *h = part(s, 0, n + 49);
        int flags = 3 | 512;
        if (sel.slot == 11) {
            flags |= 64;
            if (!gCardText.active || !Ov002_IsDialogVisible(gOv002_Dialog))
                flags |= 8;
        } else if (sel.slot <= 9)
            flags |= 128;
        xyz(h, p);
        SET(h, 0, flags);
        int hide = any_effect() || s->mode || s->waiting || n != target || blend < 0;
        SET(h, 11, hide ? 0 : (blend * 24) >> 8);
    }
}
static int texture(Card *c, BoardPath *p, int *prev) {
    int id = c->faceUp ? c->id : 0;
    if (*prev & 256) {
        p->id = id;
        *prev &= ~256;
    } else if (id != p->id) {
        path(p, gOv002_SmallCardPictureNameFormat, id);
        return 256;
    }
    return 0;
}
static int hand_alpha(BoardMessage *s, BoardCard sel, int owner, int cameraZ) {
    int m = s->mode;
    if (m == 2 || s->reserved3[0] > 0 || m == 15)
        return 0;
    if (owner == me()) {
        if (m == 1 || (m == 5 && !s->off_board) || m == 6 || m == 9 || m == 10 || s->reserved3[1] > 0 ||
            m == 11 || (m == 14 && !s->off_board) || (unsigned)m - 16 <= 3)
            return 0;
        int a = cameraZ >> 4;
        return a >= 272 ? 31 : a <= 240 ? 0 : ((a - 240) * 31) / 32;
    }
    return sel.slot == 11 && sel.side != me() && (unsigned)m - 9 <= 1 ? 0 : 31;
}
static int hide_card(BoardMessage *s, int monster) {
    int m = s->mode;
    return m == 5 || m == 9 || m == 10 || s->reserved3[1] > 0 || (m == 11 && !s->unused[1]) ||
           (m == 14 && !monster) || (m == 1 && s->special);
}
static void cards(BoardMessage *s, BoardCard sel, Vec camera, int owner) {
    int start = gOv002_BoardView.hands[owner].base;
    int m = s->mode;
    for (int i = 0; i < 8; i++) {
        int slot = owner * 8 + i;
        BoardPath *item = s->paths + slot;
        void *h = part(s, 0, slot);
        if (i >= shown(owner)) {
            clear(item);
            SET(h, 0, 0);
            SET(h, 1, 0);
            continue;
        }
        Card *c = at(owner, 11, i + start);
        int prev = ScriptObject_GetValueThunk(h, 1);
        int flags = 1 | 512 | texture(c, item, &prev);
        Vec p = locate(s, owner, 11, i + start);
        if (m == 21 && s->pulseTarget == owner) {
            p.y += (-64 * s->pulse) / 256;
            p.z += (owner == me() ? 40 : -40) * s->pulse / 256;
        }
        xyz(h, p);
        SET(h, 0, flags);
        SET(h, 1, prev);
        SET(h, 11, hand_alpha(s, sel, owner, camera.z));
    }
    for (int i = 0; i < 16; i++) {
        if (i == 11)
            continue;
        int slot = owner * 15 + 16 + i - (i > 11);
        BoardPath *item = s->paths + slot;
        void *h = part(s, 0, slot);
        int prev = ScriptObject_GetValueThunk(h, 1), flags = 0;
        Card *c = at(owner, i, 0);
        if (c->active) {
            flags = 1 | (c->rotated ? 16 : 0) | texture(c, item, &prev);
            if (!(item->value & 512) || i >= 12) {
                xyz(h, locate(s, owner, i, 0));
                flags |= 512;
                item->value |= 512;
            }
        } else
            clear(item);
        SET(h, 0, flags);
        SET(h, 1, prev);
        int hide =
            m == 2 || s->reserved3[0] > 0 ||
            (i < 12 && ((hide_card(s, i <= 4) && matches(sel, owner, i)) || moving(s, owner, i))) ||
            (m == 20 && s->step == 2 && i == 13) ||
            (m == 22 && s->effectVisible && s->effectSide == owner && (s->effectKind & (1 << i)));
        SET(h, 11, hide ? 0 : 31);
    }
}
/* The first four bytes have a separate EUR label. The following
 * 98 bytes are part of the same array of 17 six-byte rows. */
static Zone neighbours(unsigned area) {
    if (area >= 17)
        abort();
    Zone z;
    if (!area) {
        memcpy(&z, &gOv002_AreaNeighbours, 4);
        memcpy(&z.order, gOv002_PictureIndexByArea, 2);
    } else
        memcpy(&z, gOv002_PictureIndexByArea + area * sizeof z - 4, sizeof z);
    return z;
}
static void previews(BoardMessage *s, BoardCard sel, Card *card, Vec p) {
    int owner = sel.side, area = sel.slot;
    int base = gOv002_BoardView.hands[owner].base;
    int start = area == 11 ? sel.index - base : neighbours(area).order;
    for (int k = 0; k < 3; k++) {
        int slot = (k + start) % 3;
        if ((unsigned)slot >= 3)
            abort();
        BoardPath *item = s->paths + 64 + slot;
        void *h = part(s, 0, slot + 46);
        int flags = 0, prev = ScriptObject_GetValueThunk(h, 1);
        int zone = area;
        Card *c = NULL;
        Vec other = p;
        if (!k)
            c = card;
        else if (area == 11) {
            int next = sel.index + (k == 1 ? 1 : -1);
            if (next >= base && next - base < shown(owner)) {
                c = at(owner, area, next);
                other = locate(s, owner, area, next);
            }
        } else {
            zone = neighbours(area).neighbour[k == 1];
            if (zone >= 0) {
                c = at(owner, zone, 0);
                other = locate(s, owner, zone, 0);
            }
        }
        int visible = 0;
        if (c && c->active) {
            flags = 5 | 512;
            if (zone == 11)
                flags |= 64 | (k == 0 ? 8 : 0);
            else if (owner != me())
                flags |= 32;
            if (c->rotated)
                flags |= 16;
            xyz(h, other);
            int show = c->faceUp || (k == 0 && gCardText.active &&
                                     ((owner == me() && zone != 13) || gOv002_Duel_DuelKind == 3));
            int id = show ? c->id : 0;
            if (prev & 256) {
                item->id = s->ids[0][slot] = s->ids[1][slot];
                prev &= ~256;
            } else if (id != s->ids[0][slot]) {
                path(item, gOv002_CardPictureNameFormat, id);
                s->ids[1][slot] = id;
                flags |= 256;
            }
            int m = s->mode;
            visible = !(m == 2 || s->reserved3[0] > 0 || m == 3 || hide_card(s, zone <= 4) ||
                        (unsigned)m - 16 <= 3 || (unsigned)m - 21 <= 1 ||
                        (!k && zone < 11 && moving(s, owner, zone)) ||
                        (m == 20 && s->step == 2 && zone == 13) ||
                        (gCardText.active && Ov002_IsDialogVisible(gOv002_Dialog)));
        }
        s->offsets[slot] = visible;
        if (!visible) {
            clear(item);
            flags = prev = 0;
            s->ids[0][slot] = s->ids[1][slot] = -1;
        }
        SET(h, 0, flags);
        SET(h, 1, prev);
        SET(h, 11, visible ? 31 : 0);
    }
    int flags = Script_GetSharedValue(23);
    if (moved(sel, s->cursor))
        flags = sel.slot == 11 ? 8 : 0;
    else if (flags > 0)
        flags--;
    Script_SetSharedValue(23, flags);
    s->cursor = sel;
}
static int model_alpha(BoardMessage *s, int owner, int i, Vec pos, Vec camera) {
    int m = s->mode;
    if (m == 2 || s->reserved3[0] > 0 || (unsigned)m - 17 <= 2)
        return 0;
    if (matches(s->active[0], owner, i) || matches(s->active[1], owner, i))
        return 0;
    int shared = Script_GetSharedValue(1);
    if (shared & 2)
        return 0;
    if (((shared & 1) || m == 1 || m == 9 || m == 10 || s->reserved3[1] > 0 || m == 11) &&
        matches(s->detail, owner, i))
        return 0;
    if (moving(s, owner, i))
        return 0;
    if (((shared & 1) || s->stage) && s->enabled && owner == s->detail.side && i != s->detail.slot &&
        s->detail.slot <= 4) {
        int d = abs(pos.x - (camera.x >> 4));
        return d <= 36 ? 31 : d >= 72 ? 0 : ((d - 36) * 31) / 36;
    }
    return pos.z > (camera.z >> 4) - 40 ? 0 : 31;
}
static void models(BoardMessage *s, Vec camera) {
    for (int owner = 0; owner < 2; owner++)
        for (int i = 0; i < 5; i++) {
            Card *c = at(owner, i, 0);
            int slot = owner * 5 + i, flags = 0;
            BoardPath *item = s->paths + 46 + slot;
            void *h = part(s, 1, slot);
            Vec p = locate(s, owner, i, 0);
            if (c->active && c->faceUp) {
                flags = 1;
                int result = s->mode == 2 || (Script_GetSharedValue(1) & 2)
                                 ? -1
                                 : Ov002_MakeMiniMonsterPath(s, c->id, !c->rotated, owner == (me() ^ 1),
                                                       item->name, owner, i);
                if (result >= 0) {
                    if (strcmp(item->name, s->slots[slot])) {
                        flags |= 256;
                        strcpy(s->slots[slot], item->name);
                    }
                    flags |= 4096;
                    if (result & 256)
                        flags |= (result & 255) == 0 ? 8192 : 16384;
                    if (special(c->id))
                        flags |= 32768;
                }
                if (!(item->value & 512)) {
                    xyz(h, p);
                    flags |= 512;
                    item->value |= 512;
                }
            } else {
                clear(item);
                s->slots[slot][0] = 0;
            }
            SET(h, 0, flags);
            SET(h, 11, model_alpha(s, owner, i, p, camera));
        }
}
static void detail(BoardMessage *s, BoardCard sel, int face, Card *card, Vec p, int ready) {
    void *h = part(s, 1, 10);
    int flags = 0, prev = ScriptObject_GetValueThunk(h, 1), m = s->mode;
    if ((m == 1 && !s->showingModel) || m == 3 || m == 9 || m == 10 || s->reserved3[1] > 0 ||
        (m == 11 && !s->unused[1]) || (unsigned)m - 17 <= 2 || same(s->detail, s->active[0]) ||
        same(s->detail, s->active[1]) || moving(s, s->detail.side, s->detail.slot) || s->reserved4) {
        s->first = s->second = -1;
        s->index = 0;
        s->detail = sel;
        SET(h, 0, 0);
    } else if (face) {
        const BoardView *v = Ov002_GetCardViewInfo(s, card->id, 1, sel.side, sel.slot);
        flags = 1 | (Card_IsToon(v->id) ? 8192 : 0) | (card->rotated ? 16 : 0);
        if (prev & 2048) {
            s->index = (s->index & ~16) | (flags & 16);
            prev &= ~2048;
        } else if ((flags ^ s->index) & 16)
            flags |= 2048;
        if (prev & 256) {
            prev &= ~256;
            s->first = s->second;
        } else if (v->id != s->first ||
                   (ready && s->first == s->second && v->frame != Script_GetSharedValue(21))) {
            s->second = v->id;
            flags |= 256;
        }
        if (!s->reservedState) {
            SET(h, 14, v->frame);
            SET(h, 15, v->palette);
            SET(h, 13, v->sub);
            int rot = flags & 16;
            SET(h, 3, p.x + (rot ? v->rotX : v->x));
            SET(h, 4, p.y + (rot ? v->rotY : v->y));
            SET(h, 5, p.z + (rot ? v->rotZ : v->z) - 6);
            SET(h, 10, v->scale);
            s->detail = sel;
            flags |= 512;
        }
    } else {
        if (!s->reservedState) {
            s->first = s->second = -1;
            s->index = 0;
            s->detail = sel;
            s->detail.slot = 31;
        }
        Script_SetSharedValue(1, Script_GetSharedValue(1) & ~1);
    }
    if (s->startModel) {
        s->startModel = 0;
        flags |= 16384;
    }
    if (s->unused[0]) {
        s->unused[0] = 0;
        flags |= 32768;
    }
    if (!s->reservedState) {
        SET(h, 0, flags);
        SET(h, 1, prev);
    }
    h = part(s, 1, 11);
    if (s->startPopup) {
        const BoardPopup *v = Ov002_GetSummonView(s, s->modelId, 0, -1, -1);
        SET(h, 14, v->kind);
        SET(h, 13, v->frame);
        SET(h, 3, p.x + v->x);
        SET(h, 4, p.y + v->y);
        SET(h, 5, p.z + v->z);
        SET(h, 6, v->rx);
        SET(h, 7, v->ry);
        SET(h, 8, v->rz);
        SET(h, 10, v->scale);
        SET(h, 12, v->angle);
    }
    SET(h, 0, !!s->startPopup);
    s->startPopup = 0;
}
void Ov002_UpdateDuelEffects(BoardMessage *s) {
    int old = s->mode;
    BoardCard sel;
    if ((unsigned)old - 1 < 11 || old == 14 || old == 20)
        sel = s->selected;
    else
        memcpy(&sel, &gOv002_BoardView.cursor, sizeof sel);
    Vec p = locate(s, sel.side, sel.slot, sel.index);
    Card *card = at(sel.side, sel.slot, sel.index);
    int face = sel.slot <= 4 && card && card->active && card->faceUp;
    int id = card ? card->id : 0;
    PcCameraScript *scene = Script_FindObject(s->scripts[0], 1, 0);
    Vec camera = scene->eye;
    PcCardObject *model = part(s, 1, 10);
    int ready = (model->flags & 3) == 3 && !Script_IsModelBusy(model);
    dispatch_message(s);
    track_cards(s, old);
    camera_target(s, scene, sel, p, face, id);
    markers(s, sel, p);
    for (int i = 0; i < 2; i++)
        cards(s, sel, camera, i);
    previews(s, sel, card, p);
    models(s, camera);
    detail(s, sel, face, card, p, ready);
    Script_SetSharedValue(2, s->mode);
    Script_SetSharedValue(3, s->step);
    for (int side = 0; side < 2; side++)
        for (int i = 0; i < 4; i++) {
            int16_t count;
            Card *pile = at(side, 12 + (i < 2 ? 1 - i : i), 0);
            memcpy(&count, (char *)pile + 42, sizeof count);
            Script_SetSharedValue(10 + 2 * i + (side != me()), count > 40 ? 40 : count);
        }
    s->tick++;
}
