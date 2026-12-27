"""Controller replays from the power plant save, using the dedicated win fixture."""
from pathlib import Path
import os
import struct
import sys
from chapter_four import encounters, replay_save, save, travel

# Frames, chapter, part, school level, XP, DP, accelerated results.
CHECKS = {
    48: (32000, 18, 1, 9, 1380, 43748, 5),
    49: (32000, 18, 1, 10, 358, 48872, 5),
    50: (54600, 18, 1, 10, 1390, 56216, 10),
    51: (35700, 18, 1, 11, 84, 59236, 5),
    52: (28600, 19, 1, 11, 214, 59404, 1),
    53: (26700, 20, 1, 11, 360, 59588, 1),
    54: (13600, 20, 1, 11, 360, 59588, 0),
    55: (27700, 21, 1, 11, 490, 59756, 1),
    56: (32000, 21, 1, 11, 968, 61704, 5),
    57: (47000, 21, 1, 11, 1704, 66324, 8),
    58: (54600, 21, 1, 12, 612, 81684, 10),
    59: (43100, 21, 1, 12, 1260, 84684, 6),
    60: (32000, 21, 1, 12, 1738, 86632, 5),
    61: (32000, 21, 1, 13, 20, 89880, 5),
    62: (27400, 22, 1, 13, 304, 90416, 2),
    63: (13600, 22, 1, 13, 304, 90416, 0),
    64: (29100, 23, 1, 13, 442, 90592, 1),
    65: (54600, 23, 1, 13, 1322, 97552, 10),
    66: (43100, 23, 1, 13, 1970, 100552, 6),
    67: (32000, 23, 1, 14, 24, 103900, 5),
    68: (32000, 23, 1, 14, 502, 105848, 5),
    69: (32000, 23, 1, 14, 980, 107796, 5),
    70: (32000, 23, 1, 14, 1458, 109744, 5),
    71: (47000, 23, 1, 14, 2194, 114364, 8),
    72: (54600, 23, 1, 15, 422, 128824, 10),
    73: (19100, 23, 3, 15, 422, 128824, 0),
    74: (25200, 24, 1, 15, 730, 129430, 2),
    75: (13600, 24, 1, 15, 730, 129430, 0),
    76: (13600, 24, 2, 15, 730, 129430, 0),
    77: (35400, 26, 1, 15, 892, 129660, 1),
    78: (15500, 26, 1, 15, 892, 129660, 0),
    79: (15500, 26, 1, 15, 892, 129660, 0),
    80: (37200, 26, 4, 15, 892, 129660, 0),
    81: (19900, 27, 1, 15, 1058, 129894, 1),
}

# Reuse controller recordings on days with the same timetable and occupants.
REPEAT = {49: 48, 60: 56, 61: 56, 63: 54, 66: 59, 67: 56, 68: 56,
          69: 56, 70: 56, 71: 57, 72: 65, 75: 54, 76: 54, 79: 78}
MOVES = {
    48: [(5200, 22, 75, 96, 64),
         (10200, 1, 64, 144, 128),
         (15200, 5, 69, 80, 64),
         (20213, 27, 48, 160, 32),
         (25213, 16, 37, 80, 16)],
    50: [(2500, 7, 37, 144, 16),
         (7500, 16, 48, 160, 128),
         (12500, 21, 37, 96, 64),
         (17500, 1, 37, 80, 64),
         (22500, 21, 37, 160, 128),
         (27500, 53, 54, 80, 64),
         (32500, 11, 75, 160, 32),
         (37500, 27, 28, 144, 128),
         (42500, 1, 64, 160, 32),
         (47500, 5, 64, 144, 16)],
    51: [(2500, 7, 37, 144, 16),
         (7500, 16, 48, 160, 128),
         (12500, 21, 37, 96, 64),
         (17500, 1, 37, 80, 64),
         (22500, 21, 37, 160, 128)],
    52: [(11100, 26, 44, 96, 32)],
    53: [(12600, 1, 43, 96, 32)],
    55: [(14700, 9, 17, 160, 128)],
    56: [(5200, 22, 75, 96, 64),
         (10200, 1, 64, 144, 128),
         (15200, 16, 59, 96, 64),
         (20213, 1, 48, 80, 16),
         (25213, 27, 59, 160, 32)],
    57: [(2500, 7, 37, 144, 16),
         (7500, 16, 48, 160, 128),
         (12500, 21, 37, 96, 64),
         (17500, 1, 37, 80, 64),
         (22500, 21, 37, 160, 128),
         (27500, 53, 54, 80, 64),
         (32500, 11, 75, 160, 32),
         (37500, 11, 43, 80, 16)],
    58: [(2500, 7, 37, 144, 16),
         (7500, 16, 48, 160, 128),
         (12500, 5, 59, 96, 64),
         (17500, 27, 32, 80, 16),
         (22500, 27, 43, 160, 32),
         (27500, 11, 48, 96, 64),
         (32500, 5, 48, 160, 128),
         (37500, 16, 37, 80, 64),
         (42500, 21, 59, 160, 128),
         (47500, 11, 64, 80, 64)],
    59: [(11000, 16, 43, 96, 32),
         (16000, 1, 37, 80, 64),
         (21000, 16, 59, 144, 128),
         (26000, 37, 48, 96, 64),
         (31000, 16, 37, 80, 16),
         (36000, 5, 43, 160, 32)],
    64: [(9600, 9, 17, 160, 128)],
    65: [(2500, 7, 37, 144, 16),
         (7500, 16, 48, 160, 128),
         (12500, 21, 37, 96, 64),
         (17500, 1, 37, 80, 64),
         (22500, 21, 37, 160, 128),
         (27500, 53, 54, 80, 64),
         (32500, 16, 32, 160, 32),
         (37500, 5, 43, 144, 128),
         (42500, 16, 48, 96, 64),
         (47500, 1, 53, 144, 128)],
}


