"""Native views of the first EUR duel step. Preserve the original C bodies."""
from pathlib import Path
import csv,re
from duel_readers import adapt
import duel_script_pool

main=Path('../src/main')
ov=Path('../src/overlay002')
out=Path('build')
from script_assets import once
def regs(s,expected):
    found=[]
    def convert(m):
        addr=int(m[0],16)-0x4000000
        found.append(addr)
        return '(host_io+0x%x)'%addr
    s=re.sub(r'0x0400[0-9a-fA-F]{4}',convert,s)
    if sorted(found)!=sorted(expected):raise ValueError(found)
    return 'extern unsigned char host_io[8192];\n'+s

with (out/'comparison/eur.tsv').open() as f:
    rows=list(csv.DictReader(f,delimiter='\t'))
aliases=''
for name in ('Screen_Reset','Layer_SetSpriteMapping','Text_LoadHalfWidthFonts','Text_SetLanguage','VBlank_SetCallback'):
    r,=[r for r in rows if r['module']=='main' and r['kind']=='function' and r['new']==name]
    if r['old']!='func_%08x'%int(r['addr'],16):raise ValueError(name)
    aliases+=f"#define {name} {r['old']}\n"
s=adapt((ov/'func_ov002_0229a19c.c').read_text())
s=once(s,'func_0208e2f4(u16 *','func_0208e2f4(volatile u16 *')
(out/'duel-init.c').write_text(aliases+regs(s,[0x304,0x50,0x1050,0x540,0,0,8,8,0x1000,0x1000,0x1000,0x1000,0x1000]))
(out/'duel-vblank.c').write_text(regs((ov/'func_ov002_0229a0a4.c').read_text(),[32,48,0x1020,0x1030]))

# Only re-export bound entry points after adapting the player layout.
s=(main/'ScriptPlayer_Update.c').read_text()
for name in ('ScriptPlayer_Update','ScriptPlayer_Draw','Script_Open','Script_Close','func_0202142c'):
    s,n=re.subn(r'^(int |void \*)'+name+r'\(',r'static \g<0>',s,flags=re.M)
    if n!=1:raise ValueError(name)
init=(main/'ScriptPlayer_Init.c').read_text()
init=once(init,'extern int  data_02194340[];','')
init=once(init,'int *p = data_02194340;', 'int *p = data_02194340.sizes;')
init=once(init,'Fill32(0, p, 0x30f4);','Fill32(0, &data_02194340, sizeof data_02194340);')
init=once(init,'p[i + 6]', 'p[i]')
init=once(init,'Script_InitShared(p[6])','Script_InitShared(p[0])')
import script_update
import script_assets
script_assets.generate(main,out)
(out/'script-camera.c').write_text(script_update.camera(main,once))
s=script_update.player(main,duel_script_pool.dispatcher(main,s,once),once)
(out/'duel-player.c').write_text(s+'\n'+init+'''
int duel_player_ready(void) {
    Player *p=&data_02194340;
    if(p->options[2]!=1 || p->sizes[3]!=112 || p->slots[7].entries[127].ptr) return 0;
    for(int i=0;i<7;i++) if(i!=3 && p->sizes[i]!=data_020c6878[i]) return 0;
    return 1;
}
''')

import object_update
object_update.generate(main,out,once)
import object_native
object_native.generate(main,out,once)
s='#include "script-model.h"\n'+(main/'Object3d_Init.c').read_text()
s=s.replace('* 0x284','* sizeof(Context)').replace('Task_PostLocked(n, 4','Task_PostLocked(n, _Alignof(Context)')
s=once(s,'extern S8 gObject3dState;', 'S8 gObject3dState;')
duel_script_pool.generate(main,out,once,s)
(out/'duel-object.c').write_text(s+'''
int duel_object_ready(void) {
    return gObject3dState.f_c==112 && gObject3dState.f6==64 && gObject3dState.f14!=0;
}
''')
import script_texture
s=script_texture.generate(main,out,once)
(out/'duel-textures.c').write_text(s+'''
int duel_texture_ready(void) {
    State *s=&data_0218cbc8;
    return s->mode==2 && s->size==0x18000 && s->capacity==0x20000 && s->middle==0x2c000 &&
        s->end==0x40000 && s->arg==0x3000 && s->flags==0x10000 && s->source==0 && s->length==s->size;
}
''')
s=(out/'card-readers.c').read_text()
s=once(s,'DuelCardTables *gCardData;', 'extern DuelCardTables *gCardData;')
s=once(s,'int data_0219a948[256];','extern int data_0219a948[256];')
(out/'duel-readers.c').write_text(s)
# The original dispatcher reads index 0 during initialisation. Bind only
# this verified prefix. The host refuses to dispatch an unbound index.
steps=(out/'duel-steps.c').read_text()
if not re.search(r'data_ov002_022cba04\[\]\)\(void\)=\{func_ov002_0229a19c,func_ov002_0229a7e8,func_ov002_0229a98c,',steps):
    raise ValueError('duel step order')
