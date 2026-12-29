#include "card_list_storage.h"
#include <stdlib.h>

Ov002CardWord *Ov002_GetListCardByOrder(int id) {
    int count = gOv002_CardList.count;
    if (count < 0 || count > 255)
        abort();
    int i = 0;
    while (i < count && (gOv002_CardListAreas[i] >> 8) != id)
        ++i;
    return &gOv002_CardListCards[i];
}
