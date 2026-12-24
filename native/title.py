"""Private decompressed files for the title scene, preserving Nitro file formats."""
import struct
import wave


def title_pack(rom,read_file,unpack,word):
    files={}
    for stem in ("GX_1_E","SC_1_E","GX_2_E","SC_2_E","Title_E","MaruC_E","UeGamen","SitaGamen"):
        path="Title/"+stem+".LZ5bg"
        files[path]=unpack(read_file(rom,path))
    for suffix in ("Door","Disk","Chest","Bed","Pda","Pc"):
        path=f"MyRoom/High_{suffix}.LZ5bg"
        files[path]=unpack(read_file(rom,path))
    for stem in ("StartObj_F","Uzu_E"):
        for suffix in ("ncgr","nclr","nanr","ncer"):
            path="Title/"+stem+".LZ"+suffix
            files[path]=unpack(read_file(rom,path))
    from overlay_data import sprite_files
    files.update(sprite_files(rom,read_file,unpack))
    from events import events
    events(rom,read_file,unpack,word,files)
    index=read_file(rom,"bin/GAME_Indx_F.bin")
    text=read_file(rom,"bin/GAME_Text_F.bin")
    for n in (45,802,803):
        files[f"text/{n}"]=text[word(index,4*n):word(index,4*n+4)].split(b"\0")[0]+b"\0"
    for n in (12,14):
        files[f"font/{n}"]=read_file(rom,f"font/fw_r{n}{n}l.bin")
    with wave.open("build/opening.wav","rb") as wav:
        frames=wav.getnframes()*60//wav.getframerate()
    with open("build/title.bin","wb") as out:
        out.write(struct.pack("<4sII",b"G2D5",len(files),frames))
        for name,data in files.items():
            out.write(struct.pack("<48sI",name.encode(),len(data)))
            out.write(data)
