"""Check the five EUR return-only hooks and the full duel core table."""
from pathlib import Path
import sys, re
sys.path.insert(0,str(Path(__file__).resolve().parents[1]))
from overlay_paths import OverlayPaths,word

overlay = OverlayPaths(Path(sys.argv[1]).read_bytes(),2)
symbols = Path('../config/eur/arm9/overlays/ov002/symbols.txt').read_text()
for address in (0x0229cd40,0x022aacbc,0x022ab3e0,0x022b8098,0x022bdb84):
    entry = f'func_ov002_{address:08x} kind:function(arm,size=0x4) addr:0x{address:08x}'
    if entry not in symbols or word(overlay.data,address-overlay.base) != 0xe12fff1e:
        raise ValueError(entry)
table = Path('pc/core_table.c').read_text().split('= {',1)[1].split('}',1)[0]
values = [int(x.strip().removeprefix('func_ov002_'),16) for x in table.split(',')]
if len(values)!=4 or values[-1]!=0:
    raise ValueError(values)
for i,value in enumerate(values):
    pos = overlay.names['data_ov002_022ca988']+4*i
    if value != word(overlay.data,pos-overlay.base) or overlay.refs.get(pos,0)!=value:
        raise ValueError((hex(pos),hex(value)))
print('EUR core dispatch 4/4, return-only hooks 5/5')

turn = Path('pc/turn_table.c').read_text().split('= {',1)[1].split('}',1)[0]
phases = [int(x.strip().removeprefix('func_ov002_'),16) for x in turn.split(',')]
start = overlay.names['data_ov002_022ca998']
if len(phases)!=7 or phases[-1] or not all(phases[:-1]):
    raise ValueError(phases)
for i,value in enumerate(phases):
    pos = start + 4*i
    if word(overlay.data,pos-overlay.base)!=value or overlay.refs.get(pos,0)!=value:
        raise ValueError((hex(pos),hex(value)))
print('EUR turn dispatch 7/7')

filters = Path('pc/target_filter.c').read_text()
bindings = re.findall(r'\{0x([0-9a-f]+),func_ov002_([0-9a-f]+)\}',filters)
if len(bindings)!=2:
    raise ValueError(bindings)
for i,(key,name) in enumerate(bindings):
    pos = 0x02268fd4+4*i
    if key!=name or overlay.refs.get(pos)!=int(key,16) or word(overlay.data,pos-overlay.base)!=int(key,16):
        raise ValueError((pos,key,name))
print('EUR standby filters 2/2')

end = Path('pc/end_tables.c').read_text()
wrappers = dict(re.findall(r'static int (call_\w+)\(int player\) \{ .*?return func_ov002_([0-9a-f]+)\(',end))
for base,count in [(0x022c841c,42),(0x022c8390,35),(0x022c8354,5)]:
    block=end.split(f'data_ov002_{base:08x}[] = {{',1)[1].split('}',1)[0]
    handlers=[x.strip() for x in block.split(',') if x.strip()]
    if len(handlers)!=count:
        raise ValueError((hex(base),len(handlers)))
    for i,handler in enumerate(handlers):
        value=int(wrappers.get(handler,handler.removeprefix('func_ov002_')),16)
        pos=base+4*i
        if overlay.refs.get(pos)!=value or word(overlay.data,pos-overlay.base)!=value:
            raise ValueError((hex(pos),handler))
print('EUR end phase lists 82/82')

# Compare compiled dispatch order against both the EUR words and relocations.
addresses = {n: int(a,16) for n,a in re.findall(
    r'^(\S+) kind:function.*?addr:0x([0-9a-f]+)', symbols, re.M)}
steps = Path('pc/battle/steps.c').read_text()
for table, start, count in [('gOv002_BattleSteps',0x022cb96c,15),
                            ('data_ov002_022cb9dc',0x022cb9dc,10)]:
    body = steps.split(table+'[])',1)[1].split('{',1)[1].split('}',1)[0]
    handlers = [name.strip() for name in body.split(',')]
    if len(handlers)!=count or handlers[-1]!='NULL':
        raise ValueError(handlers)
    for i, name in enumerate(handlers):
        if name=='clear_fairy_box':
            name='Ov002_ClearFairyBoxLinks'
        value = addresses[name] if name!='NULL' else 0
        pos = start + i*4
        if word(overlay.data,pos-overlay.base)!=value or overlay.refs.get(pos,0)!=value:
            raise ValueError((table,i,name,hex(value)))
