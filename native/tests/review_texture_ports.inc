#include <stddef.h>
extern void Object3d_SetTextureParameters(Context *,Dst_0200b250 *,ModelMaterial *,int,unsigned);
_Static_assert(offsetof(ModelMaterial,b49)==0x49 && offsetof(ModelMaterial,b4a)==0x4a,
               "material wrapping fields");
static unsigned reg32(unsigned at){
    unsigned word;
    memcpy(&word,host_io+at,4);
    return word;
}
static int texture_ports(void){
    Context o={0};
    ModelMaterial entry={0};
    Dst_0200b250 texture={0};
    memset(host_io+0x488,0x55,4);
    memset(host_io+0x4a4,0x55,12);
    Object3d_SetTextureParameters(NULL,NULL,NULL,3,7);
    CHECK(reg32(0x4a8)==0x55555555u);
    Object3d_SetTextureParameters(&o,NULL,NULL,3,7);
    CHECK(!reg32(0x4a8) && reg32(0x488)==0x55555555u);
    int count=0;
    for(unsigned w=0;w<8;w++) for(unsigned h=0;h<8;h++)
    for(unsigned u=0;u<3;u++) for(unsigned v=0;v<3;v++)
    for(unsigned kind=0;kind<8;kind++) for(unsigned mode=0;mode<4;mode++)
    for(unsigned mask=0;mask<4;mask++){
        unsigned address=(count*13u)&0x7ffff;
        o.flags=mask&1?1024:0;
        entry.b49=u;
        entry.b4a=v;
        texture.a=kind;
        texture.h4=8<<w;
        texture.h6=8<<h;
        texture.w1c=mask&2;
        memset(host_io+0x488,0x55,4);
        Object3d_SetTextureParameters(&o,&texture,&entry,mode,address);
        unsigned expected=(address/8)|(w<<20)|(h<<23)|(kind<<26)|(mode<<30);
        if(u) expected|=1u<<16;
        if(v) expected|=1u<<17;
        if(u==2) expected|=1u<<18;
        if(v==2) expected|=1u<<19;
        if(mask!=2) expected|=1u<<29;
        CHECK(reg32(0x4a8)==expected);
        CHECK(reg32(0x488)==(mode<2?0x55555555u:(64u<<w)|(64u<<(16+h))));
        CHECK(reg32(0x4a4)==0x55555555u && reg32(0x4ac)==0x55555555u);
        count++;
    }
    printf("%d texture register combinations\n",count);
    return 0;
}
