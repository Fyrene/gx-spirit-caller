"""Solo progression from generation 27. Only the campaign test binary accelerates wins."""
from pathlib import Path
import os
import struct
import sys
from chapter_four import encounters, replay_save, save, travel

# Controller movements for successive encounters. Each row is a new day.
MOVES = {
    28: [(1700, 27, 36, 80, 64), (7100, 11, 37, 160, 32), (12100, 1, 37, 160, 128),
         (17100, 32, 64, 80, 64), (22100, 1, 48, 96, 32)],
    29: [(11000, 1, 69, 96, 64), (16000, 21, 43, 160, 32), (21000, 32, 33, 80, 64),
         (26000, 27, 91, 160, 128), (31000, 1, 64, 96, 64)],
    30: [(5200, 27, 32, 96, 32), (10200, 11, 37, 80, 64), (15213, 16, 32, 144, 128),
         (20213, 1, 37, 80, 64), (25213, 43, 80, 160, 128)],
    31: [(5200, 16, 69, 80, 64), (10200, 48, 80, 160, 128),
         (15200, 43, 64, 80, 64), (20200, 37, 64, 160, 32)],
    32: [(5200, 21, 64, 80, 64), (10200, 53, 75, 160, 128),
         (15200, 43, 64, 80, 64), (20200, 37, 64, 160, 32)],
    33: [(5200, 21, 64, 80, 64), (10200, 21, 32, 160, 128), (15213, 1, 43, 160, 32),
         (20213, 1, 48, 96, 64), (25213, 1, 53, 160, 128)],
    34: [(2500, 7, 37, 144, 16), (7500, 16, 48, 160, 128), (12500, 21, 37, 96, 64),
         (17500, 16, 32, 80, 64), (22500, 1, 37, 96, 32), (27500, 32, 37, 144, 128),
         (32500, 21, 32, 96, 32), (37500, 1, 37, 96, 64), (42500, 5, 53, 160, 128),
         (47500, 5, 43, 96, 64), (52500, 11, 48, 144, 128)],
}

# Frames, chapter, part, level, experience, DP, wins in records 2, 65 and 66.
CHECKS = {
    28: (29000, 13, 1, 6, 1042, 18072, 15, 9, 4),
    29: (37800, 13, 1, 7, 392, 23368, 17, 11, 5),
    30: (32000, 13, 1, 7, 782, 25108, 17, 14, 7),
    31: (27000, 13, 1, 7, 1094, 26358, 17, 16, 9),
    32: (27000, 13, 1, 8, 182, 29908, 17, 17, 12),
    33: (32000, 13, 1, 8, 572, 31648, 17, 20, 14),
    34: (69500, 13, 3, 9, 58, 40576, 21, 24, 17),
    35: (17100, 13, 4, 9, 58, 40576, 21, 24, 17),
    36: (20800, 14, 1, 9, 196, 40782, 21, 24, 17),
    37: (20600, 14, 3, 9, 196, 40782, 21, 24, 17),
    38: (22500, 14, 6, 9, 196, 40782, 21, 24, 17),
    39: (10600, 15, 1, 9, 334, 40958, 21, 24, 17),
    40: (13600, 15, 1, 9, 334, 40958, 21, 24, 17),
    41: (13600, 15, 1, 9, 334, 40958, 21, 24, 17),
    42: (19400, 15, 2, 9, 440, 41102, 21, 24, 17),
    43: (30800, 15, 2, 9, 440, 41102, 21, 24, 17),
    44: (26600, 16, 2, 9, 566, 41266, 21, 24, 17),
    45: (23100, 17, 1, 9, 672, 41410, 21, 24, 17),
    46: (18900, 17, 3, 9, 672, 41410, 21, 24, 17),
    47: (12700, 17, 4, 9, 818, 41624, 21, 24, 17),
}


def titan():
    keys = {530: 1, 600: 1, 990: 16, 1020: 1, 1300: 2, 1430: 64, 1470: 1, 1500: 1}
    keys.update(dict.fromkeys(range(2100, 2103), 144))
    keys.update(dict.fromkeys(range(2103, 2142), 16))
    keys.update({2220: 1, 2240: 1})
    keys.update(dict.fromkeys(range(2500, 8300, 80), 1))
    return keys


