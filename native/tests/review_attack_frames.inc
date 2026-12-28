#undef NDEBUG
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include "states.h"
/* SOURCES */
Entry rows[18];
int data_ov002_022ccbdc;
int16_t data_ov002_022ccbe0[5],data_ov002_022ccbe6[5],data_ov002_022ccbec[5],
    data_ov002_022ccbf2[5],data_ov002_022ccbf8[5],data_ov002_022ccc00[5],
    data_ov002_022ccc08[5],data_ov002_022ccc12[5];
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
            assert(eur_hit(&a,p,frame)==func_ov002_022b9544(&b,p,frame));
            n++;
        }
    }
    printf("%d attack frame pairs\n",n);
}
