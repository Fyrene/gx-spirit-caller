"""Private data for the original chapter interpreter and overlay 0."""
from overlay_data import backwards,overlay
import struct
from pathlib import Path

def events(rom,read_file,unpack,word,files):
    sound_ranges(rom,read_file,word)
    start,_,base,size=struct.unpack_from("<4I",rom,32)
    data=rom[start:start+size]
    arm9=backwards(data,size+word(data,size-4))
    off=0x20bef80-base
    assert arm9[off:off+8]==bytes.fromhex("0000001006000010")
    # Store no ARM code. The linked host uses slot IDs and transfer lengths.
    table=word(rom,80)
    with Path("build/banks.bin").open("wb") as out:
        for i in range(24):
            bank,kind=struct.unpack_from("<II",arm9,0x20c3e84-base+i*8)
            if bank>=24: raise ValueError(bank)
            rec=table+32*bank
            size,flags=word(rom,rec+8),word(rom,rec+28)
            packed=(flags&0xffffff) if flags&0x1000000 else size
            out.write(struct.pack("<4I",bank,kind,packed,size))
    addr,ov=overlay(rom,0)
    paths=["BSC/"+n for n in read_file(rom,"BSC",True) if n.startswith("CH") and n.endswith(".bysc")]
    paths+=["BSC/SCR_IndxFRA.bin","BSC/SCR_TextFRA.bin","bin/GAME_Indx_F.bin","bin/GAME_Text_F.bin"]
    for path in ["BustupBG/b_bg69.LZ5bg","Bustup/MojiWaku_2.LZ5bg"]:
        files[path]=unpack(read_file(rom,path))
    for stem in ("Map/MapObj_01","Bustup/bu001","Bustup/bu002"):
        for ext in ("ncer","nanr","ncgr","nclr"):
            path=stem+".LZ"+ext
            files[path]=unpack(read_file(rom,path))
    paths += list(files)
    paths += ["BustupBG/b_bg50_a.LZ5bg","BustupBG/b_bg67.LZ5bg"]
    paths += ["bin/CARD_Prop.bin","font/fw_r1212l.bin","font/fw_r1414l.bin","FaceIcon/Face001.LZ5bg",
              "LCFont/LC12.LZbin","LCFont/lc_latin12.LZbin"]
    paths += ["Map/"+name for name in read_file(rom,"Map",True) if ".LZ" in name]
    paths+=["Name/"+name for name in read_file(rom,"Name",True) if ".LZ" in name]
    paths+=["Common/dialog_unite02.LZ5bg","duel2d/MOBJ/wf_icons.LZ5bg","duel2d/MOBJ/wl_icons.LZ5bg"]
    paths+=["bin/BW_"+t+"_"+lang+".bin" for t in ("Text","Indx") for lang in ("E","J")]
    paths+=["Common/dialog_base01.LZ5bg","Common/dialog_base02.LZ5bg","Common/dialog_unite01.LZ5bg"]
    import re
    base14,ov14=overlay(rom,14)
    symbols=Path("../config/eur/arm9/overlays/ov014/symbols.txt").read_text()
    with Path("build/creation.bin").open("wb") as f:
        for path_offset in re.findall(r"^gOv014_Path\w+ kind:data.*?addr:0x(\w+)",symbols,re.M):
            path=ov14[int(path_offset,16)-base14:].split(b"\0",1)[0]
            if not path.startswith(b"/") or len(path)>=64: raise ValueError(path_offset)
            f.write(path.ljust(64,b"\0"))
    kb_base,kb=overlay(rom,5)
    # Shift-JIS keyboard rows are ROM pointers. Keep offsets and bytes only.
    indices=struct.unpack_from("<50I",kb,0x021b1abc-kb_base)
    with Path("build/keyboard.bin").open("wb") as f:
        for a in indices:
            if not kb_base<=a<0x021b19f4: raise ValueError(hex(a))
            t=kb[a-kb_base:0x021b19f4-kb_base].split(b"\0",1)[0]
            if len(t)%2 or len(t)>=128: raise ValueError(len(t))
            f.write(t.ljust(128,b"\0"))
    # Three choice tables, each with a header and four (x,y,w,h) records.
    layout=ov[0x021b56b4-addr:0x021b572c-addr]
    if len(layout)!=120: raise ValueError("choice layout")
    Path("build/choice.bin").write_bytes(layout)
    masks=[]
    for address in struct.unpack_from("<6I",ov,0x021b569c-addr):
        path=ov[address-addr:].split(b"\0",1)[0]
        if not path.lower().startswith(b"/bustup/") or len(path)>=64: raise ValueError(path)
        masks.append(path.ljust(64,b"\0"))
        paths.append("Bustup/"+path.decode().split("/")[-1])
    # General story resources. Only validated Nitro files are indexed here.
    paths+=["Bustup/"+n for n in read_file(rom,"Bustup",True)
            if re.fullmatch(r"bu[0-9]{3}\.LZ(ncer|nanr|ncgr|nclr)",n)]
    paths+=["BustupBG/"+n for n in read_file(rom,"BustupBG",True)
            if re.fullmatch(r"b_bg[0-9]{2}(_[abc])?\.LZ5bg",n)]
    paths=list(dict.fromkeys(paths))
    for directory in ("CharaMake","CharaMake/hair","CharaMake/face","CharaMake/disc","CharaMake/wear"):
        paths.extend(directory+"/"+item for item in read_file(rom,directory,True))
    paths+=["font/fw_r1212a.bin","bin/CARD_IntID.bin","card/CARD_5tx128_idx.bin"]
    paths+=["bin/"+n+"_F.bin" for n in ("CARD_Indx","CARD_Name","CARD_Sort","DLG_Indx","DLG_Text")]
    paths+=["duel2d/"+kind+"_icons.LZ5bg" for kind in ("type","attr","icon")]
    paths+=["bin/PACK_IndxFRA.bin","bin/PACK_NameFRA.bin"]
    if len(paths)>2048: raise ValueError(len(paths))
    with Path("build/card.bin").open("wb") as f:
        f.write(struct.pack("<4sI",b"NFS2",len(paths)))
        for path in paths:
            start,end=read_file(rom,path,location=True)
            if len(path)>=64 or start>=end: raise ValueError(path)
            f.write(struct.pack("<64sII",path.encode(),start,end-start))
            f.write(rom[start:end])
    with Path("build/event.bin").open("wb") as f:
        f.write(b"EV03"+b"".join(masks))
        f.write(arm9[off:off+4096*4])
        f.write(arm9[0x20b4748-base:0x20b4768-base])
        for i in range(54):
            pos=0x21b69c4-addr+260*i
            f.write(bytes([word(ov,pos+256)]))

