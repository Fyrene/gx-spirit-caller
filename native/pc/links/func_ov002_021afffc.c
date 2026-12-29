#include "card_list_storage.h"

void Ov002_SelectListCardByOrder(int id) {
    for (int i = 0; i < gOv002_CardList.count; ++i) {
        if (id == gOv002_CardListAreas[i] >> 8) {
            gOv002_CardList.index = i;
            return;
        }
    }
    gOv002_CardList.index = -1;
}
