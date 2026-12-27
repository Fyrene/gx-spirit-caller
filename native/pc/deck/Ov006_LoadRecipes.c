#include "game/ov006_core.h"

/* The player's recipes keep their numbers, with gaps; the samples move together. */
int Ov006_LoadRecipes(CardStore *store) {
    int i;
    int count = 0;

    for (i = 0; i < OWN_RECIPES; i++) {
        if (Ov006_HasRecipe(store, RECIPE_OWN, i, 1)) {
            if (!Recipe_Load(RECIPE_OWN, i, &store->ownRecipes[i]))
                return 0;
            store->ownPercents[i] = Deck_GetOwnedPercent(&store->ownRecipes[i]);
            store->hasOwn[i / 32] |= 1u << (i % 32);
            count++;
        }
    }
    store->ownCount = count;
    count = 0;
    for (i = 0; i < SAMPLE_RECIPES; i++) {
        if (Ov006_HasRecipe(store, RECIPE_SAMPLE, i, 1)) {
            if (!Recipe_Load(RECIPE_SAMPLE, i, &store->sampleRecipes[count]))
                return 0;
            store->samplePercents[count] = Deck_GetOwnedPercent(&store->sampleRecipes[count]);
            store->sampleNumbers[count] = i;
            store->hasSample[count / 32] |= 1u << (count % 32);
            count++;
        }
    }
    store->sampleCount = count;
    return 1;
}
