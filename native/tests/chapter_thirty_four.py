"""Controller replays from chapter 34 through credits and Continue."""
import os
from pathlib import Path
import struct
import sys

from chapter_four import encounters, replay_save, save, travel
from chapter_eighteen import route as earlier_route

# Frames, chapter, part, experience at level 18, DP, accelerated rounds, opponent.
CHECKS = {
    108: (25800, 34, 4, 1642, 189603, 1, 3),
    109: (13600, 34, 4, 1642, 189603, 0, 3),
    110: (15500, 34, 4, 1642, 189603, 0, 3),
    111: (15500, 34, 4, 1642, 189603, 0, 3),
    112: (18900, 35, 1, 1642, 189603, 0, 3),
    113: (17700, 35, 3, 1642, 189603, 0, 3),
    114: (19900, 36, 1, 1825, 189824, 1, 7),
    115: (30900, 39, 3, 2170, 190466, 2, 19),
    116: (8200, 40, 1, 2170, 190466, 0, 19),
    117: (16200, 41, 1, 2170, 190466, 0, 19),
    118: (15500, 41, 1, 2170, 190466, 0, 19),
    119: (21600, 41, 3, 2170, 190466, 0, 19),
    120: (19700, 41, 5, 2170, 190466, 0, 19),
    121: (11000, 41, 7, 2170, 190466, 0, 19),
    122: (10500, 42, 1, 2347, 190711, 1, 52),
    123: (13600, 42, 1, 2347, 190711, 0, 52),
    124: (13600, 42, 1, 2347, 190711, 0, 52),
    125: (15600, 43, 2, 2347, 190711, 0, 52),
    126: (8200, 43, 3, 2347, 190711, 0, 52),
    127: (12300, 44, 1, 2554, 190986, 1, 63),
    128: (45500, 45, 1, 3310, 193376, 4, 1),
}
REPEAT = {109: 54, 110: 78, 111: 78, 118: 78, 123: 54, 124: 54}


def route(seq):
    if seq in REPEAT:
        return earlier_route(REPEAT[seq])
    keys = {530: 1, 600: 1, 990: 16}

    def confirm(start, stop, period=82):
        keys.update(dict.fromkeys(range(start, stop, period), 1))

    def dorm(t, stop):
        keys.update({t: 1, t+20: 128, t+40: 128, t+60: 1})
        confirm(t+300, stop)

    def visit(path, stop):
        encounters(keys, [path])
        for tick in list(keys):
            if tick >= stop:
                del keys[tick]

    if seq in (116, 121, 122, 126, 127):
        keys[1020] = 1  # Go straight out without sleeping.
    elif seq == 119:
        # Sunday morning, including the special mail.
        keys.update({1006: 16, 1022: 1, 1096: 128, 1125: 1, 1960: 32, 1990: 1})
        confirm(1220, 1690, 90)
        travel(keys, 2450, 5, False)
        confirm(4700, 8220)
        travel(keys, 8600, 24, False)
    else:
        keys.update({1006: 16, 1022: 1, 1096: 128, 1125: 1, 2470: 16, 2500: 1})
        confirm(1220, 2010, 90)
    if seq in (108, 125):
        confirm(2690, 5210 if seq == 108 else 5260, 72)
        keys.update({5450: 2, 5690: 2})
        travel(keys, 6100, 14)
        dorm(12900, 14050 if seq == 108 else 13370)
        if seq == 108:
            keys.update({14350: 16, 14380: 1})
            encounters(keys, [(15600, 9, 17, 160, 128)])
            confirm(20400, 23490)
            keys[23700] = 2
    elif seq in (112, 120):
        confirm(2690, 9350, 48)
        confirm(9500, 11700 if seq == 112 else 9570)
        if seq == 112:
            keys[11900] = 2
            travel(keys, 12300, 10, False)
        else:
            travel(keys, 9900, 14)
            dorm(16700, 17520)
    elif seq == 113:
        confirm(2690, 4550, 72)
        keys.update({5310: 2, 5580: 2, 5850: 2})
        travel(keys, 6400, 14)
        dorm(13200, 15490)
    elif seq in (114, 117, 128):
        # Fourth entry in the Academy menu.
        confirm(2690, 3940 if seq == 117 else 3775, 72)
        t = 4310 if seq == 117 else 4130
        keys.update({t: 128, t+30: 128, t+60: 128, t+90: 1})
        if seq == 128:
            # Close both side exchanges without moving cards.
            confirm(4500, 7980)
            keys[8270] = 2
            confirm(8390, 19170)
            keys[19458] = 2
            confirm(19578, 45400)
        elif seq == 114:
            confirm(4500, 10190)
            keys.update({10450: 2, 10700: 2, 10950: 2})
            travel(keys, 11400, 14)
        else:
            confirm(4700, 6530)
            keys.update({6800: 2, 7050: 2, 7300: 2})
            travel(keys, 7750, 14)
    elif seq == 115:
        confirm(2690, 5460, 72)
        keys.update({5680: 2, 6010: 2, 6320: 32, 6360: 1, 6390: 1})
        encounters(keys, [(7100, 34, 48, 96, 32)])
        confirm(11900, 13680)
        visit((14300, 1, 2, 160, 128), 18270)
        keys.update({18500: 2, 18700: 16, 18740: 1, 18770: 1})
        visit((19400, 55, 66, 80, 16), 23410)
        keys.update({23700: 2, 23960: 2, 24220: 2})
        travel(keys, 24600, 6)
        dorm(27700, 28760)
    elif seq in (116, 122, 127):
        keys.update({1270: 2, 1400: 16, 1440: 1, 1470: 1, 1940: 2,
                     2070: 16 if seq == 116 else 64, 2110: 1, 2140: 1})
        if seq == 116:
            visit((2800, 4, 57, 160, 128), 5820)
            keys[6100] = 2
        else:
            encounters(keys, [(2800, 17, 78, 80, 64)])
            confirm(7600, 8300 if seq == 122 else 10050)
    elif seq == 121:
        visit((1450, 1, 9, 80, 64), 2721)
        keys.update(dict.fromkeys(range(2900, 2915), 16))
        travel(keys, 3200, 1, False)
        keys.update({3650: 2, 3780: 16, 3820: 1, 3850: 1})
        visit((4500, 4, 57, 160, 128), 4640)
        keys.update({4800: 16, 4840: 1, 4870: 1, 5330: 2, 5460: 16, 5500: 1, 5530: 1})
        visit((6200, 4, 57, 160, 128), 8581)
        keys[8890] = 2
    elif seq == 126:
        encounters(keys, [(1400, 23, 37, 144, 16)])
    count = CHECKS[seq][0]
    if seq != 128:  # The ending has its own save prompt.
        save(keys, 26700-count, seq in (113, 115, 120, 122, 125, 127))
    return ''.join(f'{keys.get(t, 0)}\n' for t in range(count)).encode()


