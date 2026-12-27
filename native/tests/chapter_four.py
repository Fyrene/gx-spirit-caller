"""Chapter four onwards. Each save expectation records the number of LP fixtures."""
import os
from pathlib import Path
import struct
import subprocess
import sys
from shop_campaign import saved_generation
from victory_campaign import finish


def travel(keys, start, count, left=True):
    for i in range(count):
        t = start+450*i
        keys.update({t: 2, t+130: 32 if left != bool(i%2) else 16, t+170: 1, t+200: 1})


def save(keys, shift, room=False):
    keys.update({t-shift: v for t, v in finish().items() if t >= (25310 if room else 25000)})


def route(seq):
    keys = {530: 1, 600: 1, 990: 16, 1020: 1}
    if seq in (9, 11, 13, 15, 20, 21, 22):
        del keys[1020]
        keys.update({1006: 16, 1022: 1, 1096: 128, 1125: 1})
        keys.update(dict.fromkeys(range(1220, {9: 1690, 21: 1600}.get(seq, 2010), 90), 1))
    if seq == 9:
        keys.update({1960: 32, 1990: 1})
        for start in (2450, 9950):
            travel(keys, start, 12)
            t = start+5750
            keys.update({t: 1, t+20: 128, t+40: 128, t+60: 1, t+310: 16, t+326: 16,
                         t+342: 1, t+416: 128, t+445: 1, t+1260: 32, t+1290: 1})
            keys.update(dict.fromkeys(range(t+540, t+1020, 90), 1))
        keys.update(dict.fromkeys(range(16800, 21150, 85), 1))
        keys[22000] = 2
        save(keys, 2600)
    elif seq == 10:
        travel(keys, 1300, 5)
        travel(keys, 9000, 2, False)
        encounters(keys, [(3900, 38, 41, 144, 128), (10300, 5, 49, 96, 64)])
        save(keys, 9500)
    elif seq == 11:
        keys.update(dict.fromkeys(range(2160, 7260, 83), 1))
        travel(keys, 7600, 14)
        keys.update({14100: 1, 14120: 128, 14140: 128, 14160: 1, 14500: 1, 14585: 1})
        save(keys, 10000, True)
    elif seq == 12:
        travel(keys, 1300, 1)
        keys.update({7400: 2, 7530: 128, 7570: 1, 7600: 1})
        encounters(keys, [(2300, 37, 52, 160, 128), (8500, 29, 68, 144, 16)])
        keys.update(dict.fromkeys(range(13500, 16450, 83), 1))
        save(keys, 8000, True)
    elif seq == 13:
        keys.update(dict.fromkeys(range(2160, 4750, 83), 1))
        keys[5250] = 2
        save(keys, 19300)
    elif seq == 14:
        travel(keys, 1300, 1)
        encounters(keys, [(2300, 0, 44, 96, 64), (7300, 16, 48, 144, 128),
                          (12300, 5, 80, 96, 32), (17300, 5, 59, 144, 16)])
        save(keys, 2300)
    elif seq == 15:
        for t in (0, 7920):
            keys.update({t+2470: 16, t+2500: 1, t+3850: 2, t+4100: 2,
                         t+4350: 32, t+4400: 1, t+4430: 1})
            keys.update(dict.fromkeys(range(t+2690, t+3130, 72), 1))
            travel(keys, t+5100, 7)
            keys.update({t+8510: 1, t+8530: 128, t+8550: 128, t+8570: 1,
                         t+8910: 16, t+8926: 16, t+8942: 1, t+9016: 128, t+9045: 1})
            keys.update(dict.fromkeys(range(t+9140, min(t+9900, 17530), 90), 1))
        keys.update({17800: 32, 17830: 1})
        travel(keys, 18300, 12)
        keys.update({24000: 1, 24020: 128, 24040: 128, 24060: 1})
        keys.update(dict.fromkeys(range(24400, 25100, 85), 1))
        save(keys, -400, True)
    elif seq == 16:
        keys.update({1300: 2, 1430: 128, 1470: 1, 1500: 1})
        encounters(keys, [(2100, 11, 23, 144, 16)])
        keys.update(dict.fromkeys(range(7100, 11300, 85), 1))
        keys[11500] = 2
        save(keys, 13000)
    elif seq == 17:
        del keys[1020]
        keys.update({1006: 16, 1022: 1, 1096: 128, 1125: 1, 1960: 32, 1990: 1})
        keys.update(dict.fromkeys(range(1220, 1690, 90), 1))
        travel(keys, 2450, 1)
        travel(keys, 13500, 1)
        encounters(keys, [(3300, 26, 47, 160, 128), (8300, 37, 43, 80, 16),
                          (14400, 21, 47, 80, 64), (19400, 32, 32, 144, 128)])
        keys.update({24600: 1, 24620: 128, 24640: 128, 24660: 1})
        keys.update(dict.fromkeys(range(25000, 25200, 85), 1))
        save(keys, -500, True)
    elif seq == 18:
        travel(keys, 1300, 5)
        keys.update({3900: 1, 3920: 128, 3940: 128, 3960: 1, 4310: 16, 4326: 16,
                     4342: 1, 4416: 128, 4445: 1, 5790: 16, 5820: 1, 12900: 2})
        keys.update(dict.fromkeys(range(4540, 5300, 90), 1))
        keys.update(dict.fromkeys(range(6010, 12600, 48), 1))
        travel(keys, 13300, 14)
        keys.update({19800: 1, 19820: 128, 19840: 128, 19860: 1})
        keys.update(dict.fromkeys(range(20200, 20460, 85), 1))
        save(keys, 4200, True)
    elif seq == 19:
        keys.update({1300: 2, 1430: 128, 1470: 1, 1500: 1})
        encounters(keys, [(2100, 3, 69, 80, 16)])
        keys.update(dict.fromkeys(range(7100, 8530, 82), 1))
        keys.update({8700: 2, 9100: 1, 9120: 128, 9140: 128, 9160: 1})
        keys.update(dict.fromkeys(range(9500, 10300, 85), 1))
        save(keys, 14800, True)
    elif seq == 20:
        keys.update({2470: 16, 2500: 1, 3850: 2, 4100: 2, 4350: 32, 4400: 1, 4430: 1})
        keys.update(dict.fromkeys(range(2690, 3130, 72), 1))
        encounters(keys, [(5100, 27, 64, 96, 64), (10100, 43, 75, 160, 32),
                          (15123, 32, 69, 144, 16), (20123, 5, 48, 80, 64)])
        save(keys, -400)
    elif seq == 21:
        keys.update({2100: 2, 2230: 64, 2270: 1, 2300: 1, 3260: 1, 3280: 1})
        keys.update(dict.fromkeys(range(3150, 3170), 160))
        keys.update(dict.fromkeys(range(3170, 3202), 32))
        keys.update(dict.fromkeys(range(3540, 6520, 82), 1))
        save(keys, 18400, True)
    elif seq == 22:
        keys[4500] = 2
        keys.update(dict.fromkeys(range(2160, 4110, 83), 1))
        travel(keys, 4850, 14)
        keys.update({11500: 1, 11520: 128, 11540: 128, 11560: 1, 11910: 16,
                     11926: 16, 11942: 1, 12016: 128, 12045: 1})
        keys.update(dict.fromkeys(range(12140, 12900, 90), 1))
        keys.update(dict.fromkeys(range(13100, 16172, 83), 1))
        keys.update({16420: 128, 16450: 128, 16480: 128, 16510: 1})
        keys.update(dict.fromkeys(range(16800, 22600, 78), 1))
        keys.update({22830: 2, 23000: 2, 23200: 2})
        save(keys, 1300)
    elif seq in (23, 24):
        travel(keys, 1300, 7)
        keys.update({4700: 1, 4720: 128, 4740: 128, 4760: 1, 5110: 16,
                     5126: 16, 5142: 1, 5216: 128, 5245: 1})
        if seq == 24:
            # Saturday dorm event, then the boys' Blue dorm on the central map.
            keys.update(dict.fromkeys(range(5340, 10930, 90), 1))
            travel(keys, 11200, 1, False)
            keys.update(dict.fromkeys(range(11900, 11910), 144))
            keys.update(dict.fromkeys(range(11910, 11959), 16))
            keys.update({12030: 1, 12060: 1})
            keys.update(dict.fromkeys(range(12300, 20400, 82), 1))
            save(keys, 4000)
        else:
            keys.update({6590: 16, 6620: 1})
            keys.update(dict.fromkeys(range(5340, 6100, 90), 1))
            keys.update(dict.fromkeys(range(6810, 7250, 72), 1))
            keys.update({7970: 2, 8220: 2, 8470: 128, 8520: 1, 8550: 1})
            encounters(keys, [(9450, 12, 14, 160, 32)])
            save(keys, 10300)
    elif seq == 25:
        # Blair appears in the north on the second visit.
        for i, direction in enumerate((16, 16, 64, 128, 64)):
            t = 1300 + i*600
            keys.update({t: 2, t+130: direction, t+170: 1, t+200: 1})
        encounters(keys, [(4250, 8, 52, 160, 32)])
        keys.update(dict.fromkeys(range(9030, 12945, 82), 1))
        save(keys, 11400)
    elif seq == 26:
        del keys[1020]
        keys.update({1006: 16, 1022: 1, 1096: 128, 1125: 1})
        keys.update(dict.fromkeys(range(1220, 5800, 82), 1))
        save(keys, 19100, True)
    elif seq == 27:
        # Chumley in the west. This encounter needs no duel.
        travel(keys, 1300, 8, False)
        encounters(keys, [(4850, 5, 91, 96, 32)])
        save(keys, 14700)
    else:
        raise ValueError(seq)
    ticks = [24100, 17100, 16700, 18600, 7400, 24400, 27000, 13600,
             27200, 22400, 11900, 27000, 8300, 25300, 16300, 22800, 15400, 7600, 12000][seq-9]
    return ''.join(f'{keys.get(t, 0)}\n' for t in range(ticks)).encode()