def route(seq):
    day = REPEAT.get(seq, seq)
    keys = {530: 1, 600: 1, 990: 16, 1006: 16, 1022: 1, 1096: 128, 1125: 1}

    def confirm(start, end, period):
        keys.update(dict.fromkeys(range(start, end, period), 1))

    if day in (50, 51, 57, 58, 64, 65, 78):
        confirm(1220, 1690, 90)
        keys.update({1960: 32, 1990: 1})
    else:
        confirm(1220, 2010, 90)
        keys.update({2470: 16, 2500: 1})
        if day == 74:
            confirm(2690, 6330, 72)
            travel(keys, 7700, 1, False)
            # Walk to the Academy and choose the official field.
            keys.update(dict.fromkeys(range(8400, 8456), 80))
            keys.update(dict.fromkeys(range(8456, 8466), 16))
            keys.update({8540: 1, 8560: 1, 9810: 1, 9890: 1,
                         10800: 128, 10830: 128, 10860: 128, 10890: 1})
            confirm(11200, 15180, 82)
            keys[15460] = 2  # Close side exchange without moving any cards.
            confirm(15580, 22600, 82)
            keys[22950] = 2
        elif day == 77:
            confirm(2690, 3850, 72)
            keys.update({4110: 128, 4140: 128, 4170: 128, 4200: 1})
            confirm(4470, 13700, 82)
            keys.update({13900: 2, 14150: 2, 14400: 2})
            travel(keys, 14900, 15)
            encounters(keys, [(22300, 21, 37, 96, 64)])
            confirm(27100, 33700, 82)
        elif day == 80:
            confirm(2690, 9350, 48)
            confirm(9500, 10460, 82)
            keys.update(dict.fromkeys(range(10700, 10712), 80))
            keys.update({10800: 1, 10820: 1, 11900: 1, 12400: 128, 12430: 128,
                         12460: 128, 12490: 1})
            confirm(12750, 14690, 82)
            keys.update({15000: 2, 15250: 2, 15500: 2})
            travel(keys, 16000, 15)
            # Re-enter the map from the room after dark, then head south.
            keys.update({23300: 1, 23320: 128, 23340: 128, 23360: 1, 23800: 16, 23830: 1,
                         24400: 2, 24530: 16, 24570: 1, 24600: 1, 25100: 2,
                         25230: 128, 25270: 1, 25300: 1})
            encounters(keys, [(26000, 6, 17, 144, 16)])
            confirm(30900, 34999, 82)
            keys[35200] = 2
        elif day in (52, 59, 73):
            confirm(2690, 9350, 48)
            if day == 73:
                confirm(9500, 10200, 82)
                travel(keys, 10600, 14)
            else:
                keys.update({9600: 2, 9900: 2, 10030: 32, 10070: 1, 10100: 1})
        elif day == 53:
            confirm(2690, 7330, 72)
            keys[7630] = 2
            travel(keys, 8000, 9)
        elif day == 62:
            confirm(2690, 6550, 72)
            keys.update({6740: 128, 6770: 128, 6800: 128, 6830: 1})
            confirm(7140, 17820, 82)
            keys.update({18000: 2, 18250: 2, 18500: 2})
            travel(keys, 19000, 14)
        else:
            confirm(2690, 3640 if seq == 48 else 3130, 72)
            keys.update({3850: 2, 4100: 2, 4350: 32, 4400: 1, 4430: 1})
    if day == 81:
        travel(keys, 5000, 13, False)
        keys.update({11000: 2, 11130: 128, 11170: 1, 11200: 1})
        encounters(keys, [(11800, 1, 21, 80, 16)])
        confirm(16600, 17600, 82)
        keys[17800] = 2
    if day == 78:
        travel(keys, 2450, 24, False)
    if day in (54, 55):
        travel(keys, 5000, 14, False)
    if day == 55:
        keys.update({11900: 1, 11920: 128, 11940: 128, 11960: 1, 13800: 16, 13830: 1})
        confirm(12300, 13540, 82)
    if day == 64:
        travel(keys, 2450, 12, False)
        keys.update({8300: 1, 8320: 128, 8340: 128, 8360: 1, 8700: 16, 8730: 1})
    encounters(keys, MOVES.get(day, []))
    if day == 52:
        confirm(15900, 20400, 80)
    elif day == 53:
        confirm(17400, 22000, 80)
    elif day == 55:
        confirm(19500, 24800, 82)
        keys[25000] = 2
    elif day == 64:
        confirm(14400, 20600, 82)
    trips = {51: (27700, 28100, 12), 52: (20600, 21000, 12), 53: (22400, 22800, 4),
             57: (42700, 43100, 4), 64: (21100, 21500, 12)}
    if day in trips:
        back, start, count = trips[day]
        keys[back] = 2
        travel(keys, start, count, False)
    save(keys, -5350 if day in (48, 56) else 26700 - CHECKS[seq][0], room=day == 77)
    return ''.join(f'{keys.get(t, 0)}\n' for t in range(CHECKS[seq][0])).encode()


