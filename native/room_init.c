#include "game/ov012_core.h"
#include "build/scene_regs.h"
#include "build/room-abi/ov012_room.c"

/* Cross-unit lifecycle checks run inside the isolated replay test. */
int check_room_init(void) {
    if (!Ov012_InitRoom()) return 0;
    Room *r=&gOv012_Room;
    if (r->shownObject!=255 || r->scrollX || r->scrollY || !r->allocator.functions ||
        r->allocator.heap!=data_02104f1c.heap || r->allocator.alignment!=4) return 0;
    if (REG_VIEWPORT!=0xbfff0000 || REG_SWAP_BUFFERS!=2 || (REG_POWCNT1&LCD_SWAP)) return 0;
    if ((REG_DISP3DCNT&0x301e)!=0x18) return 0;
    /* ShowPlanes writes the scene cache. UpdateScreens commits it to the host. */
    extern void func_ov000_021ab8f8(void);
    func_ov000_021ab8f8();
    return (REG_DISPCNT&0x1f00)==0x1200 && (REG_DB_DISPCNT&0x1f00)==0x1100;
}