def encounters(keys, moves):
    for t, split, end, diagonal, straight in moves:
        keys.update(dict.fromkeys(range(t, t+split), diagonal))
        keys.update(dict.fromkeys(range(t+split, t+end), straight))
        keys.update({t+120: 1, t+140: 1, t+4700: 2})
        keys.update(dict.fromkeys(range(t+390, t+4500, 80), 1))


def replay_save(rom, source, folder, seq, verify, pads, outcomes):
    previous = source.read_bytes()
    count = pads.count(b'\n')
    if not verify:
        folder.mkdir()
        (folder/'input').write_bytes(pads)
        name = 'campaign-test' if outcomes else 'title-run'
        for target, cmd, drive in [('host', ['direct/host/'+name], ''),
                                   ('win', ['wine', 'direct/win64/'+name+'.exe'], 'Z:')]:
            with (folder/(target+'.log')).open('xb') as log:
                subprocess.run(cmd+[drive+str(rom), str(folder/(target+'.bin')), '-', str(count),
                                    str(source)], input=pads, stderr=log, check=True)
    log = (folder/'host.log').read_text()
    image = (folder/'host.bin').read_bytes()
    if ((folder/'input').read_bytes() != pads or (folder/'win.log').read_text() != log or
            (folder/'win.bin').read_bytes() != image or source.read_bytes() != previous or
            f'tick {count-1} mode 6 ' not in log or log.count('\nfixture ') != outcomes or
            log.count('\nearned ') != outcomes):
        raise ValueError(('different rehearsal', seq))
    data = saved_generation(previous, image, seq)
    return log, data


