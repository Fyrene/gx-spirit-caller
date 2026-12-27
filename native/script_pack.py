"""Prepare private EUR script data. No generated sources or native addresses."""
import hashlib
from pathlib import Path
import struct
import zlib


def write(path, buf, scripts, offsets, edges, ends, word, rom):
    def record(*words):
        return struct.pack('<'+'I'*len(words), *words)

    if len(scripts) not in (83, 87, 99, 101, 103):
        raise ValueError('script count')
    # The second symbol starts at byte 20 of model 64. Check every
    # non-null word in the seven reference columns against the EUR map.
    for i in range(614):
        row = 0x020f0de0 + 44*i
        for j in range(7):
            site = row + 4*j
            target = word(site)
            if j >= 2 and not target:
                continue
            if not 0x020e65b0 <= target < 0x020f08ed or edges[site][1] != target:
                raise ValueError(f"model {i} reference outside name block at {site:x}")
            begin = offsets[target]
            limit = min(begin + 32, begin + 0x020f08ed - target)
            if not buf[begin] or 0 not in buf[begin:limit]:
                raise ValueError(f"model {i} invalid reference {site:x}")
    print("EUR checked 614 monster model descriptors")
    magic = {83:b'GXS2', 87:b'GXS3', 99:b'GXS4', 101:b'GXS5', 103:b'GXS6'}[len(scripts)]
    data = bytearray(magic) + record(len(buf), len(edges)) + buf
    for site, (owner, target) in sorted(edges.items()):
        data += record(offsets[owner]+site-owner, target, offsets[target])
    for count, parts in scripts:
        if not count <= len(parts) <= 128:
            raise ValueError('script size')
        data += record(count, len(parts))
        for addr, kind in parts:
            data += record(offsets[addr], kind)
    configs = 0x020cdd30
    if ends[configs]-configs != 17*44+4 or word(configs+17*44):
        raise ValueError('card configuration stride')
    data += record(offsets[configs])
    for key, tail in ((0x020ce1c0,8),(0x020df2a4,0),(0x020dcfc0,0)):
        count, remainder = divmod(ends[key]-key-tail,44)
        if remainder:
            raise ValueError('model input stride')
        for i in range(count):
            for j in range(7):
                site = key+i*44+j*4
                if j>=2 and not word(site):
                    continue
                owner, dst = edges[site]
                name = buf[offsets[dst]:offsets[dst]+ends[dst]-dst]
                if owner!=key or 0 not in name or not name[0] or (not j and not name.startswith(b'/effect/')):
                    raise ValueError(hex(site))
        data += record(offsets[key], count)
    data += record(*(word(address) for address in range(0x020be724, 0x020be754, 4)))
    # Card and camera rows are numeric records. Words at the end of
    # some rows resemble addresses, but the game reads component bytes.
    for address, count, stride, padding in ((0x020c8e84, 56, 36, 8),
                                           (0x020c9694, 614, 24, 4),
                                           (0x020c7b44, 614, 8, 4)):
        sentinel = address + count * stride
        if (word(address - 4) != count or word(sentinel) != 65535 or
                ends[address] != sentinel + stride + padding or
                any(word(site) for site in range(sentinel + stride, ends[address], 4))):
            raise ValueError("EUR card view table")
        keys = [word(a) & 65535 for a in range(address, sentinel, stride)]
        if keys != sorted(set(keys)):
            raise ValueError("Unsorted EUR card views")
        if address == 0x020c9694:
            model_keys = keys
        elif address == 0x020c7b44 and keys != model_keys:
            raise ValueError("Model and animation keys disagree")
        for site in range(address, sentinel + stride, 4):
            data += record(word(site))
    # Preserve the 24-byte rows. Resolve only the three timing references
    # per attack after checking them against the overlay relocation file.
    from overlay_data import overlay
    base, image = overlay(rom, 2)
    relocations = Path('../config/eur/arm9/overlays/ov002/relocs.txt').read_text()
    begin = 0x022cce28
    for row in range(begin, begin + 18 * 24, 24):
        for site in range(row + 12, row + 24, 4):
            target, = struct.unpack_from('<I', image, site - base)
            if not 0x022ccbdc <= target < 0x022ccc1c:
                raise ValueError(hex(target))
            if f'from:0x{site:08x} kind:load to:0x{target:08x} module:overlay(2)' not in relocations:
                raise ValueError(hex(site))
    data += image[begin - base:begin - base + 18 * 24]
    print('combat timing references', 18 * 3)
    path.write_bytes(data)
    print('bytes, commands, edges, parts, active headers, CRC', len(data), len(buf),
          len(edges), sum(len(p) for _,p in scripts), sum(bool(p) for _,p in scripts),
          hex(zlib.crc32(data)), scripts[-1])


if __name__ == '__main__':
    import sys
    import duel_scripts
    from overlay_data import backwards
    rom = Path(sys.argv[1]).read_bytes()
    if hashlib.sha1(rom).hexdigest() != Path('../gx-spirit-caller_eur.sha1').read_text().split()[0]:
        raise SystemExit('Wrong EUR dump')
    start, _, base, size = struct.unpack_from('<4I',rom,32)
    compressed = rom[start:start+size]
    extra, = struct.unpack_from('<I', compressed, size-4)
    image = backwards(compressed, size+extra)
    Path('build').mkdir(exist_ok=True)
    if len(sys.argv) == 2:
        duel_scripts.generate(image,base,rom,binary=Path('build/pc-scripts.bin'))
    elif len(sys.argv) == 4 and sys.argv[2] in ('--shop','--cards','--password','--credits'):
        target = Path(sys.argv[3])
        if target.exists():
            raise SystemExit('Choose a new private output file')
        duel_scripts.generate(image,base,rom,binary=target,shop=True,cards=sys.argv[2]!='--shop',
                              password=sys.argv[2] in ('--password','--credits'), credits=sys.argv[2]=='--credits')
    else:
        raise SystemExit('script_pack.py EUR.nds [--shop|--cards|--password|--credits new-file]')