header = Path('pc/battle/target.h').read_text()
for label, fn, pos in [('TARGET','Target',0x0225bce8), ('TRIBUTE','Tribute',0x0225c0ec)]:
    value = addresses['Ov002_FilterAttack'+fn]
    if (f'PC_ATTACK_{label} = 0x{value:08x}' not in header or
        overlay.refs.get(pos)!=value or word(overlay.data,pos-overlay.base)!=value):
        raise ValueError((label,hex(pos),hex(value)))
print('EUR battle and AI dispatch 25/25, attack filters 2/2')

for start, count in [(0x022c8ff0,4), (0x022c9010,5)]:
    name = f'data_ov002_{start:08x}'
    source = Path(f'pc/battle/{name}.c').read_text()
    entries = re.findall(r'\{\s*(0x[0-9a-f]+),\s*(\w+)\s*\}',source)
    if len(entries)!=count:
        raise ValueError(name)
    for i,(card,fn) in enumerate(entries):
        pos = start+i*8
        if fn=='use_func_ov002_0229110c':
            fn='func_ov002_0229110c'
        if (word(overlay.data,pos-overlay.base)!=int(card,16) or
            word(overlay.data,pos+4-overlay.base)!=addresses[fn] or
            overlay.refs.get(pos+4)!=addresses[fn]):
            raise ValueError((name,i,card,fn))
print('EUR short AI tables 9/9')

for table, start, count in [('data/data_ov002_022cad34',0x022cad34,391),
                            ('data_ov002_022c86b8',0x022c86b8,93),
                            ('data_ov002_022c89a0',0x022c89a0,202),
                            ('data_ov002_022c9038',0x022c9038,67),
                            ('data_ov002_022c9250',0x022c9250,87),
                            ('data_ov002_022c9508',0x022c9508,185),
                            ('data_ov002_022c9ad0',0x022c9ad0,276)]:
    source = Path('../src/overlay002',table+'.c').read_text()
    entries = re.findall(r'\{\s*(0x[0-9a-f]+),\s*(\w+)\s*\}',source)
    if not table.startswith('data/'):
        folder = 'pc/replies' if table.startswith('data_ov002_022c8') else 'pc/ai'
        native = Path(folder, table+'.c').read_text()
        actual = re.findall(r'\{ (0x[0-9a-f]+), test_(\w+) \}', native)
        if entries != actual:
            raise ValueError(('native AI', table))
        for _, name in entries:
            files = [Path(root, name+'.c') for root in ('pc/ai', 'pc/replies')]
            adapter_file, = [f for f in files if f.is_file()]
            adapter = adapter_file.read_text().split('int test_'+name+'(')[1]
            if 'return '+name+'(' not in adapter:
                raise ValueError(('adapter',name))
    if len(entries)!=count:
        raise ValueError(table)
    for i,(card,fn) in enumerate(entries):
        pos = start+i*8
        if (word(overlay.data,pos-overlay.base)!=int(card,16) or
            word(overlay.data,pos+4-overlay.base)!=addresses[fn] or
            overlay.refs.get(pos+4)!=addresses[fn]):
            raise ValueError((table,i,card,fn))
    print(f'EUR {table} {len(entries)}/{count}, {len(set(f for _,f in entries))} handlers')

summons = Path('pc/list_support/summon.c').read_text()
bindings = {'test_packed':'func_ov002_022598ec',
            'pc_summon_without_index':'func_ov002_02259a40',
            'summon_packed':'func_ov002_02259a68'}
entries = re.findall(r'\{\s*(0x[0-9a-f]+), (\d+), (\w+), (\w+) \}',summons)
if len(entries)!=27:
    raise ValueError('Special summons')
for i,(card,area,test,action) in enumerate(entries):
    pos = 0x022c819c + 16*i
    expected = [int(card,16),int(area),addresses[bindings.get(test,test)],
                addresses[bindings.get(action,action)]]
    for field,value in enumerate(expected):
        p = pos + field*4
        if word(overlay.data,p-overlay.base)!=value or (field>=2 and overlay.refs.get(p)!=value):
            raise ValueError((i,field,hex(value)))
print('EUR special summons 27/27 including 54 callbacks')

# The two labels are the two halfwords of one record, not two arrays.
import struct
limit_source = Path('../src/main/data/data_020be820.s').read_text()
raw = bytes(int(b,16) for line in limit_source.splitlines() if '.byte' in line
            for b in re.findall(r'0x[0-9a-f]{2}', line))
limits = Path('pc/ai/Card_GetDeckLimit.c').read_text()
native_limits = [(int(key,16),int(n)) for key,n in
                 re.findall(r'\{ (0x[0-9a-f]+), (\d+) \}', limits)]
