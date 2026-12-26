struct F021fae7c_F2 {
    unsigned short bit0   : 1;
    unsigned short multi5 : 5;
    unsigned short kind   : 6;
    unsigned short rest   : 4;
};
struct F021fae7c_Self {
    unsigned short f0;
    struct F021fae7c_F2 f2;
};
struct F021fae7c_State {
    char pad[0x5b4];
    int step;
};

extern struct F021fae7c_State data_ov002_022ce288;
#include "request/request.h"
extern void func_ov002_021e2b3c(void);
extern void func_ov002_021e2c5c(void);

int Ov002_StartPhantasmalMartyrs(struct F021fae7c_Self *self) {
    unsigned int idx;
    if (self->f2.kind == 0x23) {
        return 1;
    }
    switch (data_ov002_022ce288.step) {
    case 0:
        func_ov002_021e2b3c();
        data_ov002_022ce288.step++;
        return 0;
    case 1:
        idx = self->f2.bit0;
        if (data_ov002_022cf16c.players[idx & 1].handCount != 0) {
            Ov002_SendHandCardToGrave(idx, data_ov002_022cf16c.players[idx & 1].hand, 0);
            return 0;
        }
        func_ov002_021e2c5c();
        data_ov002_022ce288.step++;
        return 0;
    }
    return 1;
}

#include "adapter.h"
GX_TRIGGER(Ov002_StartPhantasmalMartyrs)
