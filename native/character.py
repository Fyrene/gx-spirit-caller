"""Private resources for character creation and the opening deck."""
import struct


def character(rom, read_file, unpack, layer, sprite_cell):
    def read(path):
        return read_file(rom, path)

    def packed(path):
        return unpack(read(path))

    def text(index, data, n, size):
        start = struct.unpack_from("<I", index, n * 4)[0]
        value = data[start:].split(b"\0", 1)[0]
        if len(value) >= size:
            raise ValueError(f"Oversized text {n}")
        return value.ljust(size, b"\0")

    with open("build/character.bin", "wb") as out:
        out.write(b"CHR2")
        for name in ("Name/bg_ue", "Name/bg", "CharaMake/CharaMake_Ue", "CharaMake/bg"):
            screen = [0] * 49152
            layer(screen, packed(name + ".LZ5bg"))
            out.write(struct.pack("<49152H", *screen))
        for kind, count in (("face", 10), ("hair", 10), ("wear", 1), ("disk", 1)):
            directory = "disc" if kind == "disk" else kind
            for number in range(1, count + 1):
                prefix = f"CharaMake/{directory}/{kind}{number:02}.LZ"
                cells, tiles = packed(prefix + "ncer"), packed(prefix + "ncgr")
                palette = struct.unpack_from("<256H", packed(prefix + "nclr"), 40)
                for index in range(2 if kind == "hair" else 1):
                    ink = sprite_cell(cells, tiles, index, 96)
                    rgb = [palette[i] if i else 65535 for i in ink]
                    out.write(struct.pack("<49152H", *rgb))
        out.write(packed("LCFont/lc_latin12.LZbin"))
        index, data = read("bin/GAME_Indx_F.bin"), read("bin/GAME_Text_F.bin")
        for key in (29, 30, 41, 1701, 1702, 1703, 1704):
            out.write(text(index, data, key, 32))
        deck = read("deck/default.ydc")
        if len(deck) != 94 or struct.unpack_from("<H", deck, 8)[0] != 40 or any(deck[90:]):
            raise ValueError("Unexpected starter deck")
        out.write(deck.ljust(96, b"\0"))
        ids = read("bin/CARD_IntID.bin")
        index, data = read("bin/CARD_Indx_F.bin"), read("bin/CARD_Name_F.bin")
        for card in struct.unpack_from("<40H", deck, 10):
            internal = struct.unpack_from("<H", ids, (card - 4000) * 2)[0]
            out.write(text(index, data, internal * 2, 80))
        out.write(ids)
