#include "game/ov006_core.h"

int Ov006_FreeGenres(CardStore *store) {
    (void)store;
    if (gOv006_Order.genres != 0) {
        Task_Invoke(gOv006_Order.genres);
        gOv006_Order.genres = 0;
    }
    return 1;
}
