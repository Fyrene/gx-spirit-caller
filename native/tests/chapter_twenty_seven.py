"""Solo routes after the Old Castle. All actions are controller samples."""
from pathlib import Path
import os
import struct
import sys
from chapter_four import encounters, replay_save, save, travel
from chapter_eighteen import route as earlier_route

# Frames, chapter, part, level, experience, points, accelerated wins, last opponent.
CHECKS = {
    82: (20900, 27, 4, 15, 1058, 129894, 0, 53),
    83: (17900, 28, 1, 15, 1228, 130132, 1, 54),
    84: (20800, 28, 7, 15, 1228, 130132, 0, 54),
    85: (18000, 29, 1, 15, 1402, 130374, 1, 55),
    86: (15500, 29, 1, 15, 1402, 130374, 0, 55),
    87: (15500, 29, 1, 15, 1402, 130374, 0, 55),
    88: (27700, 30, 1, 15, 1579, 130619, 1, 56),
    89: (25900, 31, 1, 15, 1759, 130867, 1, 57),
    90: (32000, 31, 1, 15, 2237, 132815, 5, 2),
    91: (32000, 31, 1, 15, 2715, 134763, 5, 2),
    92: (32000, 31, 1, 16, 301, 141511, 5, 2),
    93: (59600, 31, 1, 16, 1297, 148675, 10, 15),
    94: (59600, 31, 1, 16, 2293, 155839, 10, 15),
    95: (43100, 31, 1, 16, 2819, 157954, 5, 2),
    96: (32000, 31, 1, 17, 153, 163302, 5, 2),
    97: (32000, 31, 1, 17, 631, 165250, 5, 2),
    98: (32000, 31, 1, 17, 1109, 167198, 5, 2),
    99: (32000, 31, 1, 17, 1587, 169146, 5, 2),
    100: (59600, 31, 1, 17, 2583, 176310, 10, 15),
    101: (59600, 31, 1, 18, 171, 187074, 10, 15),
    102: (25100, 31, 3, 18, 171, 187074, 0, 15),
    103: (30000, 31, 7, 18, 537, 187827, 2, 95),
    104: (31600, 33, 1, 18, 857, 188423, 2, 75),
    105: (51900, 33, 3, 18, 1070, 188749, 1, 59),
    106: (38600, 33, 4, 18, 1283, 189020, 1, 60),
    107: (38300, 34, 1, 18, 1496, 189419, 1, 61),
}

REPEAT = {86: 78, 87: 78, 95: 59, **dict.fromkeys((90, 91, 92, 96, 97, 98, 99), 56)}