if len(raw)!=396 or list(struct.iter_unpack('<HH', raw[:392]))!=native_limits:
    raise ValueError('Deck limits')
print('Main source deck limits 98/98')

catalog = Path('pc/effects/catalog.c').read_text()
bindings = dict(re.findall(r'\[Fit_(\w+)\] = (\w+),', Path('pc/effects/filters.c').read_text()))
seen = set()
for base,count in [(0x022be1ac,193),(0x022bf3c4,224),(0x022c08c4,477),(0x022c357c,812)]:
    block = catalog.split(f'data_ov002_{base:08x}[] = {{',1)[1].split('};',1)[0]
    records = re.findall(r'\{ (0x\w+), Resolve_(\w+), Fit_(\w+), Activate_(\w+), Start_(\w+), Choose_(\w+) \}',block)
    if len(records)!=count:
        raise ValueError(hex(base))
    previous = 0
    for i,(key,*handlers) in enumerate(records):
        pos = base + i * 24
        if not previous < int(key,16) == word(overlay.data,pos-overlay.base):
            raise ValueError((hex(pos),key))
        previous = int(key,16)
        for column,handler in enumerate(handlers,1):
            slot = pos + column * 4
            addr = 0 if handler=='None' else addresses[handler]
            if word(overlay.data,slot-overlay.base)!=addr or overlay.refs.get(slot,0)!=addr:
                raise ValueError((hex(slot),handler))
        test = handlers[1]
        if test!='None':
            seen.add(test)
            direct = test=='func_ov002_021e8a18'
            if bindings[test]!=(test if direct else 'fit_'+test):
                raise ValueError(test)
            if not direct:
                unit = Path('pc/fits',test+'.c').read_text()
                if f'return {test}(card, side, slot);' not in unit:
                    raise ValueError(test)
    print(f'EUR {base:08x} {count}/{count} including all five roles')
if len(seen)!=189 or seen!=bindings.keys():
    raise ValueError('Slot test coverage')

activation = Path('pc/activate/dispatch.c').read_text()
expected = set(re.findall(r', Activate_(\w+),', catalog)) - {'None'}
actual = re.findall(r'\[Activate_(\w+)\] = check_(\w+),',activation)
if len(expected)!=500 or len(actual)!=500 or set(actual)!={(fn,fn) for fn in expected}:
    raise ValueError('Activation bindings')
for name in expected:
    file = Path('pc/activate',name+'.c')
    if not file.is_file():
        file = file.with_name('check_'+file.name)
    body = file.read_text().split('int check_'+name+'(')[1]
    if 'return '+name+'(' not in body:
        raise ValueError(('activation',name))
ritual = Path('pc/activate/func_ov002_02247ad8.c').read_text()
records = re.findall(r'^    \{ (\d+), (\d+), (\d+) \},',ritual,re.M)
if len(records)!=29:
    raise ValueError('Ritual record count')
for i,values in enumerate(records):
    monster,spell,level = map(int,values)
    if word(overlay.data,0x022cacc0+4*i-overlay.base)!=(monster | spell<<13 | level<<26):
        raise ValueError(('ritual',i))
print('EUR 500 activation bindings and 29 ritual records OK')

phase_names = Path('pc/phase_names.c').read_text()
for start in (0x022ca760, 0x022ca778):
    name = f'data_ov002_{start:08x}'
    body = phase_names.split(name+' = {{', 1)[1].split('}};', 1)[0]
    refs = re.findall(r'data_ov002_([0-9a-f]{8})', body)
    if len(refs) != 6:
        raise ValueError((name, refs))
    for i, target in enumerate(refs):
        pos = start + 4*i
        if (overlay.refs.get(pos) != int(target, 16) or
                word(overlay.data, pos-overlay.base) != int(target, 16)):
            raise ValueError((name, i, target))
print('EUR phase name references 12/12')

strip = Path('pc/menu/strip_assets.c').read_text()
files = re.findall(r'\{data_ov002_([0-9a-f]{8}),\s*(0x[0-9a-f]+)\}', strip)
if len(files) != 14:
    raise ValueError(files)
for i, (path, tile) in enumerate(files):
    pos = 0x022cc658 + 8*i
    if (overlay.refs.get(pos) != int(path,16) or
            word(overlay.data, pos-overlay.base) != int(path,16) or
            word(overlay.data, pos+4-overlay.base) != int(tile,16)):
        raise ValueError((i, path, tile))
print('EUR menu strip paths and tile offsets 14/14')

