"""Shared native camera records. Both callbacks widen, all earlier fields stay put."""
def generate(main,out,once):
    storage=(main/'data/data_0218fd10.c').read_text()
    storage=once(storage,'int   fac;', 'void (*fac)(struct El02010f84 *);')
    storage=once(storage,'int   fb0;', 'int (*fb0)(struct El02010f84 *);')
    init=(main/'func_02010f84.c').read_text()
    init=init[init.index('void *func_02010f84('):]
    init=once(init,'struct Record0f84 *rec;', 'Camera *rec;')
    init=once(init,'func_020110c4(rec);','func_020110c4(rec->_blk00);')
    init=once(init,'func_020110c4((char *)rec + 0x30);','func_020110c4(rec->_blk30);')
    for field in ('94','96','98','9a'):
        init=once(init,'rec->f'+field,'rec->h'+field)
    init=once(init,'(int)func_02010eb8','func_02010eb8')
    get=(main/'func_02011098.c').read_text()
    get=get[get.index('void *func_02011098('):]
    get=once(get,'data_0218fd10 + i * 0xb8','&data_0218fd10[i]')
    project=(main/'func_02010eb8.c').read_text()
    project=project[project.index('extern void G3i_OrthoW_'):]
    project=once(project,'extern void func_02011178(Obj *self, int *m2);','extern void func_02011178(void *,void *);')
    project=once(project,'int func_02010eb8(Obj *self)', 'int func_02010eb8(Camera *self)')
    project=project.replace('self->onInit','self->fac').replace('self->mtx2','self->_blk30').replace('self->m[','self->_blk00[')
    header='''#include "camera_ports.h"
#include <string.h>
extern void func_020110c4(int *);
'''
    view='''
typedef struct El02010f84 Camera;
_Static_assert(offsetof(Camera,_blk30)==48 && offsetof(Camera,fa8)==0xa8 &&
    offsetof(Camera,fac)==0xb0 && offsetof(Camera,fb0)==0xb8 &&
    offsetof(Camera,fb4)==0xc0 && sizeof(Camera)==0xc8,"camera callback layout");
'''
    (out/'duel-camera.c').write_text(header+storage+view+project+init+get+'''
int duel_camera_check(void) {
    Camera *a=func_02010f84(0,0),*b=func_02010f84(1,1);
    if (a!=func_02011098(0) || b!=func_02011098(1) || a==b ||
        func_02011098(2) || func_02010f84(1,-1) || a->fb0 || b->fb0!=func_02010eb8 ||
        a->f68!=0x8fb2 || b->f68!=0xa000 || !b->fb4 || a->fb4) return 0;
    Camera saved=*a;
    if (!b->fb0(b) || memcmp(a,&saved,sizeof saved) ||
        memcmp(b->_blk00,b->_blk30,sizeof b->_blk00)) return 0;
    const int *projection=camera_projection();
    for (unsigned i=0;i<12;i++)
        if (b->_blk00[i]!=projection[(i/3)*4+i%3]) return 0;
    return projection[15]==0x400000;
}
''')
