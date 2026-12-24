"""Map only the verified SDK register accesses of the script scene."""
import re

def generate(main,out,once):
    def registers(name,allowed):
        s=(main/(name+'.c')).read_text()
        found=set()
        def replace(m):
            offset=int(m[0],16)-0x4000000
            found.add(offset)
            return '(host_io+%#x)'%offset
        s=re.sub(r'0x0?400[0-9a-fA-F]{4}\b',replace,s)
        if found!=set(allowed):raise ValueError((name,found))
        return 'extern unsigned char host_io[8192];\n'+s
    for name,offsets in [
        ('G3X_GetMtxStackLevelPJ.legacy',[0x600]),
        ('G3X_GetMtxStackLevelPV.legacy',[0x600]),
        ('func_0208e700.legacy',[0x600,0x440,0x454,0x448]),
        ('func_0208e890.legacy',[0x600,0x60,0x4a4,0x4a8,0x4ac]),
        ('G3X_ClearFifo.legacy',[0x400,0x600]),
        ('G3X_Init.legacy',[0x504,0x600,0x60,0x10,0x350,0x354,0x356,0x358,0x35c,8,0x4a4,0x4a8,0x4ac]),
        ('G3X_InitTable.legacy',[0x330,0x360,0x4d0]),
        ('G3X_SetFog.legacy',[0x35c,0x60]),
        ('NNS_G3dInit.legacy_sp3',[0x600]),
        ('func_0208e4d0',[0x610]),
        ('func_0202a998',[0x6c,0x106c,0,0x1000,0x1048])]:
        s=registers(name,offsets)
        if name=='func_0202a998':
            s=s.replace('GXx_SetMasterBrightness_((unsigned int *)','GXx_SetMasterBrightness_((unsigned short *)')
        (out/('gx-'+name.split('.')[0]+'.c')).write_text(s)
    scene=(out/'camera_scene.c').read_text()
    scene=once(scene,'char pad[0x68];','char pad[0x90];')
    (out/'gx-camera.c').write_text(scene)
    light=registers('func_020242d4',[0x4c8,0x4cc])
    (out/'gx-lights.c').write_text(once(light,'char pad0[0x68];','char pad0[0x90];'))
    s=registers('func_02023274',[0x1000,0x540,0,0x6c,8,0x60,0x580])
    # Use the existing host heap token, distinct from the pending overlay.
    s=once(s,'extern Manager data_02104f1c;', '''#undef data_02104f1c
extern Manager data_02104f1c;
extern void scene_init_allocator(void *,int,int);
''')
    s=once(s,'NNS_FndInitAllocatorForExpHeap(&object,','scene_init_allocator(&object,')
    s=once(s,'void *vtable; int a, b, state;', 'const void *functions; int heap, alignment, reserved;')
    runner=(main/'func_0202359c.c').read_text()
    view=runner[runner.index('typedef struct { int x,y,z;'):runner.index('struct F02023f4c')]
    import script_layout
    view=once(view,'u32 *pc; int timer; char pad[0x60];',script_layout.prefix())
    s=once(s,'typedef struct { int active; char rest[0xcc]; } Entry;',view+'''
#include <stddef.h>
typedef Obj Entry;
_Static_assert(offsetof(Entry,a)==0x90 && offsetof(Entry,c8)==0xf0 &&
    sizeof(Entry)==0xf8,"camera command view");''')
    s=once(s,'Task_PostLocked(size, 4, 0)','Task_PostLocked(size, _Alignof(Entry), 0)')
    s=once(s,'Entry *func_020234f8(int value)','Entry *func_020234f8(u32 *value)')
    s=s.replace('].active','].pc').replace('slot->active','slot->pc')
    s=once(s,'int func_02023478(void)','static int func_02023478(void)')
    (out/'duel-view-pool.c').write_text(s)
    # The PC precedes the entire saved prefix. Remap the four consumers
    # together, including the unaligned byte flag at the end of each state.
    for name,offsets in [('02023d88',None),('02023eb8',[0]),('02023f28',[8]),('02023f4c',None)]:
        src='func_'+name
        s=registers(src,offsets) if offsets else (main/(src+'.c')).read_text()
        s=s.replace('pad0[0xce]','pad0[0xf6]').replace('pad[0xca]','pad[0xf2]')
        if name=='02023d88':
            # The ARM disassembly uses a partial final Slot. Clearing the
            # synthetic three-Slot view would overwrite the next object's PC.
            a=s.index('typedef struct { unsigned int w')
            b=s.index('} Obj;',a)+len('} Obj;')
            s=s[:a]+'''#include <stddef.h>
#include <string.h>
typedef unsigned short u16;
'''+view+'''
_Static_assert(sizeof(Obj)==248 && offsetof(Obj,sa.id)==204 &&
    sizeof(State)==16,"camera reset");
'''+s[b:]
            s=once(s,'Prefix saved = o->prefix;', 'unsigned char saved[offsetof(Obj,a)]; memcpy(saved,o,sizeof saved);')
            s=once(s,'Fill32(0, o, 0xd0);','Fill32(0, o, sizeof *o);')
            s=once(s,'o->prefix = saved;', 'memcpy(o,saved,sizeof saved);')
            s=once(s,'o + 0xa7','o + offsetof(Obj,sa.mode) + 1')
            s=once(s,'o->s[i].h0', '((State *[]){&o->sa,&o->sb,&o->sc})[i]->id')
        if name=='02023f28':s=once(s,'p + 0xc8','p + 0xf0')
        (out/('gx-'+src+'.c')).write_text(s)
    s=(main/'func_0202a1cc.c').read_text()
    s=once(s,'Entry *func_0202a27c(int value)','static Entry *func_0202a27c(int value)')
    (out/'duel-extra-pool.c').write_text(s)
