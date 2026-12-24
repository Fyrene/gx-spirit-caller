"""Verify the overlay script table, including the relocations back to main."""
from pathlib import Path
from overlay_data import overlay
import struct

def collect(rom,word,ends,refs):
    base,data=overlay(rom,2)
    table=0x022cd090
    asm=Path('../src/overlay002/data/data_ov002_022cd090.s').read_text()
    relocs=Path('../config/eur/arm9/overlays/ov002/relocs.txt').read_text()
    source=bytearray()
    for line in asm.split('data_ov002_022cd090:')[1].splitlines():
        line=line.strip()
        if line.startswith('.word data_'):
            source+=struct.pack('<I',int(line.split('_')[-1],16))
        elif line.startswith('.byte '):
            source+=bytes(int(v,16) for v in line[6:].split(','))
        elif line:raise ValueError(line)
    if len(source)!=624 or source!=data[table-base:table-base+624]:raise ValueError('EUR definition table')
    effects=[]
    for i,(h,count) in enumerate(struct.iter_unpack('<II',source)):
        parts=[]
        if h:
            expected=f'from:0x{table+8*i:08x} kind:load to:0x{h:08x} module:main'
            if expected not in relocs or word(h)!=0xf1000000: raise ValueError(expected)
            p=h+4
            while p+8<ends[h] and word(p)!=0xf0000000:
                addr,kind=word(p),word(p+4)
                if (p,'load',addr,'main') not in refs[h] or kind not in (3,6):
                    raise ValueError(hex(p))
                parts.append((addr,kind))
                p+=8
            if word(p)!=0xf0000000 or not count<=sum(k==3 for _,k in parts):
                raise ValueError((hex(h),count,parts))
        elif count:raise ValueError(i)
        effects.append((count,parts))
    return effects

def write(out,effects,offsets):
    with (out/'effect-index.inc').open('w') as f:
        for i,(count,parts) in enumerate(effects):
            if not parts:continue
            print('static struct { unsigned begin; ScriptPart parts[%d]; unsigned end; } effect%d={SCRIPT_BEGIN,{'%(len(parts),i),file=f)
            for addr,kind in parts:print('{duel_commands+%d,%d},'%(offsets[addr],kind),file=f)
            print('},SCRIPT_END};',file=f)
        print('struct { unsigned *header; int count; } data_ov002_022cd090[78]={',file=f)
        for i,(count,parts) in enumerate(effects):
            print('{&effect%d.begin,%d},'%(i,count) if parts else '{NULL,0},',file=f)
        print('};\nstatic const struct {const ScriptPart *parts;unsigned n;} effect_parts[78]={',file=f)
        for i,(count,parts) in enumerate(effects):
            print('{effect%d.parts,%d},'%(i,len(parts)) if parts else '{NULL,0},',file=f)
        print('};',file=f)
