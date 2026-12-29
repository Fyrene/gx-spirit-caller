#include "rewards.h"
#include "game/scene2d.h"
#include "game/ov002_duel.h"
#include "field_draw.h"
#include "sound.h"
#include "controls.h"
#include <nitro/g2.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
extern unsigned short Card_GetIndex(int), Ov002_GetSpiritCardId(int);
extern int Ov002_IsCardIdKnown(int), Link_GetKind(void), Ov002_CalculateDuelBonus(int);
extern int Ov002_IsDuelBannerActive(int *);
extern unsigned Duel_GetBaseResultAmount(int), Player_GetNextLevelExp(int);
extern void Card_Give(int, int);
extern char gOv002_ResultRateFormat[];
extern const char gOv002_ResultZeroDigits[];
extern u16 gOv002_SpiritLevelExpThresholds[67];
extern struct {
    char pad[0xcc];
    int card, state, busy;
} gOv002_DuelScene;

/* 021b0c28 passes a numeric ID to the knowledge test. */
int Ov002_IsDuelBonusCardKnown(int id) { return Ov002_IsCardIdKnown(id); }
int Card_GetOwnedCount(int id) {
    unsigned i = Card_GetIndex(id);
    return gSave.cardCounts[i / 2] >> ((i & 1) * 4) & 15;
}
void Card_SetOwnedCount(int id, int value) {
    unsigned i = Card_GetIndex(id), shift = (i & 1) * 4;
    u8 *b = gSave.cardCounts + i / 2;
    *b = (*b & ~(15u << shift)) | ((unsigned)value << shift);
}
static void unlock_title(unsigned n) {
    u32 bit = 1u << (n % 32);
    if (gSave.titles[n / 32] & bit)
        return;
    gSave.titles[n / 32] |= bit;
    gSave.newTitle = 1;
}
/* 021064a8 is the final 16-byte field before packs in the EUR save.
 * The 112 flags are serialized little endian, at a byte boundary. */
_Static_assert(offsetof(Save, packs) == 0x156c && offsetof(Save, newTitle) == 0xa78, "EUR save");
static u8 *bonus_bits(void) { return (u8 *)&gSave + offsetof(Save, packs) - 16; }
int Ov002_IsNewDuelBonus(int v) {
    if (v <= 7 || v >= 112)
        return 0;
    return !(bonus_bits()[v / 8] & (1u << (v % 8)));
}
/* Mode 11 emits 0x8000 | kind for a second line. The unsigned
 * halfword minus four addresses 021074a4..021074b7 in the second
 * EUR sound worker stack. Keep these guest words separate from
 * both the serialized flags and the host thread's stack. */
