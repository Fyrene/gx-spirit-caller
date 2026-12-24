"""Decode the EUR island, region picker and movement mask."""
import struct


def island(rom,read_file,unpack,word,pixel):
    def read(stem):
        return unpack(read_file(rom, "Map/"+stem+".LZ5bg"))

    def decode(stem,size,screen,mask=False):
        data=read(stem)
        bg=16+word(data,20)
        length=word(data,bg+12)
        if length!=2*(size//8)**2:
            raise ValueError(stem)
        bpp=8 if data[bg+8] else 4
        palette=struct.unpack_from("<%dH"%(1<<bpp),data,28)
        start=bg+28
        tiles=memoryview(data)[start+length:]
        for i,(entry,) in enumerate(struct.iter_unpack("<H",data[start:start+length])):
            tile=tiles[(entry&1023)*bpp*8:]
            top,left=divmod(i,size//8)
            for y in range(8):
                for x in range(8):
                    ink=pixel(tile,7-x if entry&1024 else x,7-y if entry&2048 else y,bpp)
                    if ink:
                        screen[(top*8+y)*size+left*8+x]=ink if mask else palette[ink]

    overview=[0x4ca3]*65536
    regions=("Tyuou","Nisi","Minami","Higasi","Kita")
    with open("build/island.bin","wb") as out:
        out.write(b"MAP1")
        for region in regions:
            decode("Sima_"+region,256,overview)
            screen=[0]*262144
            decode(region+"_Map",512,screen)
            out.write(struct.pack("<262144H",*screen))
        out.write(struct.pack("<65536H",*overview))
        picker=bytearray(65536)
        decode("Area_Atari",256,picker,True)
        out.write(picker)
        for region in regions:
            data=read(region+"_ArukiAtari"+("_2" if region=="Nisi" else ""))
            mask=struct.unpack_from("<1024H",data,16+word(data,20)+28)
            out.write(bytes(mask))