def route(seq):
    if seq in REPEAT:
        return earlier_route(REPEAT[seq])
    keys = {530: 1, 600: 1, 990: 16, 1006: 16, 1022: 1, 1096: 128, 1125: 1}

    def confirm(start, end, period=82):
        keys.update(dict.fromkeys(range(start, end, period), 1))

    if seq in (93, 94, 100, 101):
        keys.update({1960: 32, 1990: 1})
        confirm(1220, 1690, 90)
        encounters(keys, [
            (2500, 7, 37, 144, 16), (7500, 16, 48, 160, 128), (12500, 21, 37, 96, 64),
            (17500, 1, 37, 80, 64), (22500, 1, 37, 80, 64), (27500, 5, 37, 144, 128),
            (32500, 1, 37, 96, 64), (37500, 11, 59, 160, 128), (42500, 11, 43, 80, 64),
            (47500, 5, 69, 160, 128), (52500, 11, 53, 80, 64)])
    elif seq in (105, 106, 107):
        # Same evening. Allow the opponent time to draw and summon its card.
        keys = {530: 1, 600: 1, 990: 16, 1020: 1, 1270: 2, 1400: 16, 1440: 1,
                1470: 1, 1940: 2, 2070: 16, 2110: 1, 2140: 1}
        encounters(keys, [(2800, 24, 47, 160, 32)])
        if seq == 105:
            confirm(7600, 13400)
        else:
            keys = {t: v for t, v in keys.items() if t < 4400}
        start, stop, dialog, end = {
            105: (13500, 43900, 44700, 49300),
            106: (4900, 32400, 32800, 36000),
            107: (4900, 30800, 31200, 36100),
        }[seq]
        for turn in range(start, stop, 1800):
            for delay, key in ((0, 1), (200, 2), (260, 16), (380, 1), (800, 1)):
                keys.update(dict.fromkeys(range(turn+delay, turn+delay+3), key))
        if seq == 107:
            keys = {t + (8 if t >= 2800 else 0): v for t, v in keys.items()}
        else:
            keys[49700 if seq == 105 else 36500] = 2
        confirm(dialog, end)
    elif seq == 85:
        # Sleep triggers the visit. From the bed, left selects the door.
        confirm(1220, 3490, 90)
        keys.update({3780: 32, 3810: 1})
        encounters(keys, [(4650, 2, 3, 160, 128)])
        confirm(9450, 15840)
        keys[16050] = 2
    else:
        confirm(1220, 2010, 90)
        keys.update({2470: 16, 2500: 1})
    if seq in (82, 84):
        confirm(2690, 3770 if seq == 82 else 3850, 72)
        keys.update({4110: 128, 4140: 128, 4170: 128, 4200: 1})
        confirm(4470, 6300 if seq == 82 else 11490)
    if seq in (82, 83):
        # The same Colosseum on two successive days.
        if seq == 82:
            keys.update({6880: 2, 7130: 2, 7380: 2, 7850: 2, 7980: 16, 8020: 1, 8050: 1})
        else:
            confirm(2690, 3130, 72)
            keys.update({3850: 2, 4100: 2, 4350: 16, 4400: 1, 4430: 1})
        encounters(keys, [(8750 if seq == 82 else 5100, 8, 37, 96, 32)])
        end = 15150 if seq == 82 else 12090
        confirm(13600 if seq == 82 else 9900, end)
        back = 15300 if seq == 82 else 12300
        keys[back] = 2
        travel(keys, back+400, 6)
    elif seq == 84:
        keys[11700] = 2
        travel(keys, 12100, 14)
    elif seq == 88:
        confirm(2690, 9350, 48)
        confirm(9500, 10200)
        travel(keys, 10600, 15)
        keys.update(dict.fromkeys(range(17600, 17683), 32))
        keys.update(dict.fromkeys(range(17710, 17714), 128))
        keys.update({17783: 1, 17803: 1, 25600: 2})
        confirm(18063, 25350, 75)
    elif seq == 89:
        confirm(2690, 3130, 72)
        keys.update({3550: 1, 3900: 128, 3930: 128, 3960: 128, 3990: 1})
        confirm(4250, 5340)
        keys.update({5630: 2, 5900: 2, 6130: 2, 6700: 1, 6720: 128, 6740: 128, 6760: 1})
        confirm(7090, 8720)
        keys.update({8990: 16, 9020: 1})
        # MapPlace_GetOpenNow excludes the Haunted Dorm before night.
        travel(keys, 9600, 11, False)
        keys.update({14850: 2, 14980: 64, 15020: 1, 15050: 1})
        encounters(keys, [(15700, 3, 42, 144, 16)])
        confirm(20500, 23520)
        keys[23800] = 2
    elif seq == 102:
        confirm(2690, 8970, 48)
        keys.update(dict.fromkeys(range(10700, 10712), 80))
        keys.update({10800: 1, 10820: 1, 11900: 1, 12400: 128, 12430: 128, 12460: 128, 12490: 1})
        confirm(12750, 15320)
        keys.update({15550: 2, 15800: 2, 16050: 2})
        travel(keys, 16600, 14)
    elif seq == 103:
        confirm(2690, 5730, 72)
        keys.update({6050: 2, 6300: 2})
        travel(keys, 6750, 12)
        keys.update({12500: 2, 12630: 64, 12670: 1, 12700: 1})
        encounters(keys, [(13350, 3, 42, 144, 16)])
        confirm(18150, 27630)
        keys[27900] = 2
    elif seq == 104:
        confirm(2690, 3850, 72)
        keys.update({4110: 128, 4140: 128, 4170: 128, 4200: 1})
        confirm(4470, 5260)
        keys.update({5480: 2, 5740: 2, 6010: 2, 6440: 2, 6570: 32, 6610: 1, 6640: 1})
        encounters(keys, [(7300, 3, 88, 96, 32)])
        keys.update({12400: 2, 12530: 16, 12570: 1, 12600: 1,
                     13000: 2, 13130: 16, 13170: 1, 13200: 1})
        encounters(keys, [(13900, 4, 58, 160, 128)])
        confirm(18700, 27870)
        keys[28100] = 2
        travel(keys, 28500, 2)
    count = CHECKS[seq][0]
    save(keys, 26700-count, seq == 107)
    return ''.join(f'{keys.get(t, 0)}\n' for t in range(count)).encode()


def replay(rom, source, folder, seq, verify):
    count, chapter, part, level, xp, dp, outcomes, opponent = CHECKS[seq]
    pads = route(seq)
    if pads.count(b'\n') != count:
        raise ValueError(('controller length', seq))
    log, data = replay_save(rom, source, folder, seq, verify, pads, outcomes)
    result = struct.unpack_from('<II', data, 0x928) + struct.unpack_from('<HI8xI', data, 0xa52)
    last = (struct.unpack_from('<I', data, 0x8dc)[0] >> 4) & 255
    if result != (chapter, part, level, xp, dp) or last != opponent:
        raise ValueError((seq, result, last))
    exams = tuple(sum(v.bit_count() for v in data[j:j+40]) for j in (0x1ab8, 0x1ae0))
    expected = (90, 33, 16) if seq < 88 else (100, 36, 3)
    if seq >= 95:
        expected = (110, 41, 8) if seq < 102 else (120, 43, 10)
    if seq in (105, 106, 107):
        card = str({105: 6564, 106: 6563, 107: 6565}[seq])
        before, _, _ = log.partition('\nfixture ')
        commands, flag, _ = before.partition(' summon 1 hand')
        if not flag or not any(card in line.split()[23:28] for line in commands.splitlines()
                               if line.startswith('command ') and line.split()[2:4] == ['7', '1']):
            raise ValueError(('missing opponent summon before LP fixture', seq, card))
    if exams != expected[:2] or data[0x8f2:0x8f4] != bytes([expected[2], expected[1]]):
        raise ValueError(('exam history', seq, exams))
    if seq == 89 and 'place 113 level 15 chapter 30/4' not in log:
        raise ValueError('missing Haunted Dorm encounter')
    print(seq, result, 'accelerated outcomes', outcomes)
    return folder/'host.bin'


if __name__ == '__main__':
    args = [Path(s).resolve() for s in sys.argv[1:] if s != '--verify']
    rom, source, *folders = args
    if not 1 <= len(folders) <= len(CHECKS):
        raise ValueError('expected ROM, generation 81 and consecutive output directories')
    os.environ.update(GX_TEST_BOOT='1', GX_TEST_SCHEDULE='1', GX_TEST_COMMANDS='1', GX_TEST_DECK='1')
    for seq, out in enumerate(folders, 82):
        source = replay(rom, source, out, seq, '--verify' in sys.argv)
