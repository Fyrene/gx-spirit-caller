#include "camera_math.h"
#include <stdint.h>

/* Independent integer quotient and rounding at the two EUR binary points. */
static int rounded32(int64_t v) { return (int)((v+2147483648LL)>>32); }
static int64_t reciprocal(int span,int scale){
    return ((1LL<<44)/span)*scale/4096;
}
static int projection_cases(int kind){
    int mismatches=0;
    for(int k=0;k<32;k++){
        int a=2048+k*17,b=3547-k*9,c=5461+k*25,d=256+k*13,e=0x800000-k*100,f=0;
        int scale=k%3==0?4096:k%3==1?2048:6144;
        int ref[16]={0};
        if(kind){
            int cot=(int)((((int64_t)b<<32)/a+524288)>>20)*scale/4096;
            int64_t q=reciprocal(d-e,scale);
            ref[0]=(int)((((int64_t)cot<<32)/c+524288)>>20);
            ref[5]=cot;
            ref[10]=rounded32(q*(d+e));
            ref[11]=-scale;
            ref[14]=rounded32(q*((2LL*d*e+2048)>>12));
        }else{
            a=-0x70000+k*97;b=0x70000;c=-0x80000;d=0x80000-k*11;e=-0x400000;f=0x400000;
            if(k==1){a=c=0;b=0xc0000;d=0x100000;}
            if(k<2) scale=0x400000;
            int64_t x=reciprocal(d-c,scale),y=reciprocal(a-b,scale),z=reciprocal(e-f,scale);
            ref[0]=rounded32(x*8192);
            ref[5]=rounded32(y*8192);
            ref[10]=rounded32(z*8192);
            ref[12]=rounded32(-x*(d+c));
            ref[13]=rounded32(-y*(a+b));
            ref[14]=rounded32(z*(e+f));
            ref[15]=scale;
        }
        for(int mode=0;mode<4;mode++){
            int old[16],dst[18],load=mode&1;
            for(int i=0;i<16;i++) old[i]=i+101;
            for(int i=0;i<18;i++) dst[i]=-1;
            camera_load(0,old,16);
            memset(host_io+0x440,0,4);
            host_io[0x440]=3;
            int *out=mode&2?dst+1:NULL;
            if(kind) G3i_PerspectiveW_(a,b,c,d,e,scale,load,out);
            else G3i_OrthoW_(a,b,c,d,e,f,scale,load,out);
            CHECK(dst[0]==-1 && dst[17]==-1 && (!out || !memcmp(out,ref,64)));
            CHECK(!memcmp(camera_projection(),load?ref:old,64));
            mismatches+=host_io[0x440]!=(load?0:3);
        }
    }
    printf("%s: %d stale mode reads out of 128\n",kind?"perspective":"ortho",mismatches);
    return mismatches;
}
static int look_cases(void){
    int mismatches=0;
    for(int axis=0;axis<3;axis++) for(int sign=-1;sign<=1;sign+=2)
    for(int mode=0;mode<4;mode++){
        int xyz[3]={5*4096,-2*4096,7*4096},up[3]={0},old[12]={19},ref[12]={0};
        int side=(axis+1)%3,vertical=(axis+2)%3;
        up[vertical]=4096;
        ref[3*axis+2]=ref[3*side]=sign*4096;
        ref[3*vertical+1]=4096;
        ref[9]=-xyz[side]*sign;
        ref[10]=-xyz[vertical];
        ref[11]=-xyz[axis]*sign;
        struct Vec eye={xyz[0],xyz[1],xyz[2]},u={up[0],up[1],up[2]};
        xyz[axis]-=4096*sign;
        struct Vec target={xyz[0],xyz[1],xyz[2]};
        int dst[14]={0},*out=mode&2?dst+1:NULL;
        camera_load(2,old,12);
        memset(host_io+0x440,0,4);
        G3i_LookAt_(&eye,&u,&target,mode&1,out);
        CHECK(!dst[0] && !dst[13] && (!out || !memcmp(out,ref,48)));
        CHECK(!memcmp(camera_view(),mode&1?ref:old,48));
        CHECK(!memcmp(camera_vectors(),mode&1?ref:old,36));
        mismatches+=host_io[0x440]!=(mode&1?2:0);
    }
    printf("look-at: %d stale mode reads out of 24\n",mismatches);
    return mismatches;
}
