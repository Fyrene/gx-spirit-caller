#include "game/ov006_core.h"

int Ov006_HasGenre(int card, int genre) {
    int index = Card_GetIndex(card);

    return (int)(gOv006_Order.genres[index][genre / 32] & (1u << (genre % 32)));
}
