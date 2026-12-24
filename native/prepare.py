"""Build private EUR title resources from a verified local dump."""
import hashlib
import struct
import sys
import wave
from pathlib import Path


def word(data, offset):
    return struct.unpack_from("<I", data, offset)[0]


def read_file(rom, path, listing=False, location=False, *, ignore_case=False):
    fnt, _, fat = struct.unpack_from("<III", rom, 64)
    folder = 0
    for part in path.split("/"):
        pos, index = struct.unpack_from("<IH", rom, fnt + folder * 8)
        pos += fnt
        while rom[pos]:
            size = rom[pos] & 127
            directory = rom[pos] & 128
            name = rom[pos + 1:pos + 1 + size]
            pos += 1 + size
            if name == part.encode() or (ignore_case and name.lower() == part.encode().lower()):
                if directory:
                    folder = word(rom, pos) & 4095
                    break
                start, end = struct.unpack_from("<II", rom, fat + index * 8)
                return (start,end) if location else rom[start:end]
            pos += 2 if directory else 0
            index += int(not directory)
        else:
            raise ValueError(path)
    if listing:
        pos = fnt + word(rom, fnt + folder * 8)
        files = []
        while rom[pos]:
            length = rom[pos] & 127
            directory = rom[pos] & 128
            if not directory:
                files.append(rom[pos+1:pos+1+length].decode("ascii"))
            pos += 1 + length + (2 if directory else 0)
        return files
    raise ValueError(path)


def unpack(data):
    if data[0] != 16:
        raise ValueError("Expected LZ10")
    size = word(data, 0) >> 8
    out = bytearray()
    stream = iter(data[4:])
    while len(out) < size:
        flags = next(stream)
        for bit in range(7, -1, -1):
            if len(out) >= size:
                break
            if flags & (1 << bit):
                pair = next(stream) * 256 + next(stream)
                for _ in range((pair >> 12) + 3):
                    out.append(out[-1 - (pair & 4095)])
            else:
                out.append(next(stream))
    return out[:size]


def pixel(tiles, x, y, bpp):
    index = y * 8 + x
    if bpp == 8:
        return tiles[index]
    return (tiles[index // 2] >> (4 * (index % 2))) & 15


def layer(screen, data):
    bg = 16 + word(data, 20)
    if data[bg:bg + 4] != b"BGDT" or word(data, bg + 12) != 1536:
        raise ValueError("Expected 32x24 tilemap")
    bpp = 8 if data[bg + 8] else 4
    tiles = memoryview(data)[bg + 28 + 1536:]
    for i, (entry,) in enumerate(struct.iter_unpack("<H", data[bg + 28:bg + 1564])):
        tile = tiles[(entry & 1023) * bpp * 8:]
        for y in range(8):
            for x in range(8):
                ink = pixel(tile, 7-x if entry & 1024 else x, 7-y if entry & 2048 else y, bpp)
                if ink:
                    screen[(i // 32 * 8 + y) * 256 + i % 32 * 8 + x] = word(data, 28 + 2 * ink) & 65535


def sprite_cell(cells, tiles, index, centre):
    objects = 48 + 8 * cells[24]
    bpp = 8 if tiles[28] == 4 else 4
    stride = 32 << cells[32]
    tiles = memoryview(tiles)
    ink = bytearray(256 * 192)
    count, _, offset = struct.unpack_from("<HHI", cells, 48 + index * 8)
    sizes = ((8, 8), (16, 16), (32, 32), (64, 64)), ((16, 8), (32, 8), (32, 16), (64, 32)), ((8, 16), (8, 32), (16, 32), (32, 64))
    for i in reversed(range(count)):
        a, b, c = struct.unpack_from("<HHH", cells, objects + offset + i * 6)
        w, h = sizes[a >> 14][b >> 14]
        left = 128 + ((b + 256) % 512 - 256)
        top = centre + ((a + 128) % 256 - 128)
        for y in range(h):
            for x in range(w):
                tile = (c & 1023) * stride + (y // 8 * (w // 8) + x // 8) * 8 * bpp
                n = pixel(tiles[48 + tile:], x % 8, y % 8, bpp)
                if n and 0 <= top+y < 192 and 0 <= left+x < 256:
                    ink[(top + y) * 256 + left + x] = n
    return ink


def opening(data):
    def stream(table):
        base = word(data, table)
        return base + word(data, base + word(data, base + 36) + 4 + 8 * 4)

    if data[stream(16):][:4] != b"OP1\0":
        raise ValueError("Missing OP1")
    file_id = word(data, stream(24)) & 65535
    song = data[word(data, word(data, 32) + 12 + file_id * 16):]
    if song[24:27] != bytes([0, 0, 2]) or word(song, 44) != 1:
        raise ValueError("Expected single-block signed PCM8 stereo")
    samples, start = word(song, 36), word(song, 40)
    audio = bytearray(2 * samples)
    for channel in range(2):
        audio[channel::2] = song[start:start + samples]
        start += samples
    with wave.open("build/opening.wav", "wb") as wav:
        wav.setparams((2, 1, word(song, 28) & 65535, samples, "NONE", ""))
        wav.writeframes(audio.translate(bytes(i ^ 128 for i in range(256))))


def main(path):
    rom = Path(path).read_bytes()
    if hashlib.sha1(rom).hexdigest() != Path("../gx-spirit-caller_eur.sha1").read_text().split()[0]:
        sys.exit("Wrong dump. Expected original AYXP EUR.")
    Path("build").mkdir(exist_ok=True)

    from overlay_data import map_tables
    map_tables(rom)
    from duel_data import pack
    pack(rom)
    from duel import duel
    duel(rom, read_file, unpack, layer, word)
    from island import island
    island(rom,read_file,unpack,word,pixel)
    from room import room
    room(rom, read_file, unpack, layer, sprite_cell, word)
    from story import story
    story(rom, read_file, unpack, layer, sprite_cell, word)
    from character import character
    character(rom, read_file, unpack, layer, sprite_cell)
    opening(read_file(rom, "sound/sound_data.sdat"))
    from title import title_pack
    title_pack(rom,read_file,unpack,word)
    print("AYXP verified, private resources ready")


if __name__ == "__main__":
    main(sys.argv[1])
