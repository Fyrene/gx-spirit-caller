"""Native sound request metadata. Never emit samples, notes or sequences."""
from pathlib import Path
import hashlib,sys
from prepare import word,read_file
from events import sound_ranges
rom=Path(sys.argv[1]).read_bytes()
if hashlib.sha1(rom).hexdigest()!=Path('../gx-spirit-caller_eur.sha1').read_text().split()[0]:
    raise ValueError('EUR cartridge')
timing={}
sound_ranges(rom,read_file,word,timing=timing)
if 134 not in timing:raise ValueError('missing search metadata')
out=Path('build/effect.inc')
rows=['[%d]={%d,%d},'%(i,*v) for i,v in sorted(timing.items()) if i<256]
root=Path('../src/main')
def bind(name,*changes):
    s=(root/(name+'.c')).read_text()
    for old,new in changes:
        if s.count(old)!=1:raise ValueError((name,old))
        s=s.replace(old,new)
    return s
# One common view of the pointer-free fields actually used in these modules.
def body(name,signature):
    s=bind(name)
    return s[s.index(signature+' '+name+'('):]
rows.append('};')
rows.append(bind('func_020385f8'))
rows.append(bind('func_020386f4',('target << 8;','(int)((unsigned)target << 8);'),
    ('anim_linear_t *obj','anim_020385f8_t *obj')))
rows.append(Path('effect_clock.inc').read_text())
find=bind('Sound_FindEntry')
find=find[find.index('ent_02037b58_t *Sound_FindEntry('):]
a=find.index('    if ((unsigned int)id')
b=find.index('    key = id;')
find=find[:a]+'''    if (!initialized) return NULL;
    if ((unsigned)id>0xffff && !(id&0x8000000)) {
        trigger_missing("raw DS effect handle");
        return NULL;
    }
'''+find[b:]
rows.append(find.replace('ent_02037b58_t','Effect'))
rows.append(body('Sound_GetStatus','int').replace('ent_02037be4_t','Effect'))
rows.append(body('Sound_SetPitch','int').replace('ent_020380dc_t','Effect'))
out.write_text('\n'.join(rows))
