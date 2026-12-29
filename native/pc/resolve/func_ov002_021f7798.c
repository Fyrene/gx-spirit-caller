typedef struct {
    unsigned short id;
    unsigned short lo : 6;
    unsigned short kind : 6;
    unsigned short mode : 2;
    unsigned short hi : 2;
} Rec;

extern int Ov002_StartOptionalActivation(void *self, void *arg);

int Ov002_StartSpiritReturnOrEffect(Rec *self, void *arg) {
    if (self->mode == 1 && self->kind == 5) {
        return 1;
    }
    switch (self->id) {
    case 0x1503:
        return Ov002_StartOptionalActivation(self, arg);
    }
    return 1;
}

#include "adapter.h"
GX_RECORDS(Ov002_StartSpiritReturnOrEffect, 0)