def replay(rom, source, folder, seq, verify):
    pads = route(seq)
    outcomes, chapter, part, xp, dp = [
        (0, 4, 1, 172, 9874), (2, 4, 1, 352, 10262), (0, 4, 6, 352, 10262),
        (1, 4, 9, 458, 10436), (0, 5, 1, 458, 10436), (4, 5, 1, 62, 12216),
        (0, 5, 2, 62, 12216), (1, 5, 4, 176, 12368), (4, 6, 1, 504, 13568),
        (0, 6, 2, 504, 13568), (1, 7, 1, 610, 13712),
        (4, 7, 1, 38, 15504), (0, 8, 1, 38, 15504), (1, 9, 1, 164, 15668),
        (1, 10, 1, 286, 15828), (1, 10, 6, 376, 15956), (1, 11, 1, 490, 16108),
        (1, 12, 1, 628, 16284), (0, 13, 1, 628, 16284)][seq-9]
    log, data = replay_save(rom, source, folder, seq, verify, pads, outcomes)
    records = tuple(data[32+24*(i-1)] for i in (13, 14, 86, 61, 62))
    expected = (int(seq >= 10), int(seq >= 10), int(seq >= 12), 2*int(seq >= 14), 2*int(seq >= 14) + (seq >= 24))
    if (struct.unpack_from('<II', data, 0x928) != (chapter, part) or
            struct.unpack_from('<HI8xI', data, 0xa52) != (4 + (seq >= 14) + (seq >= 20), xp, dp) or
            records != expected):
        raise ValueError(('wrong chapter, reward or win counters', seq))
    if seq >= 17 and any(data[32+24*(i-1)] != 2 for i in (8, 9)):
        raise ValueError('missing Sunday wins')
    if seq >= 18:
        stats = [sum(v.bit_count() for v in data[j:j+40]) for j in (0x1ab8, 0x1ae0)]
        if stats != [10, 2] or data[0x8f2:0x8f4] != bytes((2, 2)):
            raise ValueError('exam history or score counters')
    if seq == 18 and ('transition 5896 frame 5896 mode 44' not in log or
                      'transition 11361 frame 11361 mode 4' not in log):
        raise ValueError('unexpected exam transition')
    if seq >= 21 and struct.unpack_from('<I', data, 0xa74)[0] != 1 << 11:
        raise ValueError('unexpected spirit flags')
    if seq == 22 and ('campaign 19186 mode 8' not in log or
                      'transition 22860 frame 22860 mode 4' not in log):
        raise ValueError('unexpected Academy duel return')
    if seq >= 24:
        if (data[32+24*44], data[32+24*5]) != (int(seq >= 25), 1 + (seq >= 26)):
            raise ValueError('unexpected campaign duel records')
        events = {
            24: ('time 35 place 103 level 6 chapter 10/6', 'campaign 20054 mode 4'),
            25: ('person 4200 slot 1 kind 0 id 45 ', 'campaign 7886 mode 4'),
            26: ('calendar 693 day 20 ', 'campaign 5202 mode 6'),
            27: ('person 4800 slot 1 kind 0 id 3 ', 'chapter 13/1'),
        }
        if any(event not in log for event in events[seq]):
            raise ValueError(('unexpected story path', seq))
    print(seq, chapter, part, xp, dp, records, 'accelerated outcomes', outcomes)
    return folder/'host.bin'


if __name__ == '__main__':
    args = [Path(s).resolve() for s in sys.argv[1:] if s != '--verify']
    rom, source, *folders = args
    if len(folders) not in (8, 11, 15, 19):
        raise ValueError('expected ROM, generation eight and 8, 11, 15 or 19 output directories')
    os.environ.update(GX_TEST_BOOT='1', GX_TEST_SCHEDULE='1', GX_TEST_COMMANDS='1', GX_TEST_DECK='1')
    for seq, out in enumerate(folders, 9):
        source = replay(rom, source, out, seq, '--verify' in sys.argv)