def after_titan(keys, seq):
    if seq == 47:
        keys[1020] = 1
        encounters(keys, [(1500, 17, 44, 80, 16)])
        keys.update(dict.fromkeys(range(6400, 10300, 80), 1))
        save(keys, 14000)
        return
    if seq == 39:
        # The newly opened fourth Academy destination.
        keys[1020] = 1
        travel(keys, 1300, 1, False)
        keys.update(dict.fromkeys(range(1900, 1956), 80))
        keys.update(dict.fromkeys(range(1956, 1966), 16))
        keys.update({2020: 1, 2040: 1, 2380: 1, 2462: 1, 2690: 128,
                     2720: 128, 2750: 128, 2780: 1})
        keys.update(dict.fromkeys(range(3080, 7370, 82), 1))
        keys.update({7600: 2, 7850: 2, 8100: 2})
        save(keys, 16100)
        return
    keys.update({1006: 16, 1022: 1, 1096: 128, 1125: 1})
    keys.update(dict.fromkeys(range(1220, 1690 if seq == 43 else 2010, 90), 1))
    if seq == 43:
        keys.update({1960: 32, 1990: 1})
        for start in (2450, 17500):
            travel(keys, start, 24, False)
            t = start + 11300
            keys.update({t: 1, t+20: 128, t+40: 128, t+60: 1})
            if start == 2450:
                keys.update({t+310: 16, t+326: 16, t+342: 1, t+416: 128, t+445: 1,
                             t+1260: 32, t+1290: 1})
                keys.update(dict.fromkeys(range(t+540, t+1020, 90), 1))
        save(keys, -4200, True)
        return
    keys.update({2470: 16, 2500: 1})
    if seq == 38:
        keys.update(dict.fromkeys(range(2690, 3600, 72), 1))
        keys[4068] = 2
        keys.update(dict.fromkeys(range(4128, 4600, 24), 1))
        keys.update(dict.fromkeys(range(4700, 13300, 82), 1))
        keys[13500] = 2
        travel(keys, 13900, 14)
        save(keys, 4200)
    elif seq == 46:
        keys.update(dict.fromkeys(range(2690, 6440, 72), 1))
        keys[6780] = 2
        travel(keys, 7200, 14)
        keys.update({13800: 1, 13820: 128, 13840: 128, 13860: 1})
        keys.update(dict.fromkeys(range(14200, 17300, 80), 1))
        save(keys, 7800, True)
    elif seq == 44:
        keys.update(dict.fromkeys(range(2690, 9350, 48), 1))
        keys.update(dict.fromkeys(range(9500, 11800, 82), 1))
        keys.update({12000: 2, 12300: 2, 12500: 128, 12540: 1, 12570: 1})
        encounters(keys, [(13300, 6, 18, 144, 16)])
        keys.update({18300: 2, 18700: 2, 18830: 32, 18870: 1, 18900: 1})
        travel(keys, 19200, 12, False)
        save(keys, 100)
    else:
        keys.update(dict.fromkeys(range(2690, 3130, 72), 1))
        keys.update({3850: 2, 4100: 2, 4350: 16 if seq == 42 else 32, 4400: 1, 4430: 1})
        if seq == 42:
            encounters(keys, [(5400, 3, 57, 160, 128)])
            keys.update(dict.fromkeys(range(10200, 11690, 80), 1))
            keys[12000] = 2
            travel(keys, 12700, 10)
            save(keys, 7300)
        elif seq in (40, 41, 45):
            travel(keys, 5000, 14, False)
            if seq == 45:
                keys.update(dict.fromkeys(range(11500, 11583), 32))
                keys.update(dict.fromkeys(range(11610, 11614), 128))
                keys.update({11683: 1, 11703: 1, 20300: 2})
                keys.update(dict.fromkeys(range(11963, 20100, 75), 1))
            save(keys, 3600 if seq == 45 else 13100)
        else:
            raise ValueError(seq)


