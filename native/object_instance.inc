#include <string.h>
extern int TextureVram_ProcessUpload(void);
extern void duel_observe_gx(void);
extern int duel_finish_gx(const void *,unsigned);
int duel_check_object(Result *model) {
    Context *o=Object3d_Create(model);
    if(!o || !o->on || o->self!=o || !o->draw || !o->release || !o->active ||
       memcmp(model,&o->model,sizeof *model)) return 0;
    Memory_FreeBlock(model);
    while(o->active) if(!TextureVram_ProcessUpload()) return 0;
    if(o->refs || o->sx!=4096 || o->sy!=4096 || o->sz!=4096) return 0;
    const unsigned char *node=o->model.f08;
    short start;
    memcpy(&start,node+0x46,2);
    const unsigned char *indices=o->model.f14;
    const E8 *lists=o->model.f04;
    if(start<0 || !node[0x43]) return 0;
    const E8 *first=lists+indices[start+1];
    duel_observe_gx();
    o->draw(o,0);
    if(!duel_finish_gx(first->v,first->hi)) return 0;
    extern int Object3d_SetModelReleaseFlags(Context *);
    extern void Object3d_Update(void);
    if(!Object3d_SetModelReleaseFlags(o)) return 0;
    for(int i=1;i<=3;i++) {
        Object3d_Update();
        if(o->on!=(i<3)) return 0;
    }
    return Object3d_FindFree()==o;
}
