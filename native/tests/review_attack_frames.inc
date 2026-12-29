#undef NDEBUG
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include "states.h"
/* SOURCES */
Entry rows[18];
int gOv002_AttackSoundTicksAtStart;
int16_t gOv002_AttackSoundTicksAt0And9[5],gOv002_AttackSoundTicksAt0And6[5],gOv002_AttackSoundTicksAt0And16[5],
    gOv002_AttackSoundTicksAt0And10[5],gOv002_AttackSoundTicksAt0And16And32[5],gOv002_AttackSoundTicksAt0And9And17[5],
    gOv002_AttackSoundTicksAt0And7And16And24[5],gOv002_AttackSoundTicksAt0And13And26And39[5];
int main(void){
    /* DATA */
    assert(pc_load_attacks(raw,sizeof raw));
    Obj a={0};
    BoardMessage b={0};
    int n=0;
    for(int p=0;p<2;p++)
    for(int i=0;i<=18;i++)
    for(int level=0;level<3;level++){
        a.keys[p]=b.attackEffect[p]=i==18?0x7fff:rows[i].key;
        a.sel[p]=b.strength[p]=level;
        for(int frame=-1;frame<=32768;frame++){
            assert(eur_hit(&a,p,frame)==Ov002_IsBattleSoundTick(&b,p,frame));
            n++;
        }
    }
    printf("%d attack frame pairs\n",n);
}
