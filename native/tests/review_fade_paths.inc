#undef NDEBUG
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "script_sprite.h"
typedef unsigned short u16;
typedef struct {void *data;} Palette;
static u16 colorset[256],buffer[256];
static char gScriptCardPictureDir[]="/card24/";
static PcScriptSprite *active;
typedef struct {int n,ev[16][4];} Log;
static Log calls;
static void mark(int a,int b,int c,int d){
    int row[]={a,b,c,d};
    assert(calls.n<16);
    memcpy(calls.ev[calls.n++],row,sizeof row);
}
static void *Memory_AllocForGroup(int size,int align,int flags){
    mark(1,size,align,flags);return buffer;
}
static void Memory_FreeBlock(void *p){assert(p==buffer || p==colorset);mark(2,p==buffer,0,0);}
static int String_Find(const char *p,const char *q){return strstr(p,q)?0:-1;}
static void *Card_LoadSmallPicture(int id){assert(!id);mark(3,id,0,0);return colorset;}
static void *File_Load(const char *s,int a,int b){mark(4,*s,a,b);return colorset;}
static void *GraphicsFile_GetPalette(void *p){return p;}
static void Fill32(int v,void *dst,int n){memset(dst,v,n);}
static void Copy32(void *src,void *dst,int n){memcpy(dst,src,n);}
void pc_read_palette(u16 *dst,unsigned n,const unsigned char *src){memcpy(dst,src,n);}
PcSpriteData pc_sprite_colors(const char *s){
    mark(5,*s,0,0);return (PcSpriteData){colorset,(unsigned char *)colorset,sizeof colorset};
}
static void *SpriteFile_LoadPalette(Palette **out,const char *s){
    static Palette pal={colorset};*out=&pal;mark(5,*s,0,0);return colorset;
}
int LoadQueue_CancelParts(Query *q){
    assert(q->id==active);mark(6,q->type,q->mode,active->busy);return 1;
}
int Script_StepSpritePalette(PcScriptSprite *o){
    mark(7,o->value,o->counter,o->duration);return 1;
}
/* SOURCE */
static int pairs;
static void run(PcScriptSprite *o,int v,int d){
    u16 saved[256],after[256];
    memcpy(saved,buffer,sizeof saved);
    PcScriptSprite ref=*o;
    active=&ref;calls=(Log){0};
    int a=eur(&ref,v,d);
    Log expected=calls;
    memcpy(after,buffer,sizeof after);memcpy(buffer,saved,sizeof saved);
    active=o;calls=(Log){0};
    assert(a==Script_SetSpritePaletteTransition(o,v,d));
    assert(!memcmp(&expected,&calls,sizeof calls) && !memcmp(buffer,after,sizeof after));
    assert(!memcmp(&ref,o,sizeof ref));pairs++;
}
int main(void){
    for(int i=0;i<256;i++)colorset[i]=(i*95)^0x1234;
    for(int kind=0;kind<3;kind++)for(int x=0;x<256;x++){
        PcScriptSprite o={.single=kind!=0,.busy=x&1,.screen=(x>>1)&1,
            .image={.name=kind==1?"/card24/0000.5bg":"cursor",.mode=(x>>2)&1},
            .set={.colors="palette",.mode=(x>>2)&1}};
        run(&o,x,x&8?0:30);run(&o,65525,30);run(&o,65528,0);
        run(&o,x,-1);run(&o,10,60);run(&o,0,-1);
    }
    printf("paired sprite fades %d\n",pairs);
}
