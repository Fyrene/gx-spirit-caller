"""EUR shop generation 2 -> PDA -> message -> room -> generation 3 -> another message."""
import os
from pathlib import Path
import sys
import numpy as np
from opening_campaign import play

start = {40:1, 110:1, 510:16, 526:128, 542:32, 558:1, 660:128, 691:1}
read = {**start, 850:1, 970:2, 1070:2, 1250:2, 1340:128, 1360:1, 1452:1,
        1528:1, 1608:1, 1668:1, 1738:1, 1828:1}
second = {**start, 810:128, 867:1, 1020:2, 1130:2}


def check(log, reload):
    lines = log.read_text().splitlines()
    rows = {int(s[1]):s for s in map(str.split, lines) if s[0] == 'mail'}
    if rows[840][10:] != ['109/196','110/196','111/196'] or rows[920][3] != '5':
        raise ValueError('expected three unread messages then an open letter')
    if rows[867][10:] != ['109/198','110/196','111/196'] or rows[1040][3] != '2':
        raise ValueError('read mark or return to list')
    if not all(any(s.startswith(prefix) for s in lines) for prefix in (
            'transition 753 frame 760 mode 30 ', 'transition 1092 frame 1099 mode 6 ',
            'tick 1597 mode 6 step 2 result 5 pc 30')):
        raise ValueError('room, PDA or save transition')
    other = reload.read_text().splitlines()
    again = {int(s[1]):s for s in map(str.split, other) if s[0] == 'mail'}
    if again[800][10:] != rows[867][10:] or again[900][3:5] != ['5','1'] or (
            again[900][10:] != ['109/198','110/198','111/196']):
        raise ValueError('cross-loaded mailbox or second selection')
    return lines, other


def compare(oracle, frames, device, log):
    if device.read_bytes() != (oracle/'device.bin').read_bytes():
        raise ValueError('EUR backup differs')
    ds = np.loadtxt(oracle/'rows.txt', dtype=np.int64)
    if not np.array_equal(ds[:,0], np.arange(-7,2200)):
        raise ValueError('missing DS ticks')
    # The harness logs pre-input state. The oracle observes after retro_run.
    # Pixels on both sides are the display captured in the current iteration.
    rows = [s for s in map(str.split,log.read_text().splitlines()) if s[:1]==['mail'] and s[2]=='30']
    ticks = np.array([int(s[1])-1 for s in rows])
    if not np.array_equal(ticks, ds[ds[:,2]==30,0]):
        raise ValueError('mail frame range mismatch')
    flags = np.array([[int(pair.split('/')[1]) for pair in s[10:]] for s in rows])
    np.testing.assert_array_equal(flags, ds[ticks+7,7:10])
    page = ds[ticks+7,4] == [int(s[3]) for s in rows]
    # Report the exact sampling windows. Do not shift either observation.
    def runs(values):
        return [(int(group[0]),int(group[-1]))
                for group in np.split(values,np.flatnonzero(np.diff(values)!=1)+1) if group.size]
    print('different pages',runs(ticks[~page]))
    print('unchanged EUR counter',runs(ticks[ds[ticks+7,1]==ds[ticks+6,1]]))
    def screens(path):
        return np.memmap(path, dtype='<u2', mode='r', shape=(2207,2,192,256))[ticks+7]
    delta = (screens(frames) != screens(oracle/'screens.bin')).sum(axis=(2,3))
    exact = (delta == 0).sum(axis=0)
    print('EUR backup identical, page matches',page.sum(),'of',len(ticks),
          'exact screens',*exact,'pairs',np.all(delta==0,axis=1).sum())
    for label, mask in [('page',~page),('pixels',delta.any(axis=1))]:
        if mask.any():
            print('first',label,'difference',ticks[mask][0])
    if page.sum() < 326 or exact[0] < 312 or exact[1] < 203 or np.all(delta==0,axis=1).sum() < 203:
        raise ValueError('mail regression')


def run(rom, source, out):
    original = source.read_bytes()
    out.mkdir()
    os.environ['GX_TEST_MAIL'] = '1'
    reports = []
    for target in ('host','win'):
        play(rom, out, target, read, 2200, source, frames=target=='host')
    saved = (out/'host.bin').read_bytes()
    if saved == original or saved != (out/'win.bin').read_bytes():
        raise ValueError('missing or divergent write')
    for target, other in [('host','win'),('win','host')]:
        folder = out/('reload-'+other)
        folder.mkdir()
        device = (out/(target+'.bin')).resolve()
        play(rom, folder, other, second, 1270, device)
        reports.append(check(out/(target+'.log'),folder/(other+'.log')))
        if (folder/(other+'.bin')).read_bytes()!=saved or device.read_bytes()!=saved:
            raise ValueError('unexpected write on second visit')
    if reports[0]!=reports[1] or source.read_bytes()!=original:
        raise ValueError('trace mismatch or changed source')
    (out/'inputs.txt').write_text(''.join(f'{read.get(t,0)}\n' for t in range(2200)))
    print('PDA, save, cross-load and second message passed')


if __name__ == '__main__':
    if sys.argv[1] == 'compare':
        out, oracle = map(Path,sys.argv[2:])
        compare(oracle,out/'host.rgb555',out/'host.bin',out/'host.log')
    else:
        run(Path(sys.argv[1]).resolve(),Path(sys.argv[2]).resolve(),Path(sys.argv[3]))