s=(ov/'func_ov002_0229ad88.c').read_text()
s=once(s,'extern StepFn data_ov002_022cba04[];', '''extern int func_ov002_0229a19c(void);
extern int func_ov002_0229a7e8(void);
static StepFn data_ov002_022cba04[]={func_ov002_0229a19c,func_ov002_0229a7e8};''')
s=once(s,'int func_ov002_0229ad88(void)', 'static int func_ov002_0229ad88(void)')
(out/'duel-start.c').write_text(s+'''
int duel_records_load(const char *);
static int partial;
int duel_boot_index(void) { return data_ov002_022d0f2c.index; }
int duel_next(void) {
    if (partial || duel_boot_index()!=1) return -1;
    partial=1;
    if (func_ov002_0229ad88()!=0) return -1;
    return duel_boot_index()==2 ? 1 : 0;
}
int duel_start(void) {
    if (data_ov002_022d0f2c.index!=0) return -1;
    if (!duel_records_load("duel-records.bin")) return -1;
    if (func_ov002_0229ad88()!=0) return -1;
    return data_ov002_022d0f2c.index;
}
''')
s=(main/'Object3d_UpdateFade.c').read_text()
s=once(s,'#include <nitro/types.h>', '#include <nitro/types.h>\nextern unsigned char host_io[8192];')
s=once(s,'(volatile unsigned short *)0x4000050','(volatile unsigned short *)(host_io+0x50)')
s=once(s,'fx32 a, fx32 brightness','int a, int brightness')
for name,expr in (('_fflt','(float)(x)'),('_fdiv','((a)/(b))'),('_fmul','((a)*(b))'),('_ffix','(int)(x)')):
    s=once(s,'void Object3d_UpdateFade(void) {', '#define '+name+('(a,b)' if name in ('_fdiv','_fmul') else '(x)')+' '+expr+'\nvoid Object3d_UpdateFade(void) {')
(out/'duel-fade.c').write_text(s)
import duel_graphics
duel_graphics.generate(once,regs)
duel_script_pool.lights(main,out,once)
import duel_camera
duel_camera.generate(main,out,once)
import duel_gx
duel_gx.generate(main,out,once)
import script_layout
script_layout.generate(main,out,once)
import script_motion
motion=script_motion.generate(main,out,once)
import duel_script_display
duel_script_display.generate(main,ov,out,once,regs,motion)

import duel_step_one
duel_step_one.generate(main,ov,out,once,regs)
import duel_hud
duel_hud.generate(ov,out,once,regs)

import object_scene
object_scene.generate(main,out,once)

# The offline command queue must run before calling the current step.
# Base the callable prefix on the same independently checked EUR table
# as the COFF survey. Never treat an unavailable step as the terminator.
order=re.search(r'data_ov002_022ca988\[\]\)\(void\)=\{([^}]+)\}',steps)
if not order or order[1].split(',')!=['func_ov002_021aeaf8','func_ov002_021b0930','func_ov002_021b05d0','0']:
    raise ValueError('EUR duel dispatch order')
import turn_views
turn_views.generate(ov,out,once,steps)
core=(ov/'func_ov002_021b0a30.c').read_text()
core=once(core,'extern Fn data_ov002_022ca988[];',
    (ov/'ov002_021aeaf8.c').read_text()+'\nextern int func_ov002_021b0930(void);\nstatic Fn const data_ov002_022ca988[]={'+','.join(order[1].split(',')[:2])+'};')
core=once(core,'int func_ov002_021b0a30(void) {','''int func_ov002_021b0a30(void) {
    if((unsigned)data_ov002_022cf16c.duelStep>=2) {
        fprintf(stderr,"Unbound duel core step %d\\n",data_ov002_022cf16c.duelStep);
        abort();
    }''')
core=once(core,'if (func_ov002_021b15ec() == 0) return 1;', 'fputs("Unbound linked duel core",stderr); abort();')
(out/'duel-core.c').write_text('#include <stdio.h>\n#include <stdlib.h>\n#include <stddef.h>\n'+core+'''
int duel_core_step(void) {
    _Static_assert(offsetof(__typeof__(data_ov002_022cf16c),duelStep)==0x1d18 &&
                   offsetof(__typeof__(data_ov002_022cf16c),stepState)==0x1d20,"duel step members");
    return data_ov002_022cf16c.duelStep;
}
''')