# The EUR function only compares two values and returns. No draw or call follows.
pos = 0x022b3434 - overlay.base
if [word(overlay.data, pos + i * 4) for i in range(5)] != [
        0xe5901004, 0xe3510000, 0x1590000c, 0x13500000, 0xe12fff1e]:
    raise ValueError('unexpected EUR display guards')
if any(0x022cc92c + i * 4 in overlay.refs or
       word(overlay.data, 0x022cc92c + i * 4 - overlay.base) != ord(ch)
       for i, ch in enumerate('nsa')):
    raise ValueError('unexpected portrait suffix table')
print('EUR 022b3434 guards and 3 scalar portrait suffixes OK')

pictures = Path('../src/overlay002/data_ov002_022ca790.c').read_text()
rows = re.findall(r'\{ data_ov002_([0-9a-f]{8}), (0x[0-9a-f]+) \}', pictures)
if len(rows) != 11:
    raise ValueError(rows)
for i,(name, tile) in enumerate(rows):
    pos = 0x022ca790 + 8*i
    if (overlay.refs.get(pos) != int(name,16) or
            word(overlay.data,pos-overlay.base) != int(name,16) or
            word(overlay.data,pos+4-overlay.base) != int(tile,16)):
        raise ValueError((i,name,tile))
print('EUR HUD references and offsets 11/11')

# Compare the native tables with complete call sequences in original sources.
# Does not establish compatibility of the pointed-to objects.
bindings = Path("pc/script_providers.c").read_text()
source = Path("../src/main")
for name, module, prefix, count in (
        ("init", "ScriptPlayer_Update", "void *Script_Open(", 6),
        ("create", "Script_CreateObjects", "int Script_CreateObjects(", 7),
        ("release", "ScriptPlayer_Update", "int Script_Close(", 7),
        ("finish", "ScriptPlayer_Update", "int Script_Close(", 7),
        ("update", "Script_UpdateAll", "int Script_UpdateAll(", 7),
        ("draw", "Script_DrawAll", "int Script_DrawAll(", 6)):
    body = (source / (module + ".c")).read_text().split(prefix,1)[1].split("\n}",1)[0]
    calls = re.findall(r'\b(func_020[0-9a-f]{5}|ScriptObject_RunCommand)\(', body)
    calls = [f for f in calls if f not in ("func_020211a4","func_0202142c")]
    if name=="draw":
        calls = calls[2:-2]
    elif name=="release":
        calls = calls[:7]
    elif name=="finish":
        calls = calls[7:]
    table = re.search(r'\.'+name+r'\s*=\s*\{([^}]+)\}',bindings).group(1)
    actual = [entry.strip() for entry in table.rstrip().rstrip(',').split(',')]
    if len(calls)!=count or actual != ["NULL"]*(7-count)+calls:
        raise ValueError((name,calls,actual))
if not re.search(r"\.shutdown\s*=\s*func_02023188", bindings) or "func_02023188();" not in (source / "ScriptPlayer_Finish.c").read_text():
    raise ValueError("ScriptPlayer_Finish shutdown")
print("Script tables match 40 original calls across seven kinds")

# Confirm the fixed-width EUR texture descriptors and both search orders.
from overlay_data import backwards
import struct
rom = Path(sys.argv[1]).read_bytes()
start, _, base, size = struct.unpack_from('<4I', rom, 32)
image = backwards(rom[start:start+size], size + word(rom,start+size-4))
relocs = Path('../config/eur/arm9/relocs.txt').read_text()
for i, offset in enumerate((0, 0x20000, 0x30000, 0x40000, 0x60000)):
    row = struct.unpack_from('<4i2hi', image, 0x2102120-base+i*24)
    if row != (-1,-1,0,int(i in (1,2)),i,-1,offset):
        raise ValueError(('texture slot',i,row))
for i, slot in enumerate((0,3,4,3,0,2,1)):
    pos = 0x2102104 + i*4
    address = 0x2102120 + 24*slot
    if (word(image,pos-base)!=address or
            f'from:0x{pos:08x} kind:load to:0x{address:08x} module:main' not in relocs):
        raise ValueError(('texture reference',i))
print('EUR texture slots 5/5 and search references 7/7')

if word(image,0x0201e7e0-base)!=0xe12fff1e:
    raise ValueError("0201e7e0 is not a return-only hook in this image")
print("EUR sprite hook 0201e7e0 BX LR verified")

for address, side in ((0x022cc7cc,b"player"),(0x022cc7e8,b"enemy")):
    path = b"/Duel2D/Phase_"+side+b".LZ5bg\0"
    if overlay.data[address-overlay.base:address-overlay.base+len(path)]!=path:
        raise ValueError(("phase buttons",hex(address)))
print("EUR phase paths 2/2")
