"""Generate native duel resources. Keep texture blocks compressed until display."""
import struct


def duel(rom, read_file, unpack, layer, word):
    def read(name):
        return read_file(rom, name)

    with open("build/duel.bin","wb") as out:
        out.write(b"DUE2")
        for suffix in ("Da","Db","Dc"):
            screen=[65535]*49152
            layer(screen,unpack(read("duel2d/field/Feald01_"+suffix+".LZ5bg")))
            out.write(struct.pack("<49152H",*screen))
        # Guided mode currently supports the main 40 cards only.
        decks = {}
        for file in sorted(read_file(rom, "deck", listing=True)):
            if not (file.startswith("SS") and file.endswith(".ydc")):
                continue
            raw=read("deck/"+file)
            if raw[8:10]==b"\x28\x00":
                decks.setdefault(int(file[2:4]),raw[10:90])
        for actor in range(96):
            out.write(decks.get(actor,bytes(80)))
        out.write(read("bin/CARD_Prop.bin"))
        index=read("bin/CARD_Indx_F.bin")
        names=read("bin/CARD_Name_F.bin")
        for n in range(1460):
            name=names[word(index,8*n):word(index,8*n+8)].split(b"\0")[0]
            if len(name)>95:
                raise ValueError(n)
            out.write(name.ljust(96,b"\0"))
        offsets=read("card/CARD_5tx128_idx.bin")
        textures=read("card/CARD_5tx128.bin")
        for n in range(1460):
            record=textures[word(offsets,4*n):word(offsets,4*n+4)]
            block=16+word(record,20)
            if record[block:block+4]!=b"IMGE" or word(record,block+16)!=6144 or block>8220:
                raise ValueError(f"Unknown texture {n}")
            out.write(record[28:block].ljust(8192,b"\0"))
            out.write(record[block+20:block+20+6144])
