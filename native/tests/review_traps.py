"""Check the EUR ARM operand widths, key branches and direct calls used by review-traps."""
from pathlib import Path
import re
import struct
import sys

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
from overlay_data import overlay

base, data = overlay(Path(sys.argv[1]).read_bytes(), 2)
text = Path('../config/eur/arm9/overlays/ov002/symbols.txt').read_text()
addresses = {name:int(addr,16) for name,addr in
             re.findall(r'^(\w+) kind:function.*?addr:(0x[0-9a-f]+)',text,re.M)}


def word(pc):
    return struct.unpack_from('<I',data,pc-base)[0]


def check(offsets, calls):
    for pc, expected in offsets.items():
        if word(pc)!=expected:
            raise ValueError(f'{pc:x}: unexpected EUR instruction')
    for pc, provider in calls.items():
        op=word(pc)
        imm=op & 0xffffff
        if imm & 0x800000:
            imm-=0x1000000
        if op>>24!=0xeb or pc+8+4*imm!=addresses[provider]:
            raise ValueError(f'{pc:x}: expected BL {provider}')


check({
    0x2216724:0xe1d400b4,  # flags +4
    0x2216738:0xe1d410b2,  # location +2
    0x22167ac:0xe1d420bc,  # enabled halfword +12
    0x221c7f8:0xe1d010b4,
    0x221c810:0xe1d030b2,
    0x221c898:0xe3510012,  # attack event
    0x221c8a8:0xe5900014,  # value word +20
    0x221c8c4:0xe1500002,  # attacking player
    0x221c8cc:0x03a00000,  # return zero on equality
    0x221c8e4:0xe3a00002,  # two random outcomes
    0x221c930:0xe1d33bb2,  # replyValues[1]
}, {
    0x221683c:'func_ov002_0226eb48', 0x2216880:'func_ov002_021ae400',
    0x22168b8:'func_ov002_02290c9c', 0x22168c4:'func_ov002_022592b8',
    0x2216908:'func_ov002_02271a78', 0x2216938:'Ov002_AddPlayerEffect',
    0x2216948:'Ov002_QueueSetHandOpen', 0x2216960:'func_ov002_0226b094',
    0x2216970:'Ov002_QueueSetHandOpen', 0x221c8e8:'Ov002_Random',
    0x221c8fc:'func_ov002_021ae664', 0x221c91c:'func_ov002_0226b22c',
    0x221c96c:'func_ov002_021d5a08',
})
print('EUR traps: 11 ARM instruction checks and 13 call targets OK')
