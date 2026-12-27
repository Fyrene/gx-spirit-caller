"""Generate host labels and a private pack for pointer-free EUR duel records."""
from pathlib import Path
import re,struct,zlib
from overlay_data import overlay

config=Path("../config/eur/arm9/overlays/ov002")
root=Path("../src/overlay002")
build=Path("build")

def layout():
    sections=[(int(a,16),int(b,16)) for a,b in re.findall(
        r"\.(?:rodata|data)\s+start:0x(\w+) end:0x(\w+) kind:",(config/"delinks.txt").read_text())]
    assert len(sections)==2
    symbols=(config/"symbols.txt").read_text()
    labels={int(a,16):name for name,a in re.findall(r"^(data_ov002_\w+) kind:data\(.*?\) addr:0x(\w+)",symbols,re.M)}
    boundaries={int(a,16) for a in re.findall(r"addr:0x(\w+)",symbols)}
    relocs={int(a,16) for a in re.findall(r"from:0x(\w+)",(config/"relocs.txt").read_text())}
    provided={p.stem for p in root.rglob("data_ov002_*.c")}
    occupied=set()
    for block in (config/"delinks.txt").read_text().split("\n\n"):
        if not block.splitlines() or not block.splitlines()[0].endswith(".c:"): continue
        for a,b in re.findall(r"\.(?:rodata|data) start:0x(\w+) end:0x(\w+)",block):
            occupied.update(range(int(a,16),int(b,16)))
    for start,end in sections:
        offsets=sorted(a for a in boundaries if start<=a<end)+[end]
        for a,b in zip(offsets,offsets[1:]):
            if a not in labels or labels[a] in provided or not occupied.isdisjoint(range(a,b)) or not relocs.isdisjoint(range(a,b)): continue
            yield a,b,labels[a]

def generate():
    lines=[".bss",".balign 16",".globl duel_records","duel_records:"]
    pos=0
    previous=None
    for a,b,name in layout():
        # Retain adjacent aliases (e.g. pair keys at 022ccd22 and values at +2).
        if previous!=a:
            pad=(a-pos)%16
            if pad: lines.append(f".zero {pad}")
            pos+=pad
        lines.extend([f".globl {name}",name+":",f".zero {b-a}"])
        pos+=b-a
        previous=b
    lines+=['#ifndef _WIN32','.section .note.GNU-stack,"",@progbits','#endif']
    (build/"duel_records.S").write_text("\n".join(lines)+"\n")
    (build/"duel_records.h").write_text(f"extern unsigned char duel_records[{pos}];\n")

def pack(rom, *, directory=build):
    base,data=overlay(rom,2)
    payload=bytearray()
    previous=None
    for a,b,name in layout():
        assert base<=a<b<=base+len(data)
        if previous!=a: payload.extend(bytes((a-len(payload))%16))
        chunk=data[a-base:b-base]
        # Movement direction tables contain signed bytes, including 0x02.
        if a not in (0x022ca480,0x022ca4a0):
            for i in range((-a)%4,len(chunk)-3,4):
                value=struct.unpack_from("<I",chunk,i)[0]
                if 0x02000000<=value<0x02400000: raise ValueError((name,hex(value)))
        payload.extend(chunk)
        previous=b
    (directory/"duel-records.bin").write_bytes(struct.pack("<4sII",b"DR01",len(payload),zlib.crc32(payload))+payload)

if __name__=="__main__":
    generate()