def replay(rom, source, folder, seq, verify, previous):
    outcomes = CHECKS[seq][-1]
    log, data = replay_save(rom, source, folder, seq, verify, route(seq), outcomes)
    result = struct.unpack_from('<II', data, 0x928) + struct.unpack_from('<HI8xI', data, 0xa52)
    if result != CHECKS[seq][1:-1]:
        raise ValueError((seq, result))
    exams = [(40, 13, 13), (50, 17, 17), (60, 23, 6), (70, 26, 9), (80, 30, 13), (90, 33, 16)]
    expected = exams[sum(seq >= i for i in (52, 59, 66, 73, 80))]
    stats = tuple(sum(v.bit_count() for v in data[j:j+40]) for j in (0x1ab8, 0x1ae0))
    # Check both saved counters separately. They diverge after the fifth exam.
    if stats != expected[:2] or data[0x8f2:0x8f4] != bytes([expected[2], expected[1]]):
        raise ValueError(('exam history', seq, stats, tuple(data[0x8f2:0x8f4])))
    if data[8+24*15] != (3 if seq == 48 else 6 if seq == 49 else 9 if seq < 53 else 10):
        raise ValueError(('opponent 15', seq))
    if seq == 62 and any(f'campaign {t} mode 8\n' not in log for t in (10384, 16124)):
        raise ValueError('missing Academy return')
    if seq == 74:
        for line in ('match 15182 index 0 scores 1 0 result 0 next 4',
                     'campaign 15182 mode 52', 'transition 15183 frame 15183 mode 52 stage 5 first 4',
                     'transition 15990 frame 15991 mode 52 stage 3 first 1',
                     'match 17840 index 1 scores 2 0 result 1 next 1', 'campaign 17840 mode 8'):
            if line + '\n' not in log:
                raise ValueError(('match transition', line))
        # Duelist_GetPerson maps 75 to 5. Two wins but only one encounter.
        record = 12 + 24 * (5 - 1)
        if (previous[record+20] != 3 or data[record+20] != 5 or
                (struct.unpack_from('<I', data, record+16)[0] >> 4) & 255 != 1 or
                (struct.unpack_from('<I', data, 0x8dc)[0] >> 4) & 255 != 75 or
                data[0xb00:0xb00+292] != previous[0xb00:0xb00+292]):
            raise ValueError('match record or personal deck')
    print(seq, result, 'accelerated outcomes', outcomes)
    return folder/'host.bin', data


if __name__ == '__main__':
    args = [Path(s).resolve() for s in sys.argv[1:] if s != '--verify']
    rom, source, *folders = args
    if not 1 <= len(folders) <= len(CHECKS):
        raise ValueError('expected ROM, generation 47 and consecutive output directories')
    os.environ.update(GX_TEST_BOOT='1', GX_TEST_SCHEDULE='1', GX_TEST_COMMANDS='1', GX_TEST_DECK='1')
    previous = None
    for seq, out in enumerate(folders, 48):
        source, previous = replay(rom, source, out, seq, '--verify' in sys.argv, previous)
