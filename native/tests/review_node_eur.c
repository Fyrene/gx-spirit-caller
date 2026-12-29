/* Compile the original static tree visitor in a separate translation unit.
 * Only its RAM output branch runs. Sample the animated poses with the EUR
 * sampler before traversal to keep the SDK addresses out of the test. */
#include <stddef.h>
#include <string.h>
#define Object3d_TransformNodes eur_visit
#define Object3d_ShiftMatrixBasis eur_shift
#include "../../src/main/Object3d_TransformNodes.c"
#define Object3d_SampleNodeTransform eur_sample
#include "../../src/main/Object3d_SampleNodeTransform.c"
Mtx gObject3dNodeMatrices[128],gObject3dNodeVectorMatrices[128],gObject3dSavedPositionMatrices[128],gObject3d_IncomingNodeMatrices[128];
Mtx gObject3dScratchMatrix;
_Static_assert(sizeof(Node)==104 && offsetof(Node,sx)==72 && offsetof(Output,d)==92,"EUR pose");
_Static_assert(sizeof(Track)==56,"EUR pose table");

void eur_shift(int *p,int n){
    if(n>0) for(int j=0;j<9;j++) p[j]=(int)((unsigned)p[j]<<n);
}
void reference_nodes(void *src,int *indices,void *out,int shift,int *a,int *b,int frame,
                     int *scale,int *rotation,int *translation,void *tracks){
    Node nodes[5];
    Track channels[5];
    memcpy(nodes,src,sizeof nodes);
    memcpy(channels,tracks,sizeof channels);
    Data data={.t0=scale,.t1=rotation,.t2=translation,.tracks=channels};
    Object obj={.data=&data};
    for(int i=0;frame>=0 && i<5;i++){
        Output v={0};
        eur_sample(&obj,i,frame,&v);
        memcpy((char *)&nodes[i]+72,(char *)&v+72,32);
    }
    Mtx pos,dir,dest[10];
    memcpy(pos.m,a,48);
    memcpy(dir.m,b,48);
    memset(dest,0x55,sizeof dest);
    Obj tree={.nodes=nodes,.indices=indices,.matrices=dest,.count=5,.shift=shift};
    eur_visit(&tree,0,&pos,&dir);
    memcpy(out,dest,sizeof dest);
}
