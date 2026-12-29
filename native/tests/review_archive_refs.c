#include "model_instance.h"
#include "resources.h"
#include <stdio.h>
#include <string.h>
#define CHECK(x) do { if(!(x)) {fprintf(stderr,"cancel:%d %s\n",__LINE__,#x);return 1;} } while(0)
int check_archive_refs(int baseline)
{
    CHECK(!Object3d_FreeResources(NULL));
    for(unsigned n=0;n<64;n++){
        Context o={0};
        void **fields[]={&o.archive,&o.pose_archive,&o.texture_archive};
        unsigned char *owners[3];
        for(unsigned j=0;j<3;j++){
            owners[j]=Memory_AllocForGroup(17+j,4,0);
            memset(owners[j],17+j,17+j);
        }
        int used=duel_live_bytes(0);
        for(unsigned j=0;j<3;j++){
            unsigned i=(n>>(2*j))&3;
            if(i<3)duel_retain(*fields[j]=owners[i]);
        }
        CHECK(Object3d_FreeResources(&o)==1 && duel_live_bytes(0)==used);
        for(unsigned j=0;j<3;j++){
            CHECK(duel_block_length(owners[j])>=17+j && owners[j][16+j]==17+j);
            Memory_FreeBlock(owners[j]);
        }
        CHECK(duel_live_bytes(0)==baseline);
    }
    return 0;
}