def replay(rom, source, folder, seq, verify):
    count, chapter, part, xp, dp, outcomes, opponent = CHECKS[seq]
    pads = route(seq)
    if pads.count(b'\n') != count:
        raise ValueError(('controller length', seq))
    log, data = replay_save(rom, source, folder, seq, verify, pads, outcomes)
    result = struct.unpack_from('<II', data, 0x928) + struct.unpack_from('<HI8xI', data, 0xa52)
    last = (struct.unpack_from('<I', data, 0x8dc)[0] >> 4) & 255
    if result != (chapter, part, 18, xp, dp) or last != opponent:
        raise ValueError((seq, result, last))
    exams = tuple(sum(v.bit_count() for v in data[j:j+40]) for j in (0x1ab8, 0x1ae0))
    expected = (120, 43, 10) if seq < 112 else (130, 48, 15) if seq < 120 else (140, 50, 2)
    if exams != expected[:2] or data[0x8f2:0x8f4] != bytes([expected[2], expected[1]]):
        raise ValueError(('exam history', seq, exams))
    if bool(struct.unpack_from("<I", data, 0x904)[0] & 0x8000) != (seq == 128):
        raise ValueError(('game cleared flag', seq))
    if seq == 128:
        matches = [line.split()[2:] for line in log.splitlines() if line.startswith('match ')]
        if matches != ['index 0 scores 1 0 result 0 next 4'.split(),
                       'index 1 scores 2 0 result 1 next 1'.split()] * 2:
            raise ValueError(('final matches', matches))
        modes = [int(line.split()[5]) for line in log.splitlines() if line.startswith('transition ')]
        if modes[-6:] != [34, 38, 0, 1, 2, 6] or 'backup name DeSmuMa looks 52008442 chapter 45/1 points 193376' not in log:
            raise ValueError(('credits, save, Continue', modes))
    print(seq, result, 'accelerated outcomes', outcomes)
    return folder/'host.bin'


if __name__ == '__main__':
    args = [Path(s).resolve() for s in sys.argv[1:] if s != '--verify']
    rom, source, *folders = args
    if not 1 <= len(folders) <= len(CHECKS):
        raise ValueError('expected ROM, generation 107 and consecutive output directories')
    os.environ.update(GX_TEST_BOOT='1', GX_TEST_SCHEDULE='1', GX_TEST_COMMANDS='1', GX_TEST_DECK='1')
    for seq, out in enumerate(folders, 108):
        source = replay(rom, source, out, seq, '--verify' in sys.argv)
