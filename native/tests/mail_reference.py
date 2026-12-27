"""Independent EUR Continue observation, using only a disposable device."""
import ctypes
import os
from pathlib import Path
import sys
import tempfile
import numpy as np
from compare import START, reference


def capture(rom, source, inputs, out, *, lessons=False, pda=False, closet=False, deck=False,
            deck_save=False, menus=False):
    deck = deck or deck_save
    raw = source.read_bytes()
    blank = Path("build/reference/empty-eur.dsv").read_bytes()
    if len(raw) != 0x40000 or raw[:10] != b'YuGiOhSS\x20\0' or not blank.endswith(b'|-DESMUME SAVE-|'):
        raise ValueError("expected a formatted EUR test device and a DSV footer")
    keys = list(map(int, inputs.read_text().split()))
    events = {START+i:(pad,0,0,0) for i,pad in enumerate(keys) if pad}
    out.mkdir()
    rows, seen = [], set()

    def observe(tick, core):
        t = tick - START
        if t < -7:
            return
        ram = core.retro_get_memory_data(2)
        if not ram or core.retro_get_memory_size(2) < 0x1d4800:
            raise ValueError("EUR main memory unavailable")
        if deck and core.retro_get_memory_size(2) < 0x25cb50:
            raise ValueError("EUR deck storage unavailable")
        if menus and core.retro_get_memory_size(2) < 0x25dc88:
            raise ValueError("EUR card menus unavailable")
        def word(a):
            return ctypes.c_uint32.from_address(ram+a).value
        mode, step = word(0x1040ac+0xb64), word(0x1040ac+0xb6c)
        if deck and t == len(keys)-1 and mode == 10:
            # Only the pointer-free prefix of the EUR card store.
            (out/'store.bin').write_bytes(ctypes.string_at(ram+0x24f448, 0xca88))
        page = word(0x1b5e44) if mode == 30 and 1 <= step <= 5 else 0
        ring = ctypes.string_at(ram+0x106810, 500)
        row = (t, word(0x1040e4), mode, step, page, word(0x104f3c), word(0xc3f50),
               ring[16], ring[10], ring[4])
        if lessons:
            # EUR ov010 BSS, SharedState.duelStep and ov002 duel state.
            stage = word(0x1040ac+0xba0)
            page = 0
            if 1 <= step <= 5 and stage != 3 and mode in (26, 28):
                page = word(0x1b9264 if mode == 26 else 0x1b9890)
            duel = 0x2cf16c
            board = (word(duel+0x1cf0), word(duel+0x1cf8), word(duel),
                     word(duel+0x868), word(duel+12)) if mode == 28 and stage == 3 else (0,)*5
            row = (t, word(0x1040e4), mode, step, page, stage, *board)
        if pda:
            values = (0,)*10
            if mode == 50:
                base = 0x1b5e70
                index = word(base+12) + word(base+16)
                place = visible = 0
                if index < min(word(base+8), 88):
                    entry = base+20+index*12
                    visible, place = word(entry+4), word(entry+8) & 65535
                values = (word(0x1b5e20), word(base), word(base+8), word(base+0x434),
                          word(0x1b6908), ctypes.c_int32(word(0x1b690c)).value,
                          visible, place, word(0x1040f4), word(0x1b6928))
            row = (t, word(0x1040e4), mode, *values)
        if closet:
            values = (0,)*15
            if mode == 48:
                menu, choices, player = 0x1b8570, 0x1b8610, 0x1b8894
                outfit = word(player+0x1cc)
                values = (word(0x1b8520), word(menu), word(menu+4), word(menu+12),
                          word(0x1b8a9c+8), word(choices), word(choices+4),
                          word(choices+20), word(choices+16), word(choices+28),
                          outfit >> 16 & 255, outfit >> 24, word(player+0x1d0) & 65535,
                          word(player+0x1d4), word(0x104f4c+0xa64))
            row = (t, word(0x1040e4), mode, *values)
        if deck:
            values = (0,)*13
            if mode == 10:
                base = 0x25c4dc
                current = word(base+0x50)
                if current < 5:
                    view = base+0xa0+36*current
                    values = (word(0x1cf140), word(base+0x38), word(base+0x7c), current,
                              *(word(view+off) for off in (0,4,8,12,16,28,32)),
                              word(0x24f448+0x816a), word(0x24f448+0x816e))
            row = (t, word(0x1040e4), mode, *values)
        if menus:
            values = (0,)*11
            if mode in (16, 18, 20):
                recipe, pack, page = 0x25cbb8, 0x25dc34, 0x25c4dc
                counts = ctypes.string_at(ram+0x24f448+0x816a, 8)
                values = (word(recipe+0x68), word(recipe+0x64), word(pack+0x50),
                          word(pack+0x48), word(page+0x7c), word(page+0x40), word(page+0x50),
                          *np.frombuffer(counts, dtype='<u2'))
            row = (t, word(0x1040e4), mode, *values)
        if not rows or row[2:] != rows[-1][2:]:
            print(*row, flush=True)
        rows.append(row)
        seen.add(mode)

    previous = Path.cwd()
    with tempfile.TemporaryDirectory(dir="build") as scratch:
        root = Path(scratch).resolve()
        directory = root/"rom"
        directory.mkdir()
        device = root/"private-eur.dsv"
        device.write_bytes(raw + blank[len(raw):])
        try:
            with (out/"screens.bin").open("xb") as frames:
                for tick, image, _ in reference.capture(rom, START+len(keys), events, directory,
                                                       observe, continue_save=True):
                    if tick >= START-7 and (not lessons or tick >= START+5500):
                        frames.write(image.tobytes())
        finally:
            os.chdir(previous)
        with (out/"device.bin").open("xb") as dest:
            dest.write(device.read_bytes()[:len(raw)])
    np.savetxt(out/"rows.txt", rows, fmt="%d")
    if menus:
        if source.read_bytes() != raw or (out/'device.bin').read_bytes() != raw:
            raise ValueError("card menu modified save")
        if not seen.intersection({16, 18, 20}) or rows[-1][2] != 6:
            raise ValueError("expected card menu then room")
        return
    if deck_save:
        if source.read_bytes() != raw or not {6, 10} <= seen or rows[-1][2] != 6:
            raise ValueError("expected room, deck and return to room")
        return
    if deck:
        if source.read_bytes() != raw or 6 not in seen or rows[-1][2] != 10 or not (out/'store.bin').exists():
            raise ValueError("expected saved room then deck editor")
        return
    if lessons:
        if source.read_bytes() != raw or not {6, 8} <= seen or not {26, 28} & seen:
            raise ValueError("expected saved room, Academy, tutorial or puzzle")
        return
    required = 48 if closet else 50 if pda else 30
    if source.read_bytes() != raw or not {6,required} <= seen or rows[-1][2] != 6:
        raise ValueError(f"expected saved room, mode {required}, then room again")


if __name__ == "__main__":
    if sys.argv[5:] not in ([], ["--lessons"], ["--pda"], ["--closet"], ["--deck"],
                            ["--deck-save"], ["--card-menus"]):
        raise ValueError("unknown capture mode")
    capture(*(Path(v).resolve() for v in sys.argv[1:5]),
            lessons="--lessons" in sys.argv, pda="--pda" in sys.argv,
            closet="--closet" in sys.argv, deck="--deck" in sys.argv, deck_save="--deck-save" in sys.argv,
            menus="--card-menus" in sys.argv)
