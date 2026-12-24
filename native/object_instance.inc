#include <string.h>
extern int func_02010b08(void);
extern void duel_observe_gx(void);
extern int duel_finish_gx(const void *,unsigned);
int duel_check_object(Result *model) {
    Context *o=func_0200eea8(model);
    if(!o || !o->on || o->self!=o || !o->draw || !o->release || !o->active ||
       memcmp(model,&o->model,sizeof *model)) return 0;
    Task_InvokeLocked(model);
    while(o->active) if(!func_02010b08()) return 0;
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
    extern int func_0200f01c(Context *);
    extern void Object3d_Update(void);
    if(!func_0200f01c(o)) return 0;
    for(int i=1;i<=3;i++) {
        Object3d_Update();
        if(o->on!=(i<3)) return 0;
    }
    return Object3d_FindFree()==o;
}