uint32_t pc_reward_stack_words[5];
void Ov002_MarkDuelBonusSeen(int v) {
    if (v <= 7)
        return;
    if (v >= 0x8001 - 4 && v <= 0x8000 + 117 - 4) {
        pc_reward_stack_words[v / 32 - 1023] |= 1u << (v % 32);
        return;
    }
    if (v >= 128)
        abort();
    bonus_bits()[v / 8] |= 1u << (v % 8);
}
static int partner(void) {
    unsigned n = (gSave.looks & LOOKS_SPIRIT) >> LOOKS_SPIRIT_SHIFT;
    if (n > 16)
        abort();
    return n;
}
static int rate(int index) { return gSave.spiritStates[index - 1].level * 4 + 102; }
static int wifi(void) { return Link_GetKind() == 2 && gSharedState.opponentFriend < 0; }
/* EUR 022b18a0 */
int Ov002_GetResultAmount(PcMenu *p, int kind) {
    int won = gOv002_Duel.winner == 1;
    int puzzle = gOv002_Duel.duelKind == 3;
    int level = gSharedState.opponentLevel;
    switch (kind) {
    case 1:
    case 11:
        if (kind == 1 && gSharedState.opponentFriend >= 0 && Link_GetKind())
            return 0;
        if (won && !puzzle) {
            int v = Duel_GetBaseResultAmount(level);
            return kind == 1 && partner() == 4 ? v * rate(4) / 100 : v;
        }
        return 0;
    case 2:
        if ((gSharedState.opponentFriend >= 0 && Link_GetKind()) || !gOv002_DuelScene.card)
            return 0;
        return won && !puzzle ? (int)Duel_GetBaseResultAmount(level) / 10 : 0;
    case 3:
        return 0;
    case 4:
        return puzzle ? level * 150 : 0;
    case 6:
        return gOv002_Duel.winner == 3 ? (int)Duel_GetBaseResultAmount(level) / 2 : 0;
    case 10: {
        int total = 0;
        for (unsigned i = 0; i < p->bits; i++)
            total += (wifi() ? gSave.wifiLevel : gSave.level) - i;
        return total * 100;
    }
    case 116: {
        int sum = 0;
        for (int i = 0; i < p->count; i++)
            sum += Ov002_IsNewDuelBonus(p->icons[i] - 4);
        return sum * 50;
    }
    case 117:
        return partner() == 1 ? p->f58 * rate(1) / 100 : p->f58;
    default:
        return Ov002_CalculateDuelBonus(kind - 4);
    }
}
static char *clear_row(int i) {
    char *dst = (char *)G2S_GetBG2CharPtr() + 64 + i * 0x680;
    memset(dst, 0, 0x680);
    return dst;
}
static void write_row(int i, int colour) {
    Text_WriteMap(&gTextState, G2S_GetBG2ScrPtr() + i * 64, i * 52 + 2, colour);
}
/* EUR 022b1bac. 96 row IDs followed by a cache of 16 visible IDs. */
static int draw_row(PcMenu *p, int index, int kind) {
    if (kind == 2 && !partner())
        return 0;
    index &= 15;
    u16 *cache = p->icons + 96;
    if (kind == cache[index])
        return 1;
    if (kind & 0x8000) {
        kind &= 0x7fff;
        index = (index - 1) & 15;
    }
    cache[index] = kind;
    char *dst = clear_row(index);
    Text_InitArea(&gTextState, 26, 2);
    char label[256];
    char *text;
    if ((kind == 1 && partner() == 4) || (kind == 117 && partner() == 1)) {
        int amount = kind == 1 ? (int)Duel_GetBaseResultAmount(gSharedState.opponentLevel) : p->f58;
        if ((unsigned)snprintf(label, sizeof label, gOv002_ResultRateFormat, GameText_Get(kind + 0x838),
                               amount, rate(partner())) >= sizeof label)
            abort();
        text = label;
    } else
        text = GameText_Get(kind == 1 ? 0x839 : kind == 2 ? 0x8b7 : kind + 0x837);
    Text_DrawWithOutline(&gTextState, text, dst, 1, 2, 12);
    int colour = kind == 1 || kind == 2          ? 3
                 : kind == 3 || kind == 117      ? 4
                 : Ov002_IsNewDuelBonus(kind - 4) ? 2
                                                 : 0;
    int rows = 1;
    if (!Text_IsFinished(&gTextState) || gTextState.x >= 182 || kind == 1 || kind == 2) {
        write_row(index, colour);
        index = (index + 1) & 15;
        cache[index] = kind | 0x8000;
        dst = clear_row(index);
        if (!Text_IsFinished(&gTextState))
            Text_DrawWithOutline(&gTextState, gTextState.rest, dst, 1, 2, 12);
        rows++;
    }
    int value = Ov002_GetResultAmount(p, kind);
    if (kind == 1 || kind == 2 || kind == 117 || value > 0) {
        Text_SetLanguage(0);
        int x = 194;
        do {
            char digit[3];
            memcpy(digit, gOv002_ResultZeroDigits, 3);
            digit[1] += value % 10;
            Text_DrawWithOutline(&gTextState, digit, dst, x, 2, 12);
            value /= 10;
            x -= 10;
        } while (value);
        Text_SetLanguage(gSave.language);
    }
    write_row(index, colour);
    return rows;
}
/* EUR 022b2048. total tracks the next reward stage, f50/f54 are
 * remaining units and delay, and f58 accumulates duel points. */
