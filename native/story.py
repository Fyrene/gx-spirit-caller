"""Read EUR chapter BYSC records and resolve the localised dialogue and artwork."""
import struct


def story(rom, read_file, unpack, layer, sprite_cell, word):
    def read(name):
        return read_file(rom, name)

    def packed(name):
        return unpack(read(name))

    index = read("BSC/SCR_IndxFRA.bin")
    data = read("BSC/SCR_TextFRA.bin")
    names = read("bin/GAME_Text_F.bin")
    offsets = read("bin/GAME_Indx_F.bin")

    def string(n, people=False):
        blob, table = (names, offsets) if people else (data, index)
        return blob[word(table, n*4):word(table, n*4+4)].split(b"\0")[0]

    with open("build/story.bin", "wb") as out:
        out.write(b"BSC6")
        backgrounds = ("69", "67", "09_a", "66", "65_a", "02_a", "15_01_a", "17_a",
                       "27_a", "20_a", "16_00_a", "33_a", "68_a", "03", "06",
                       "05", "10_a", "21_a", "22_a", "23", "24_a", "25_a", "26_a",
                       "30", "31", "34_a", "37_a", "38_a", "40_a", "41_a", "43",
                       "47_a", "48_a", "49", "50_a", "59", "70", "110")
        actors = (1,2,3,4,5,6,7,8,9,12,13,14,15,17,19,24,25,30,37,38,45,48,52,
                  53,54,55,56,57,58,59,60,61,62,63,64,65,66,69,70,71,72,73,74,75,94,95)
        out.write(bytes(int(x.split("_")[0]) for x in backgrounds))
        out.write(bytes(actors))
        for bg in backgrounds:
            screen = [0]*49152
            layer(screen, packed(f"BustupBG/b_bg{bg}.LZ5bg"))
            out.write(struct.pack("<49152H", *screen))
        for actor in actors:
            prefix = "Bustup/bu055_e.LZ" if actor == 55 else f"Bustup/bu{actor:03}.LZ"
            cells, tiles, anim = (packed(prefix+part) for part in ("ncer", "ncgr", "nanr"))
            palette = struct.unpack_from("<256H", packed(prefix+"nclr"), 40)
            for expression in range(6):
                screen = [65535]*49152
                for part in range(3):
                    sequence = 24 + word(anim, 28) + (3*expression+part)*16
                    first = 24 + word(anim, 32) + word(anim, sequence+12)
                    cell = anim[24 + word(anim, 36) + word(anim, first)]
                    for pos, ink in enumerate(sprite_cell(cells, tiles, cell, 96)):
                        if ink:
                            screen[pos] = palette[ink]
                out.write(struct.pack("<49152H", *screen))
        for n in range(1, 3612):
            line = string(n-1)
            if len(line) >= 256:
                raise ValueError(n)
            out.write(line.ljust(256,b"\0"))
        for n in actors:
            name = string(1400+n, True)
            if len(name) >= 32:
                raise ValueError(n)
            out.write(name.ljust(32,b"\0"))
        files = read_file(rom,"BSC",listing=True)
        scripts = sorted((tuple(map(int,f[2:-5].split("_"))),f)
                         for f in files if f.startswith("CH") and f.endswith(".bysc"))
        code = bytearray()
        for key, name in scripts:
            raw = read("BSC/"+name)
            if not raw or len(raw)%12:
                raise ValueError(name)
            out.write(struct.pack("<5I",*key,len(code)//12,len(raw)//12))
            code.extend(raw)
        if len(scripts)!=317 or len(code)!=52738*12:
            raise ValueError("Unexpected chapter directory")
        out.write(code)
