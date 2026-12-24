#include "game/ov000_story.h"
#include <nnsys/g2d_load.h>

extern unsigned char extended_obj[2][8192],host_palette[2048];
extern void NNS_G2dSetImagePaletteLocation(int *,int,int);
Portrait gOv000_Portraits[PORTRAITS];
void SpriteFile_SendPalette(PaletteData *data,int offset,int engine,void *proxy,int bytes) {
    int location[5];
    if (!data || !data->colours || !proxy || engine<1 || engine>2 ||
        bytes<0 || (unsigned)bytes>data->size || offset<0 ||
        offset>(data->extended ? 8192 : 512)-bytes) __builtin_abort();
    unsigned char *dst=data->extended ? extended_obj[engine-1] :
        host_palette+(engine-1)*1024+512;
    __builtin_memcpy(dst+offset,data->colours,bytes);
    __builtin_memcpy(location,proxy,sizeof location);
    location[0]=data->format;
    location[1]=data->extended;
    NNS_G2dSetImagePaletteLocation(location,engine,offset);
    __builtin_memcpy(proxy,location,sizeof location);
}
#include "../src/overlay000/Ov000_SendPortraitColours.c"
#include "../src/overlay000/Ov000_SendPortraits.c"