def route(seq):
    keys = {530: 1, 600: 1, 990: 16}
    if seq >= 38:
        after_titan(keys, seq)
    elif seq == 36:
        keys = titan()
        keys.update(dict.fromkeys(range(2500, 18600, 80), 1))
        save(keys, 5900)
    elif seq == 28:
        keys[1020] = 1
    else:
        keys.update({1006: 16, 1022: 1, 1096: 128, 1125: 1})
        keys.update(dict.fromkeys(range(1220, 1690 if seq in (34, 35) else 2010, 90), 1))
        if seq in (34, 35):
            keys.update({1960: 32, 1990: 1})
        elif seq == 37:
            keys.update({2470: 16, 2500: 1, 11600: 2})
            keys.update(dict.fromkeys(range(2690, 9350, 48), 1))
            keys.update(dict.fromkeys(range(9500, 11200, 82), 1))
            travel(keys, 12000, 14)
            save(keys, 6100)
        elif seq == 29:
            keys.update({2470: 16, 2500: 1, 9600: 2, 9900: 2, 10030: 32, 10070: 1, 10100: 1})
            keys.update(dict.fromkeys(range(2690, 9350, 48), 1))
        else:
            keys.update({2470: 16, 2500: 1, 3850: 2, 4100: 2, 4350: 32, 4400: 1, 4430: 1})
            keys.update(dict.fromkeys(range(2690, 3130, 72), 1))
    encounters(keys, MOVES.get(seq, []))
    if seq <= 33:
        save(keys, [-2250, -11100, -5350, -350, -350, -5350][seq-28])
    elif seq == 34:
        keys.update({57600: 1, 57620: 128, 57640: 128, 57660: 1})
        keys.update(dict.fromkeys(range(58000, 66000, 82), 1))
        save(keys, -41600)  # first presses still in the dialogue
        save(keys, -42800)
    elif seq == 35:
        travel(keys, 2450, 24, False)
        keys.update({14000: 1, 14020: 128, 14040: 128, 14060: 1})
        keys.update(dict.fromkeys(range(14400, 15400, 85), 1))
        save(keys, 9600, True)
    return ''.join(f'{keys.get(i, 0)}\n' for i in range(CHECKS[seq][0])).encode()


def replay(rom, source, folder, seq, verify):
    outcomes = len(MOVES.get(seq, [])) + int(seq in (36, 38, 39, 42, 44, 45, 47))
    log, data = replay_save(rom, source, folder, seq, verify, route(seq), outcomes)
    stats = tuple(sum(v.bit_count() for v in data[j:j+40]) for j in (0x1ab8, 0x1ae0))
    result = (struct.unpack_from('<II', data, 0x928) + struct.unpack_from('<HI8xI', data, 0xa52)
              + tuple(data[32+24*(i-1)] for i in (2, 65, 66)))
    exam = {28: (10, 2), 37: (30, 7)}.get(seq, (20, 5))
    if seq >= 38:
        exam = (30, 7) if seq < 44 else (40, 13)
        wins = tuple(data[32+24*(i-1)] for i in (37, 3, 5, 4))
        if wins != (int(seq >= 39), int(seq >= 42), 2 + (seq >= 44), 1 + (seq >= 45)):
            raise ValueError(('story wins', seq, wins))
        if seq == 47 and data[32+24*47] != 1:
            raise ValueError('missing power plant victory')
        if seq == 38 and ('battle-deck 1 43 ' not in log or 'campaign 11408 mode 4' not in log):
            raise ValueError('temporary deck or return')
        if seq == 39 and 'campaign 6242 mode 8' not in log:
            raise ValueError('missing Academy return')
    if result != CHECKS[seq][1:] or stats != exam or data[0x8f2:0x8f4] != bytes([exam[1]]*2):
        raise ValueError((seq, result, stats))
    if seq == 36 and ('place 113 level 9 chapter 13/5' not in log or data[32+24*56] != 1):
        raise ValueError('missing Titan victory')
    print(seq, result, 'accelerated outcomes', outcomes)
    return folder/'host.bin'


if __name__ == '__main__':
    args = [Path(s).resolve() for s in sys.argv[1:] if s != '--verify']
    rom, source, *folders = args
    if not 1 <= len(folders) <= len(CHECKS):
        raise ValueError('expected ROM, generation 27 and consecutive output directories')
    os.environ.update(GX_TEST_BOOT='1', GX_TEST_SCHEDULE='1', GX_TEST_COMMANDS='1', GX_TEST_DECK='1')
    for seq, out in enumerate(folders, 28):
        source = replay(rom, source, out, seq, '--verify' in sys.argv)
