"""Private room hotspot, Academy, and title assets."""
import struct


def room(rom, read_file, unpack, layer, sprite_cell, word):
    def read(name):
        return read_file(rom, name)

    def packed(name):
        return unpack(read(name))

    with open("build/room.bin","wb") as out:
        out.write(b"ROM1")
        for stem in ("BustupBG/b_bg16_00_a", "MyRoom/b_bg16_u_a", "Map/Academy_Ue",
                     "Academia/Academy_Sita","BustupBG/b_bg08","BustupBG/b_bg04_a","BustupBG/b_bg03"):
            screen=[0]*49152
            layer(screen,packed(stem+".LZ5bg"))
            out.write(struct.pack("<49152H",*screen))
        hit=packed("MyRoom/RoomAtari.LZ5bg")
        pos=16+word(hit,20)+28+1536
        out.write(hit[pos:pos+24576])
        cells,tiles=(packed("Title/StartObj_F.LZ"+s) for s in ("ncer","ncgr"))
        for i in range(4):
            out.write(sprite_cell(cells, tiles, i, 88 if i<2 else 136))
        index, text = read("bin/GAME_Indx_F.bin"),read("bin/GAME_Text_F.bin")
        for key in (*range(0x515,0x525),*range(0x709,0x70f)):
            value=text[word(index,key*4):word(index,key*4+4)].split(b"\0")[0]
            if len(value)>=128:
                raise ValueError(key)
            out.write(value.ljust(128,b"\0"))
