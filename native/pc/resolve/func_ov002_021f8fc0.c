typedef unsigned short u16;
typedef unsigned int u32;
struct F021f4a4c_F2 { u16 bit0:1; u16 fld5:5; u16 rest:10; };
struct F021f4a4c_Self { u16 pad0; struct F021f4a4c_F2 f2; };
struct Obj { u16 id; u16 side:1; u16 pad:5; u16 tag:6; u16 top:4; u16 other[4]; u16 result; };
struct State { char pad[0x5b4]; int step; };
#include "request/request.h"
extern struct State data_ov002_022ce288;
extern int data_ov002_022cd744[];
extern void func_ov002_021ae400(int a, int b);
extern int func_ov002_022107b4(int a, int b, int c);
extern void func_ov002_022592ec(int arg0);
extern int Ov002_IsTargetPicked(void);
extern int func_ov002_021c38c4(int, int);
extern unsigned int Card_GetLevel(int id);
extern int func_ov002_021f4a4c(struct F021f4a4c_Self *self, int unused1);
int func_ov002_021f8fc0(struct Obj *self, int arg) {
    switch (data_ov002_022ce288.step) {
    case 0:
        if (self->tag == 0x23) {
            data_ov002_022ce288.step = 2;
            return 0;
        }
        func_ov002_021ae400(self->side, 0x29);
        if (data_ov002_022cd744[self->side] == 1)
            Ov002_AiPickTarget(self->side, 2, func_ov002_022107b4);
        else
            func_ov002_022592ec(pc_request_reference(func_ov002_022107b4));
        data_ov002_022ce288.step++;
        return 0;
    case 1:
        if (Ov002_IsTargetPicked() != 0) {
            int side = data_ov002_022cf16c.selectedPlayer;
            int index = data_ov002_022cf16c.selectedIndex;
            func_ov002_021d7a1c(side, index);
            if (self->id != 0x1895) {
                if (self->id == 0x18cb) {
                    Ov002CardWord *card = &data_ov002_022cf16c.players[side & 1].hand[index];
                    self->result = func_ov002_021c38c4(side, card->index * 2 + card->player);
                }
            } else {
                self->result = Card_GetLevel(data_ov002_022cf16c.players[side & 1].hand[index].id);
            }
            data_ov002_022ce288.step++;
            return 0;
        }
        data_ov002_022ce288.step--;
        return 0;
    case 2:
        if (self->id == 0x1727 || self->id == 0x1895)
            func_ov002_021f4a4c((struct F021f4a4c_Self *)self, arg);
        return 1;
    default:
        return 0;
    }
}





#include "adapter.h"
GX_CONTEXT_FLAG(func_ov002_021f8fc0)
