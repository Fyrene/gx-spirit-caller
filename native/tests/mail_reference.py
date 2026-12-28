"""Independent EUR Continue observation, using only a disposable device."""
import ctypes
import os
from pathlib import Path
import sys
import tempfile
import numpy as np
from compare import START, reference


def capture(rom, source, inputs, out, *, lessons=False, pda=False, closet=False, deck=False,
            deck_save=False, menus=False, deck_play=False, password=False, password_save=False,
            story=False, victory=False, rewards=False, night=False, exam=False):
    victory = victory or rewards
    deck_play = deck_play or victory
    deck = deck or deck_save
    password = password or password_save
    raw = source.read_bytes()
    blank = Path("build/reference/empty-eur.dsv").read_bytes()
    if len(raw) != 0x40000 or raw[:10] != b'YuGiOhSS\x20\0' or not blank.endswith(b'|-DESMUME SAVE-|'):
        raise ValueError("expected a formatted EUR test device and a DSV footer")
    keys = list(map(int, inputs.read_text().split()))
    events = {START+i:(pad,0,0,0) for i,pad in enumerate(keys) if pad}
    out.mkdir()
    rows, seen = [], set()

    random_states = []
    queue = []
    def observe(tick, core):
        t = tick - START
        if deck_play and not rewards and t < -7:
            ram = core.retro_get_memory_data(2)
            if not ram or core.retro_get_memory_size(2) < 0x104c20:
                raise ValueError("EUR boot state unavailable")
            mode = ctypes.c_uint32.from_address(ram+0x1040ac+0xb64).value
            if mode == 1:
                frame = ctypes.c_uint32.from_address(ram+0x1040e4).value
                with (out/'logos.bin').open('ab') as logos:
                    logos.write(frame.to_bytes(4,'little'))
                    logos.write(reference.frame().tobytes())
        if t < -7:
            return
        ram = core.retro_get_memory_data(2)
        if not ram or core.retro_get_memory_size(2) < 0x1d4800:
            raise ValueError("EUR main memory unavailable")
        if deck and core.retro_get_memory_size(2) < 0x25cb50:
            raise ValueError("EUR deck storage unavailable")
        if menus and core.retro_get_memory_size(2) < 0x25dc88:
            raise ValueError("EUR card menus unavailable")
        if deck_play and core.retro_get_memory_size(2) < 0x2cf16c+0x1dc0:
            raise ValueError("EUR duel storage unavailable")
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
                if t == 1010:
                    # Same post-frame observation as card_menus.py. Do not
                    # follow any DS pointer without checking main RAM bounds.
                    (out/'menu-store.bin').write_bytes(ctypes.string_at(ram+0x24f448,0xca88))
                    if mode == 18:
                        def offset(pointer,size):
                            index=pointer-0x02000000
                            if not 0 <= index <= core.retro_get_memory_size(2)-size:
                                raise ValueError('EUR card table outside main RAM')
                            return index
                        table=offset(word(0x19a93c),0x34)
                        count=word(0xb4768)
                        if count!=1460:
                            raise ValueError('unexpected EUR table count')
                        props=offset(word(table+0x30),8*count+4)
                        # Sample mapped DS RAM, never index a host card array past its end.
                        extra=word(props+8*count)&8191
                        limits={word(0xbe820+i*4)&65535:word(0xbe820+i*4)>>16 for i in range(98)}
                        (out/'limit-tail.txt').write_text(f'{count} {extra} {limits.get(extra,3)}\n')
                recipe, pack, page = 0x25cbb8, 0x25dc34, 0x25c4dc
                counts = ctypes.string_at(ram+0x24f448+0x816a, 8)
                values = (word(recipe+0x68), word(recipe+0x64), word(pack+0x50),
                          word(pack+0x48), word(page+0x7c), word(page+0x40), word(page+0x50),
                          *np.frombuffer(counts, dtype='<u2'))
            row = (t, word(0x1040e4), mode, *values)
        if deck_play:
            random_states.append((t,word(0x1040e4),word(0x102c64),word(0x102c68)))
            base = 0x2cf16c
            # Ov002Duel, Ov002Player and Ov002Slot from game/ov002_duel.h.
            values = (0,)*24
            if mode == 52:
                if os.getenv("GX_TEST_QUEUE"):
                    q, m = 0x2ce950, 0x2d1b7c
                    queue.append((word(0x1040e4), word(q) & 65535, word(q) >> 16,
                                  word(q+0x808), word(q+0x80c), word(q+0x810),
                                  word(base+0x1d88), word(m+0xc54), word(m+0xc60), word(m+0xc64)))
                values = (*(word(base+offset) for offset in (
                    0x1cf0,0x1cec,0x1cf8,12,0,0x868,0x1d5c,0x1d74,0x1d78,0x1d64,0x1d7c)),
                    *(word(base+0x30+20*i) & 8191 for i in range(11)),
                    word(base+0x868+0x30+40) & 8191, word(base+0x10))
            elif mode == 4:
                # MapWork in EUR. Read positions and target before testing an encounter.
                m = 0x1d403c
                values = (*(word(m+offset) for offset in (0x21c,0x220,0x230,0x234)),
                          word(m+0x240) & 7, (word(m+0x258) >> 10) & 255, *(0,)*18)
                if t % 300 == 0:
                    for i in range(1,10):
                        p = 0x1d4660+40*i
                        if word(p+24) & 128:
                            print('person',t,'slot',i,'kind',word(p+8)&3,'id',(word(p+8)>>11)&255,
                                  'xy',word(p)>>12,word(p+4)>>12,flush=True)
            row = (t, word(0x1040e4), mode, *values)
        if password:
            keypad, display = 0x1adc54, 0x1adc00
            values = (0,)*11
            if mode == 32:
                values = (word(0x1adc94), word(keypad+24), word(keypad+28),
                          word(keypad+32), word(keypad), word(keypad+36), word(keypad+40),
                          word(keypad+52), word(keypad+56), word(display), word(display+4))
            row = (t, word(0x1040e4), mode, *values, word(0x1059ac),
                   word(0x1067aa) & 65535, word(0x1067ac) & 65535)
        if victory and mode == 52:
            # EUR 022d11bc, shared offsets up to the first pointer field.
            menu = 0x2d11bc
            row += (*(word(menu+i) for i in (0, 4, 0x24, 0x28, 0x4c, 0x50, 0x54, 0x58)),
                    word(0x1059a0), word(0x1059ac))
        elif victory:
            row += (0,)*10
        if story or night:
            # SystemWork at EUR 02104f58. Signed place, time, chapter and part.
            work = 0x104f58
            place = ctypes.c_int8.from_address(ram+work+0x8d6).value
            row = (t, word(0x1040e4), mode, step, (word(work+0x8d0) >> 16) & 255,
                   place, word(work+0x91c), word(work+0x920))
            if exam:
                # Read only actual quiz storage and the result at scene exit.
                # Never follow the game's out-of-range NO_ANSWER index.
                q = 0x1ae0a8
                if core.retro_get_memory_size(2) < q+0xa4c:
                    raise ValueError("EUR quiz storage unavailable")
                choices = (ctypes.c_uint16 * 10).from_address(ram+q+0xa38)
                row += (word(0x1040ac+0x3c),)
                row += tuple(choices) if mode == 44 and step >= 3 else (-1,)*10
            if night:
                row += (word(work+0x8e0) & 1, word(0x10599c) >> 16,
                        word(0x1c7c8c+0x1f5c) if mode == 6 else 0)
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
                    if not rewards and tick >= START-7 and (not lessons or tick >= START+5500):
                        frames.write(image.tobytes())
        finally:
            os.chdir(previous)
        with (out/"device.bin").open("xb") as dest:
            dest.write(device.read_bytes()[:len(raw)])
    if queue:
        np.savetxt(out/'queue.txt', queue, fmt='%d')
    np.savetxt(out/"rows.txt", rows, fmt="%d")
    if night:
        if source.read_bytes() != raw or (out/'device.bin').read_bytes() != raw:
            raise ValueError('night encounter modified the save')
        if not any(r[2] == 6 and r[4] >= 192 and r[6:10] == (3, 3, 1, 4) for r in rows):
            raise ValueError('missing school level four night trigger')
        if rows[-1][2] != 52 or 4 in seen:
            raise ValueError('expected a duel directly from the dorm')
        return
    if story:
        if source.read_bytes() != raw or not {4, 6} <= seen:
            raise ValueError('expected map and room with untouched input')
        return
    if password:
        if password_save:
            if source.read_bytes()!=raw or 32 not in seen or rows[-1][2]!=6:
                raise ValueError('expected password then dorm')
            return
        if source.read_bytes() != raw or (out/'device.bin').read_bytes() != raw:
            raise ValueError("unexpected campaign save")
        if 32 not in seen or rows[-1][2] != 8:
            raise ValueError("expected password entry then Academy")
        return
    if deck_play:
        np.savetxt(out/'map-rng.txt',random_states,fmt='%d')
        if victory:
            if source.read_bytes() != raw or (out/'device.bin').read_bytes() == raw:
                raise ValueError('expected a new write only to the disposable device')
            if not {6, 4, 52} <= seen or rows[-1][2] != 6:
                raise ValueError('expected encounter and return to dorm')
            if not any(r[2] == 52 and r[7] > 0 and r[8] == 0 and r[3] == 9 for r in rows):
                raise ValueError('missing turn nine win')
            return
        if source.read_bytes() != raw or (out/'device.bin').read_bytes() != raw:
            raise ValueError("encounter modified save")
        if not {6,4} <= seen:
            raise ValueError("expected room and map")
        print("EUR duel entered:", 52 in seen, flush=True)
        return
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
                            ["--deck-save"], ["--card-menus"], ["--deck-play"], ["--password"],
                            ["--password-save"], ["--story"], ["--exam"], ["--victory"], ["--rewards"], ["--night"]):
        raise ValueError("unknown capture mode")
    capture(*(Path(v).resolve() for v in sys.argv[1:5]),
            lessons="--lessons" in sys.argv, pda="--pda" in sys.argv,
            closet="--closet" in sys.argv, deck="--deck" in sys.argv, deck_save="--deck-save" in sys.argv,
            menus="--card-menus" in sys.argv, deck_play="--deck-play" in sys.argv,
            exam="--exam" in sys.argv, story="--story" in sys.argv or "--exam" in sys.argv,
            victory="--victory" in sys.argv,
            rewards="--rewards" in sys.argv, night="--night" in sys.argv,
            password="--password" in sys.argv, password_save="--password-save" in sys.argv)
