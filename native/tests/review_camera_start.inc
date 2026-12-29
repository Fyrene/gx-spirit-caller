#undef NDEBUG
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "object_draw.h"
#include "script_camera.h"
#include "script_providers.h"
#include "frame_vram.h"
#include <nitro/g3.h>
#include <nitro/gx.h>
extern unsigned char host_io[8192];
extern void NNS_G3dInit(void);
extern void G3X_Init(void);
extern void G3X_SetFog(int,int,int,short);
typedef unsigned u32;
typedef unsigned short u16;
#define Memory_AllocForGroup(n,a,g) malloc(n)
/* EUR */
int main(void){
    static unsigned char expected[8192];
    unsigned command=0;
    for(int k=0;k<256;k++){
        int count=1+k%16;
        for(int pc=0;pc<2;pc++){
            memset(host_io,k,sizeof expected);
            memset(host_io+0x600,0,4);
            if(!pc){
                assert(eur_init(count));
                assert(gScriptCameraPool.count==count);
                for(unsigned j=0;j<count*sizeof(Entry);j++)assert(!((unsigned char *)gScriptCameraPool.entries)[j]);
                free(gScriptCameraPool.entries);
                memcpy(expected,host_io,sizeof expected);
            }else{
                assert(Script_InitCameraPool(count));
                for(unsigned i=0;i<sizeof expected;i++)if(host_io[i]!=expected[i]){
                    fprintf(stderr,"%d %x: %x %x\n",k,i,host_io[i],expected[i]);return 1;
                }
                for(int i=0;i<count;i++)assert(Script_CreateCamera(&command));
                assert(!Script_CreateCamera(&command));
                assert(Script_FreeCameraPool());
            }
        }
    }
    puts("256 geometry pairs");
}