def sound_ranges(rom,read_file,word,*,timing=None,directory=Path("build")):
    """Resolve type 3 single-instrument SDAT requests. Keep lengths only."""
    head=read_file(rom,"sound/ds_data_hed.sdat")
    data=read_file(rom,"sound/sound_data.sdat")
    # 02034d58 reads the 20-byte prefix before reading the table.
    table=20+word(head,12)+word(head,16)
    info,fat=word(data,24),word(data,32)
    def half(b,pos):
        return struct.unpack_from("<H",b,pos)[0]
    def entry(kind,i):
        base=info+word(data,info+8+4*kind)
        if i>=word(data,base): raise ValueError((kind,i))
        return info+word(data,base+4+4*i)
    def file(pos):
        return word(data,fat+12+16*half(data,pos))
    def length(pos):
        if head[pos+1]&15!=3: return 0
        bank=entry(2,half(head,pos+4))
        sb=file(bank)
        if word(data,sb+56)!=1 or data[sb+60]!=1: return 0
        inst=sb+(word(data,sb+60)>>8)
        index,slot=struct.unpack_from("<HH",data,inst)
        if slot>=4: return 0
        wa=file(entry(3,half(data,bank+4+2*slot)))
        count=word(data,wa+56)
        if index>=count: raise ValueError(index)
        end=word(data,wa+64+4*index) if index+1<count else word(data,wa+8)
        start=word(data,wa+60+4*index)
        if timing is not None:
            fmt,loop,rate,timer,prefix,words=struct.unpack_from("<BBHHHI",data,wa+start)
            if fmt==2 and not loop and prefix==1 and timer and words and (prefix+words)*4+12<=end-start:
                timing[(pos-table)//12]=(timer,words*8)
        return end-start
    sizes=[length(i) for i in range(table,len(head)-11,12)]
    if timing is not None: return
    with (directory/"sfx.bin").open("wb") as f:
        f.write(struct.pack("<I",len(sizes)))
        for size in sizes: f.write(struct.pack("<I",size))
