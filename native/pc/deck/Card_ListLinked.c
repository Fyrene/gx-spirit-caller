#include "game/ov006_core.h"
#include "card_storage.h"
#include "resources.h"
#include <stdlib.h>
#include <stdio.h>

typedef struct { u16 first, second; } card_pair_t;
extern DuelCardTables *gCardData;
/* EUR gCardLinkGroupTests. All 35 predicates take card IDs, never addresses. */
typedef int CardTest(int);
extern CardTest Card_MatchesBlueEyesWhiteDragon, Card_MatchesDarkMagician, Card_MatchesHarpieLady, Card_MatchesUmi;
extern CardTest Card_MatchesPolymerization, Card_IsCyberDragonOrProto, Card_IsBubblemanOrNeoBubbleman, Card_HasToonName;
extern CardTest Card_IsArchfiend, Card_IsGravekeeper, Card_IsGuardian, Card_IsDarkScorpion;
extern CardTest Card_IsAmazoness, Card_IsNinja, Card_IsLvMonster, Card_IsElementalHero;
extern CardTest Card_IsDestinyHero, Card_IsInNeosGroup, Card_IsOjama, Card_IsBatteryman;
extern CardTest Card_IsInSet1961, Card_IsInSet1837_1913_1962_19BF, Card_IsAncientGear, Card_IsInSet152E_17C7_17C8_17C9_18B1_18B2;
extern CardTest Card_IsThreePartMonsterGroup, Card_IsHarpie, Card_IsRoid, Card_IsVehicroid;
extern CardTest Card_IsNeoSpacian, Card_IsChrysalis, Card_IsInSet1A90, Card_IsPhantomBeast;
extern CardTest Card_IsElementalOrDestinyHero, Card_IsInSet1AD6_1AD7_1AD8, Card_IsGadget;

enum { TESTS = 35, PAIRS = 412 };
static CardTest *const tests[TESTS] = {
    Card_MatchesBlueEyesWhiteDragon, Card_MatchesDarkMagician, Card_MatchesHarpieLady, Card_MatchesUmi,
    Card_MatchesPolymerization, Card_IsCyberDragonOrProto, Card_IsBubblemanOrNeoBubbleman, Card_HasToonName,
    Card_IsArchfiend, Card_IsGravekeeper, Card_IsGuardian, Card_IsDarkScorpion,
    Card_IsAmazoness, Card_IsNinja, Card_IsLvMonster, Card_IsElementalHero,
    Card_IsDestinyHero, Card_IsInNeosGroup, Card_IsOjama, Card_IsBatteryman,
    Card_IsInSet1961, Card_IsInSet1837_1913_1962_19BF, Card_IsAncientGear, Card_IsInSet152E_17C7_17C8_17C9_18B1_18B2,
    Card_IsThreePartMonsterGroup, Card_IsHarpie, Card_IsRoid, Card_IsVehicroid,
    Card_IsNeoSpacian, Card_IsChrysalis, Card_IsInSet1A90, Card_IsPhantomBeast,
    Card_IsElementalOrDestinyHero, Card_IsInSet1AD6_1AD7_1AD8, Card_IsGadget,
};

static void append(u16 *out, int *count, u16 card) {
    if (*count >= TRUNK_SIZE) {
        fprintf(stderr, "Related card buffer full at %d\n", *count);
        abort();
    }
    out[(*count)++] = card;
}

int Card_ListLinked(int id, unsigned short *out) {
    int k;
    const card_pair_t *pairs = gCardData->extra;
    CardTest *test;
    int count;
    int results[TESTS];
    int i;
    int j;

    if (!pairs || duel_block_length(pairs) < PAIRS * sizeof *pairs) {
        fprintf(stderr, "Missing EUR link table\n");
        abort();
    }
    count = 0;
    for (i = 0; i < TESTS; i++) {
        results[i] = tests[i](id);
    }

    i = gCardTableLength;
    for (j = 0; j < PAIRS; j++) {
        int first = pairs[j].first;
        if (pairs[j].second == TESTS) {
            fprintf(stderr, "Unknown linked card test in row %d\n", j);
            abort();
        }
        if (id == first) {
            unsigned int second = pairs[j].second;
            if (second < TESTS) {
                test = tests[second];
                for (k = 1; k < i; k++) {
                    unsigned int card = Card_GetId(k);
                    if (Card_WasObtained(card) && test(card)) {
                        if (!out) {
                            return 1;
                        }
                        append(out, &count, card);
                    }
                }
            } else if (Card_WasObtained(second)) {
                if (!out) {
                    return 1;
                }
                append(out, &count, second);
            }
        } else if (id == pairs[j].second) {
            if (Card_WasObtained(first)) {
                if (!out) {
                    return 1;
                }
                append(out, &count, first);
            }
        } else if (pairs[j].second < TESTS && results[pairs[j].second] && Card_WasObtained(first)) {
            if (!out) {
                return 1;
            }
            append(out, &count, first);
        }
    }
    return count;
}
