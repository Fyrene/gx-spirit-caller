#include "game/ov006_core.h"
#include "card_storage.h"
#include "resources.h"
#include <stdlib.h>
#include <stdio.h>

typedef struct { u16 first, second; } card_pair_t;
extern DuelCardTables *gCardData;
/* EUR data_020be794. All 35 predicates take card IDs, never addresses. */
typedef int CardTest(int);
extern CardTest func_0202b43c, func_0202b454, func_0202b46c, func_0202b484;
extern CardTest func_0202b49c, func_0202b4b4, func_0202b4d4, Card_HasToonName;
extern CardTest Card_IsArchfiend, Card_IsGravekeeper, func_0202e60c, Card_IsDarkScorpion;
extern CardTest Card_IsAmazoness, Card_IsNinja, Card_IsLvMonster, Card_IsElementalHero;
extern CardTest Card_IsDestinyHero, func_0202ed04, Card_IsOjama, func_0202ef08;
extern CardTest func_0202ef38, func_0202effc, Card_IsAncientGear, func_0202f164;
extern CardTest func_0202f1d8, Card_IsHarpie, Card_IsRoid, Card_IsVehicroid;
extern CardTest func_0202f430, func_0202f410, func_0202f46c, func_0202f500;
extern CardTest Card_IsElementalOrDestinyHero, func_0202f59c, Card_IsGadget;

enum { TESTS = 35, PAIRS = 412 };
static CardTest *const tests[TESTS] = {
    func_0202b43c, func_0202b454, func_0202b46c, func_0202b484,
    func_0202b49c, func_0202b4b4, func_0202b4d4, Card_HasToonName,
    Card_IsArchfiend, Card_IsGravekeeper, func_0202e60c, Card_IsDarkScorpion,
    Card_IsAmazoness, Card_IsNinja, Card_IsLvMonster, Card_IsElementalHero,
    Card_IsDestinyHero, func_0202ed04, Card_IsOjama, func_0202ef08,
    func_0202ef38, func_0202effc, Card_IsAncientGear, func_0202f164,
    func_0202f1d8, Card_IsHarpie, Card_IsRoid, Card_IsVehicroid,
    func_0202f430, func_0202f410, func_0202f46c, func_0202f500,
    Card_IsElementalOrDestinyHero, func_0202f59c, Card_IsGadget,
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
