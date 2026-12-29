extern char data_ov002_022d016c[];
#include "game/ov002_effect.h"
#include "../../../src/overlay002/ov002_core.h"
extern int Ov002_GetSlotAttack(int a, int b);
extern int Ov002_CountFaceUpMonstersOfType(int player, int attr);
extern int Ov002_TryAddSlotEffect(Ov002Effect *arg0, int arg1,
                               int arg2, u16 arg3, u16 arg4, u16 arg5);
int Ov002_ResolveApplyCalculatedMonsterEffects(Ov002Effect *self) {
    int i;
    for (i=0; i<5; i++) {
        if (Ov002_EffectStillFitsSlot(self, self->player, i)) {
            int value=0;
            switch (self->id) {
            case 0x1409:
                value=Ov002_GetSlotAttack(self->player,i)/5;
                if (value>=0xffff) value=0xffff;
                break;
            case 0x153d:
                value=*(u16 *)((char *)self+8);
                break;
            case 0x15ae:
                value=*(int *)((char *)&data_ov002_022d016c+0xce8);
                break;
            case 0x1882:
                value=Ov002_CountFaceUpMonstersOfType(self->player,11)*200;
                break;
            }
            Ov002_TryAddSlotEffect(self,self->player,i,self->id,2,(u16)value);
        }
    }
    return 0;
}


#include "adapter.h"

GX_TRIGGER(Ov002_ResolveApplyCalculatedMonsterEffects)