void Ov002_UpdateDuelResults(PcMenu *p) {
    if (p->total <= 117) {
        int online = wifi();
        u16 *level = online ? &gSave.wifiLevel : &gSave.level;
        u32 *exp = online ? &gSave.wifiExperience : &gSave.experience;
        int player = partner();
        SavedSpirit *rank = player ? gSave.spiritStates + player - 1 : NULL;
        int busy = 0;
        if (p->scroll + 104 < p->count * 16) {
            p->scroll += 2;
            busy = 1;
        }
        if (p->f54) {
            p->f54--;
            busy = 1;
        } else if (Ov002_IsDuelBannerActive(&gOv002_DuelBanner.state))
            busy = 1;
        else if (p->f50 && p->total == 1) {
            p->f50--;
            (*exp)++;
            if (!(p->f50 % 8))
                Sound_PlayEffect(64, -1, 0, 1);
            if (Player_GetNextLevelExp(*level) <= *exp && *level < 99) {
                (*level)++;
                *exp = 0;
                p->bits++;
                Ov002_StartDuelBannerMode(&gOv002_DuelBanner, 10, 0);
            }
            busy = 1;
        } else if (p->f50 && p->total == 2) {
            if (!rank || rank->level > 2)
                abort();
            p->f50--;
            rank->points++;
            if (!(p->f50 % 8))
                Sound_PlayEffect(64, -1, 0, 1);
            if (gOv002_SpiritLevelExpThresholds[player * 4 + rank->level] <= rank->points && rank->level < 2) {
                rank->level++;
                rank->points = 0;
                Ov002_StartDuelBannerMode(&gOv002_DuelBanner, 10, 0);
                Card_Give(Ov002_GetSpiritCardId(player - 1), 1);
            }
            busy = 1;
        } else if (p->f50 && p->total == 117) {
            if (Touch_IsPressed() || (gKeys.pressed & 1)) {
                gSave.points += p->f50;
                p->f50 = 0;
            } else {
                p->f50--;
                gSave.points++;
            }
            if (gSave.points >= 100000)
                unlock_title(8);
            if (!(p->f50 % 8))
                Sound_PlayEffect(64, -1, 0, 1);
            busy = 1;
        }
        if (busy)
            p->index = 0;
        else if (p->total == 117)
            p->total++;
        else if (gSharedState.frame % 24 == 0) {
            for (; p->total < 117; p->total++) {
                int kind = p->total + 1;
                int value = Ov002_GetResultAmount(p, kind);
                if (p->total < 3 || kind == 117 || value) {
                    int rows = draw_row(p, p->count, kind);
                    if (kind == 1) {
                        p->f50 = *level < 99 ? value : 0;
                        p->f54 = *level < 99 ? 60 : 0;
                    } else if (kind == 2) {
                        if (!rank) {
                            p->total = kind;
                            break;
                        }
                        p->f50 = rank->level < 2 ? value : 0;
                        p->f54 = rank->level < 2 ? 60 : 0;
                    } else if (kind == 117) {
                        p->f50 = value;
                        p->f54 = 30;
                    } else
                        p->f58 += value;
                    p->icons[p->count++] = kind;
                    if (rows > 1)
                        p->icons[p->count++] = kind | 0x8000;
                    p->total++;
                    if (p->total + 1 < 117 && p->count >= 91)
                        p->total = 116;
                    Sound_PlayEffect(70, -1, 0, 1);
                    break;
                }
            }
        }
        if (gOv002_DuelScene.busy < 2)
            gOv002_DuelScene.busy = 2;
        if (!busy)
            p->index = 2;
    } else {
        if (p->scroll > 0 && p->index == 1)
            p->scroll -= 2;
        if (p->scroll + 104 < p->count * 16 && p->index == 2)
            p->scroll += 2;
        if (p->scroll < p->f2c) {
            int i = p->scroll / 16, end = p->f2c / 16;
            if (end >= i + 16)
                end = i + 16;
            for (; i < end; i++)
                draw_row(p, i, p->icons[i]);
        } else if (p->scroll > p->f2c) {
            int i = (p->scroll + 103) / 16, end = i - 16;
            if (end <= (p->f2c + 103) / 16)
                end = (p->f2c + 103) / 16;
            for (; i > end; i--)
                draw_row(p, i, p->icons[i]);
        }
    }
    p->f2c = p->scroll;
}
