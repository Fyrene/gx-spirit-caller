"""Compare native decoding against the independent resource preparer on each raw stream."""
import ctypes as c
import struct
from pathlib import Path
import sys
sys.path.insert(0,str(Path(__file__).resolve().parents[1]))
from prepare import unpack

decode=c.CDLL("build/lz-test.so").host_lz8
decode.argtypes=(c.c_char_p,c.c_size_t,c.c_void_p,c.c_size_t)
tested=0
with open("build/card.bin","rb") as f:
    tag,n=struct.unpack("<4sI",f.read(8))
    assert tag==b"NFS2"
    for _ in range(n):
        name,start,size=struct.unpack("<64sII",f.read(72))
        data=f.read(size)
        if b".LZ" not in name: continue
        expected=unpack(data)
        dest=c.create_string_buffer(len(expected))
        assert decode(data,len(data),dest,len(dest)) and dest.raw==expected,name
        tested+=1
assert tested>50
for bad in (b"",b"\x10\x03\0\0\x80\0\0",b"\x10\x03\0\0\0a",b"\x10\x03\0\0\x40a\0\0"):
    assert not decode(bad,len(bad),c.create_string_buffer(3),3)
print(tested,"LZ10 streams identical, 4 invalid streams rejected")
