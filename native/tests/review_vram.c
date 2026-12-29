/* Compare the five physical texture slots against the complete EUR reset.
 * Rename only linkage and the private Slot type in this test translation unit. */
#include "frame_vram.h"
#include <stddef.h>
#include <stdio.h>
#include <string.h>
#define Slot EurSlot
#define gGfdFrmTexVramRegions eur_slots
#define NNS_GfdResetFrmTexVramState eur_reset
#include "../../src/main/NNS_GfdResetFrmTexVramState.legacy_sp3.c"
#undef NNS_GfdResetFrmTexVramState
#undef gGfdFrmTexVramRegions
#undef Slot
EurSlot eur_slots[5];
unsigned short gGfdTexVramSlotCount;
_Static_assert(sizeof eur_slots==sizeof gGfdFrmTexVramRegions &&
    offsetof(Slot,start)==0 && offsetof(Slot,end)==4 &&
    offsetof(Slot,enabled)==8 && offsetof(Slot,halfSize)==12 &&
    offsetof(Slot,kind)==16 && offsetof(Slot,offset)==20,"EUR texture slots");
int check_gfd(void);
int check_frame_vram(void);
int main(void){
    if(check_gfd() || check_frame_vram()) return 1;
    for(unsigned n=0;n<65536;n++){
        NNS_GfdInitFrmTexVramManager(n,0);
        gGfdTexVramSlotCount=(unsigned short)n;
        for(unsigned bits=0;bits<32;bits++){
            for(int i=0;i<5;i++){
                eur_slots[i]=(EurSlot){i+11,i+21,i+31,(bits>>i)&1,i+41,i+51};
            }
            memcpy(gGfdFrmTexVramRegions,eur_slots,sizeof eur_slots);
            eur_reset();
            NNS_GfdResetFrmTexVramState();
            if(memcmp(gGfdFrmTexVramRegions,eur_slots,sizeof eur_slots)){
                fprintf(stderr,"VRAM reset count %u half mask %u\n",n,bits);
                return 1;
            }
        }
    }
    puts("VRAM: 2097152 EUR resets of five slots plus allocator checks");
    return 0;
}
