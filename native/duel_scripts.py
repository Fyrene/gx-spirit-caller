"""Collect EUR script command records. Keep bytecode packed, expand references
only at documented operand sites. Script headers themselves are native C."""
from bisect import bisect_right
from pathlib import Path
import re,struct,zlib

def generate(image,base,rom,*,binary=None,shop=False,cards=False,password=False,credits=False):
    cfg=Path('../config/eur/arm9')
    labels={int(a,16):n for n,a in re.findall(r'^(\w+) kind:data\(any\) addr:(\w+)',
                                              (cfg/'symbols.txt').read_text(),re.M)}
    bounds=sorted(labels)
    ends=dict(zip(bounds,bounds[1:]))
    refs={}
    for src,kind,dst,owner in re.findall(r'^from:(\w+) kind:(\S+) to:(\w+) module:(\S+)',
                                         (cfg/'relocs.txt').read_text(),re.M):
        src=int(src,16)
        if not bounds[0]<=src<bounds[-1]: continue
        key=bounds[bisect_right(bounds,src)-1]
        refs.setdefault(key,[]).append((src,kind,int(dst,16),owner))
    def word(addr):
        return struct.unpack_from('<I',image,addr-base)[0]
    headers=(0x020e0e70,0x020e5c60)
    roots=set()
    checks=[]
    if binary is not None:
        headers+=(0x020ce380,0x020cd040,0x020cd460)
    if shop:
        if binary is None:
            raise ValueError("shop requires a private data pack")
        headers+=(0x020f84e0,0x020f85d0,0x020f8700,0x020f87d8)
    if cards:
        if not shop:
            raise ValueError("card pages follow the shop in the private pack")
        headers += (0x020f8c60,0x020fb5c0,0x020fb840,0x020fb980,0x020fbd50,0x020fbe60,
                    0x020fc160,0x020fd470,0x020fda40,0x020fdb90,0x020fdd80,0x020fe130)
    if password:
        if not cards:
            raise ValueError("password follows card pages")
        headers += (0x020f8a40,0x020f8b30)
    if credits:
        if not password:
            raise ValueError("credits follow password")
        headers += (0x020c72f0,0x020c78f0)
    initial=[]
    for h,count in zip(headers,(67,12,1,20,4,3,4,3,2,108,5,3,35,2,10,126,8,3,5,34,36,3,4,25,2)):
        initial.append((0,[]))
        if (word(h),word(h+4+count*8))!=(0xf1000000,0xf0000000) or h+8+count*8 not in labels:
            raise ValueError(labels[h])
        for i in range(count):
            pos=h+4+i*8
            addr=word(pos)
            if (pos,'load',addr,'main') not in refs[bounds[bisect_right(bounds,pos)-1]]: raise ValueError(hex(pos))
            roots.add(addr)
            initial[-1][1].append((addr,word(pos+4)))
            part=f'{labels[h]}.parts[{i}]'
            checks.append(f'if ({part}.commands!={labels[addr]} || {part}.kind!={word(pos+4)}) return 0;')
    # The first light command has its own label but falls through into 1858.
    scalar=0x020e1854
    if word(scalar)!=0x30000000 or ends[scalar]!=scalar+4: raise ValueError('scalar')
    checks.append('if (memcmp(data_020e1854,"\\0\\0\\0\\x30",4)) return 0;')
    import effect_headers
    effects=effect_headers.collect(rom,word,ends,refs)
    todo=list(roots | {p for _,parts in effects for p,k in parts})
    # Data labels also mark loop targets reached by falling through from
    # a different label. Preserve the whole interval, including back edges.
    streams=((headers[0]+8+67*8,headers[1]),)
    if binary is not None:
        # Scripts fall through data labels even when no relocation points
        # into the following block. Preserve the entire EUR effect region
        # through the boundary with the first board script header.
        first = min(p for _,parts in effects for p,_ in parts)
        last = max(p for _,parts in effects for p,_ in parts)
        if (first, last) != (0x020ce438, 0x020e0e4c):
            raise ValueError("EUR effect region")
        streams += ((first,headers[0]), (ends[headers[3]],headers[4]),
                    (ends[headers[4]],0x020cd9c0))
        # The card list preview runs directly into the conditional at
        # 020ce3cc. Its two arms both return to the loop at 020ce400.
        if (ends[headers[2]], word(0x020ce3cc), word(0x020ce408)) != (
                0x020ce390, 0xfb002020, 0x020ce3cc):
            raise ValueError("EUR list preview loop")
        streams += ((ends[headers[2]], 0x020ce420),)
        # The second board script also falls through labels without any
        # incoming pointer, e.g. 020e5ebc in the face-up preview.
        if (word(0x020e65a4), word(0x020e65a8)) != (0xf8000000, 0x020e64e8):
            raise ValueError("EUR board detail loop")
        # Model 64 has a label inside the 44-byte record. The table
        # continues up to the separate guard animation descriptors.
        if ends[0x020f0de0] != 0x020f18f4 or ends[0x020f18f4] != 0x020f7768:
            raise ValueError("EUR monster models")
        streams += ((0x020f0de0, 0x020f7768),)
        # 020ef022 is also an interior label in the path for model 519.
        streams += ((0x020e65b0, 0x020f08ed),)
        streams += ((ends[headers[1]], 0x020e65ac),)
        if shop:
            # Sequential execution also crosses labels which aren't operands.
            streams += tuple((ends[h], end) for h,end in zip(headers[5:9], (*headers[6:9],0x020f8a40)))
        if cards:
            streams += tuple((ends[h], end) for h,end in zip(headers[9:21], (*headers[10:21],0x020fe45c)))
        if password:
            streams += ((ends[headers[21]],headers[22]),(ends[headers[22]],0x020f8c60))
        if credits:
            streams += ((ends[headers[23]],headers[24]),(ends[headers[24]],0x020c7ac0))
    for start,end in streams:
        todo.extend(k for k in bounds if start<=k<end)
    commands=set()
    edges={}
    while todo:
        key=todo.pop()
        if key in commands:continue
        if key in headers or not 0x020c0000<=key<ends[key]<=0x02100000:
            raise ValueError(hex(key))
        commands.add(key)
        for src,kind,dst,owner in refs.get(key,()):
            if kind!='load' or owner!='main' or word(src)!=dst or src in edges:
                raise ValueError(hex(src))
            # A halfword label inside an operand is still valid storage.
            # Include its owner, then verify the native interval below.
            if src+4>ends[key]:
                if src+4>ends[ends[key]]:raise ValueError(hex(src))
                todo.append(ends[key])
            # These two words also identify an ARM code address. Leave them
            # opaque, never callable. No command reader can resolve them.
            if src in (0x020cdca4,0x020cdcb0) and dst==0x02080280:continue
            if dst not in labels:raise ValueError(hex(dst))
            edges[src]=(key,dst)
            todo.append(dst)
    buf=bytearray()
    offsets={}
    asm=['.bss','.balign 16','.globl duel_commands','duel_commands:']
    for key in sorted(commands):
        gap=(key-len(buf))%16
        if gap:asm.append(f'.zero {gap}')
        buf.extend(bytes(gap))
        offsets[key]=len(buf)
        if key in roots:
            asm.extend(['.globl '+labels[key],labels[key]+':'])
        buf.extend(image[key-base:ends[key]-base])
        asm.append(f'.zero {ends[key]-key}')
    for start,end in streams:
        if buf[offsets[start]:offsets[start]+end-start]!=image[start-base:end-base]:
            raise ValueError(f'non-contiguous commands at {start:x}')
    for src,(key,dst) in edges.items():
        start=offsets[key]+src-key
        if src+4>ends[key] and offsets[ends[key]]!=start+ends[key]-src:
            raise ValueError('split relocation')
        if struct.unpack_from('<I',buf,start)[0]!=dst:raise ValueError('packed operand')
    asm+=['#ifndef _WIN32','.section .note.GNU-stack,"",@progbits','#endif']
    if binary is not None:
        import script_pack
        script_pack.write(binary,buf,initial[:2]+effects+initial[2:],offsets,edges,ends,word,rom)
        return
    out=Path('build')
    (out/'duel-commands.S').write_text('\n'.join(asm)+'\n')
    (out/'duel-commands.bin').write_bytes(buf)
    with (out/'duel-command-index.inc').open('w') as f:
        print(f'extern unsigned char duel_commands[{len(buf)}];',file=f)
        print('static const struct {const unsigned char *base; int count;} model_inputs[]={',file=f)
        for key,tail in ((0x020ce1c0,8),(0x020df2a4,0),(0x020dcfc0,0)):
            count,remainder=divmod(ends[key]-key-tail,44)
            if remainder:raise ValueError('model input stride')
            for i in range(count):
                for j in range(7):
                    site=key+i*44+4*j
                    if j>=2 and not word(site):continue
                    owner,dst=edges[site]
                    name=image[dst-base:ends[dst]-base]
                    if owner!=key or b'\0' not in name or not name[0] or (not j and not name.startswith(b'/effect/')):
                        raise ValueError(hex(site))
            print(f'    {{duel_commands+{offsets[key]},{count}}},',file=f)
        print('};',file=f)
        configs=0x020cdd30
        if ends[configs]-configs!=17*44+4 or word(configs+17*44):raise ValueError('card configuration array')
        print(f'#define CONFIG_BASE (duel_commands+{offsets[configs]})',file=f)
        print(f'#define COMMAND_CRC {zlib.crc32(buf)}u',file=f)
        print('static const struct Edge edges[]={',file=f)
        for src,(key,dst) in sorted(edges.items()):
            dest='data_020e1854' if dst==scalar else f'duel_commands+{offsets[dst]}'
            print(f'    {{{offsets[key]+src-key},{dst},(const void *)({dest})}},',file=f)
        print('};\nstatic int check_parts(void) {',*checks,'return 1;\n}',sep='\n',file=f)
    effect_headers.write(out,effects,offsets)
    print('Script roots',len(roots),'records',len(commands),'edges',len(edges),'bytes',len(buf))
