#undef NDEBUG
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "card.h"
#include "resources.h"
#include "model_loader.h"
#include "object_draw.h"
static const char *const records[][7]={/* RECORDS */};
int main(int argc,char **argv){
    assert(argc==2 && card_open_eur(argv[1]));
    _Static_assert(sizeof(ModelMaterial)==88 && offsetof(ModelMaterial,palette)==71 &&
                   offsetof(ModelMaterial,texture)==72,"YIMD offsets");
    int missing=0,incomplete=0,loaded=0,plain=0;
    for(unsigned i=0;i<sizeof records/sizeof records[0];i++){
        const char *const *row=records[i];
        void *block=duel_try_load(row[0],4,0);
        if(!block){
            assert(!strncmp(row[0],"/effect/card0",13));missing++;continue;
        }
        loaded++;
        int untextured=0;
        for(int j=1;j<=6;j++){
            if(!*row[j])continue;
            char path[64];size_t n;
            assert((unsigned)snprintf(path,sizeof path,"ARC:/%s",row[j])<32);
            unsigned char *p=duel_arc_member(block,duel_block_length(block),path,&n);
            if(!p){
                assert(!strcmp(row[0],"/effect/e0009_back.narc.LZ") && (j==2 || j==3));
                incomplete++;continue;
            }
            if(j==1){
                assert(n>=40 && !memcmp(p,"YIMD",4));
                unsigned count,off;
                memcpy(&count,p+32,4);memcpy(&off,p+36,4);
                assert(off<=n && count<=(n-off)/88);
                for(unsigned k=0;k<count;k++){
                    ModelMaterial material;memcpy(&material,p+off+k*88,88);
                    if(material.texture<0){
                        assert(material.palette<0);
                        untextured++;plain++;
                    }
                }
            }
            if(j==5)assert(!untextured);
        }
        duel_free(block);
    }
    assert(missing==3 && incomplete==2 && plain>0);
    printf("%d loaded descriptors, %d plain materials, %d missing archives, %d missing entries\n",
        loaded,plain,missing,incomplete);
}
