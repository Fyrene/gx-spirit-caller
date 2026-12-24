"""Rebase overlay views without changing the control flow of the original units."""
from pathlib import Path
import re, sys
island = sys.argv[1:]==["--island"]
def source(area,code):
    return next(Path("../src/"+area).glob("*_"+code+".c")).read_text()
def emit(name,s,missing=()):
    if island and name=='0201c6a0':
        missing=[x for x in missing if x not in ('020196b0','0201bfb4')]
        s=s.replace('func_020196b0(', 'Duelist_IsValid(')
        s=s.replace('extern int func_02018a2c();','extern int func_02018a2c(void *);')
        s=s.replace('saved = func_02018a2c();','saved = func_02018a2c(s);')
    elif island and name=='020186c8':
        missing=[x for x in missing if x not in ('02013b4c','02013c64')]
    elif island and name=='ov011_021cffe4':
        missing=[x for x in missing if x!='ov011_021cfaf8']
        if s.count('func_ov011_021cfaf8(')!=3: raise ValueError('arrival')
        s=s.replace('func_ov011_021cfaf8(','native_set_phase(')
    elif island and name=='ov011_021d0938':
        missing=[]
        for code,provider in [('020139fc','SysWork_AddTime'),
                              ('ov011_021cefb4','native_place_at_dorm'),
                              ('ov011_021cd6e0','Ov011_GetAreaDistance'),
                              ('ov011_021cc7a0','Ov011_GetWalkingTime')]:
            if s.count('func_'+code+'(')!=2: raise ValueError(code)
            s=s.replace('func_'+code+'(',provider+'(')
    elif island:
        if name!='ov011_021cfbcc': return
        missing=['ov011_021cc7f8']
        s=s.replace('extern void func_ov011_021ce324();',
                    'extern void native_open_view(int);')
        s=s.replace('func_ov011_021ce324(', 'native_open_view(')
        if s.count("native_open_view(")!=3:
            raise ValueError("unexpected view change source")
    # Unlinked branches fail the frame explicitly instead of inventing results.
    decl='extern int trigger_missing(const char *);\n'
    for symbol in missing:
        fn='func_'+symbol
        decl+='#define '+fn+'(...) trigger_missing("'+fn+'")\n'
    if missing:
        idx=s.index('{',s.index('func_'+name+'('))
        s=s[:idx+1]+'\n'+decl+s[idx+1:]
    if island: name={'0201c6a0':'island_prepare','ov011_021cffe4':'island_arrival','ov011_021d0938':'island_exit','020186c8':'island_story','ov011_021cfbcc':'island_transition'}[name]
    Path('build/'+name+'.c').write_text(s)

for n in ('ffe4','f640','a630'):
    name='ov011_021c'+n
    s=source('overlay011','021c'+n)
    decl=re.search(r'extern (struct \w+) data_ov011_021d403c;',s)
    s=s.replace(decl[0],'')
    s=s.replace('&data_ov011_021d403c','('+decl[1]+' *)(map_view())')
    s=s.replace('0x0400000c','(host_io+12)').replace('0x0400000e','(host_io+14)')
    s='extern unsigned char host_io[]; extern void *map_view(void);\n'+s
    missing={'ffe4':'faf8 c3d4 cf3c ff48','f640':'f3dc dc68 a9e8','a630':''}[n]
    missing=['ov011_021c'+k for k in missing.split()]
    emit(name,s,missing)
s=source('main','020186c8')
emit('020186c8',s,[x for x in re.findall('extern void func_(020[0-9a-f]+)',s) if x!='02013aa0'])
s=source('main','0201c6a0')
emit('0201c6a0',s,['0201'+x for x in '8b34 95ec 96b0 96d8 bba4 bc3c bfb4 c2a8 c498 c560 c5b4 c64c'.split()]+['ov000_021b13b8'])
# A DS file handle occupies one word in SystemWork. Never store a host pointer there.
s=source('main','0201c1bc').replace('extern void *func_','extern unsigned func_').replace('*(void **)','*(unsigned *)')
emit('0201c1bc',s)
s=source('overlay000','021b3004').replace('void *func_','unsigned func_').replace('func_02006c0c','script_file')
emit('ov000_021b3004',s)

# Original map teardown decides which scene the main dispatcher will select.
s=source("overlay011","021d0938")
s=s.replace("extern Work data_ov011_021d403c;","extern void *map_view(void);")
s=s.replace("&data_ov011_021d403c","map_view()")
emit("ov011_021d0938",s,["020139fc","ov011_021cefb4","ov011_021d1028"])
s=source("overlay011","021d0ffc")
s=s.replace('#include "ov011_core.h"','extern unsigned char data_ov011_021d4000[];')
s=s.replace('char *b = data_ov011_021d4660;', 'unsigned char *b = data_ov011_021d4000 + 0x660;')
s=s.replace('*(int *)','*(unsigned int *)')
emit("ov011_021d0ffc",s)
emit("02000fc8",source("main","02000fc8"),["020124f4","020125ac"])

# Overlay 11 has two linker names for the same storage, 0x3c bytes apart.
# Rebase each original unit without extending pointer slots within DS records.
for addr,missing in {
    'd1b70':['0201b690','ov011_021d191c','ov011_021d1c80'],
    'd1ce8':[], 'd1d18':[],
    'd1d30':['ov011_021cc7f8','ov011_021ccfcc','ov011_021ce344','ov011_021d1b48'],
    'cf060':[], 'ceffc':[], 'cfb70':[],
    'cfbcc':['ov011_021cc7f8','ov011_021ce324'],
}.items():
    s=source('overlay011','021'+addr)
    s=s.replace('#include "ov011_core.h"','extern char data_ov011_021d4000[];')
    s=s.replace('extern char data_ov011_021d403c[];','')
    s=s.replace('= data_ov011_021d403c;', '= map_view();')
    s=s.replace('&data_ov011_021d403c;', 'map_view();')
    s=s.replace('data_ov011_021d403c.word','((ov011_state_284_t *)map_view())->word')
    if addr=='cf060':
        s=s.replace('*(int *)','*(unsigned *)')
    if addr=='d1b70':
        s=s.replace('extern signed char data_', 'extern const signed char data_')
        s=s.replace('*(signed char *)','*(const signed char *)')
        s=s.replace('    int mode;', '''    int mode;
    extern int trigger_missing(const char *);
    if (idx < 0 || (idx >= 115 && idx < 125) || idx >= 129) {
        trigger_missing("structure index outside EUR tables");
        return;
    }''')
    emit('ov011_021'+addr,'extern void *map_view(void);\n'+s,missing)
