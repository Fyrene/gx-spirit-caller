#include "platform.h"
#include "room.h"

int has_save;
void restore_slot_data(void) {}
int typing(void) { return 0; }
int room_picking(void) { return 0; }
int game_tick(Input input) {
    static Input sampled;
    Input previous=sampled;
    sampled=input;
    if (host_wait_transfer()) return 0;
    // These callbacks sample during the update submitted to the next VBlank.
#ifdef GX_MAP_QUEUE
    extern int janken_bound(void);
    if (janken_bound()) return title_dispatch(input);
#endif
    return title_dispatch(dispatched_overlay()==11 || dispatched_overlay()==5 ? input : previous);
}
