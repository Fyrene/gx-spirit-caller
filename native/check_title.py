"""Cross-check rendered frames against a separate decode of EUR background and cell files."""
import struct
import subprocess
from pathlib import Path
from prepare import layer, sprite_cell, word


def digest(screen):
    result=0
    for ink in screen:
        rgb=sum(((ink>>shift)&31)*255//31<<(16-shift//5*8) for shift in (0,5,10))
        result=(31*result+rgb)&0xffffffff
    return f"{result:08x}"


with open("build/title.bin","rb") as pack:
    magic,count,_=struct.unpack("<4sII",pack.read(12))
    assert magic==b"G2D5"
    files={}
    for _ in range(count):
        name,size=struct.unpack("<48sI",pack.read(52))
        files[name.rstrip(b"\0").decode().split("/")[-1]]=pack.read(size)


def bg(name,base=None):
    pic=base.copy() if base else [0]*49152
    layer(pic,files[name+".LZ5bg"])
    return pic


def whirl(elapsed,pic):
    anim=files["Uzu_E.LZnanr"]
    palette=struct.unpack_from("<16H",files["Uzu_E.LZnclr"],40)
    for i in range(anim[48]):
        off,duration=struct.unpack_from("<IH",anim,24+word(anim,32)+8*i)
        if elapsed<duration:
            cell=anim[24+word(anim,36)+off]
            obj=sprite_cell(files["Uzu_E.LZncer"],files["Uzu_E.LZncgr"],cell,96)
            for pos,ink in enumerate(obj):
                if ink:
                    pic[pos]=palette[ink]
            return
        elapsed-=duration
    raise ValueError(elapsed)


sky=bg("UeGamen")
island=bg("SitaGamen")
logo=bg("GX_1_E",[65535]*49152)
exe="test"
output=subprocess.check_output([str(Path("build",exe).resolve()),"--title-frames"],cwd="build",text=True)
assert len(output.splitlines())==6
for line in output.splitlines():
    frame,upper,lower=line.split()
    n=int(frame)
    top,bottom=sky.copy(),island.copy()
    if n>=77:
        offset=128 if n==77 else 0
        for i,col in enumerate(logo):
            if col!=65535 and i%256>=offset:
                top[i-offset]=col
    if n>=115:
        whirl(n-93,bottom)
    if n>=182:
        bottom=bg("SC_1_E",bottom)
    reference=digest(top),digest(bottom)
    print(line,*reference)
    if (upper,lower)!=reference:
        raise SystemExit(f"Frame {n} differs")
