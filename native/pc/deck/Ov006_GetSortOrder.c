#include "game/ov006_core.h"

int Ov006_GetSortOrder(CardStore *store, int list) {
    (void)store;
    return gOv006_SortOrders[list];
}
