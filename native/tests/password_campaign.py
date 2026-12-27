"""Continue from the first post-duel save and use the Academy password machine."""
from pathlib import Path
import os
import sys
import numpy as np
from opening_campaign import play
from shop_campaign import route


def inputs():
    keys = {t:k for t,k in route(False).items() if t < 5753}
    keys[5670] = 128
    x, y, t = 1, 0, 5830
    # Eight digits for card 4012, then OK.
    for digit in [4,1,3,9,2,8,9,1,None]:
        a,b = (0,0) if digit is None else ((digit-1)%3+1,3-(digit-1)//3)
        while x != a:
            keys[t] = 16 if a > x else 32
            x += 1 if a > x else -1
            t += 9
        while y != b:
            keys[t] = 64 if b > y else 128
            y += 1 if b > y else -1
            t += 9
        keys[t] = 1
        t += 12
    keys[t+450] = keys[t+520] = 1
    keys.update(dict.fromkeys(range(t+600,t+720,15),2))
    return keys,t+850


def verify(rom, source, out):
    keys, n = inputs()
    out.mkdir()
    os.environ['GX_TEST_PASSWORD'] = '1'
    original = source.read_bytes()
    (out/'input').write_text(''.join(f'{keys.get(i,0)}\n' for i in range(n)))
    for target in ('host','win'):
        lines = play(rom,out,target,keys,n,source,frames=True)
        modes = [int(line.split()[5]) for line in lines if line.startswith('transition ')]
        if modes != [6,4,8,32,8] or source.read_bytes()!=original or (out/(target+'.bin')).read_bytes()!=original:
            raise ValueError((target,modes,'route or test save'))
        a = rows(out,target)
        if not (a[0,-3:].tolist()==[513,0,0] and a[-1,-3:].tolist()==[13,500,1] and
                any((a[:,4]==4012)&(a[:,5]==500))):
            raise ValueError((target,'purchase'))
        if target=='host':
            host = a
        else:
            np.testing.assert_array_equal(host,a)
        print(target,'password and return',a[0,0],a[-1,0],flush=True)


def rows(out,target):
    return np.array([list(map(int,line.split()[1:])) for line in (out/(target+'.log')).read_text().splitlines()
                     if line.startswith('password ')],dtype=np.int64)


def compare(out, ref):
    ds = np.loadtxt(ref/'rows.txt',dtype=np.int64)
    ds = ds[ds[:,2]==32]
    images = lambda path: np.memmap(path,dtype='<u2',mode='r').reshape(-1,2,192,256)
    expected = images(ref/'screens.bin')
    for target in ('host','win'):
        a = rows(out,target)
        t,i,j = np.intersect1d(ds[:,0],a[:,0],return_indices=True)
        match = np.all(ds[i,3:]==a[j,1:],axis=1)
        if not len(t) or not np.any(match & (a[j,-3]==13)):
            raise ValueError('missing EUR purchase')
        pixels = images(out/(target+'.rgb555'))
        eq = np.array([np.all(pixels[k+7]==expected[k+7],axis=(1,2)) for k in t])
        print(target,'EUR states',match.sum(),'of',len(t),'first difference',t[~match][:1],
              'screens',eq.sum(0),'pairs',eq.all(1).sum(),'first visual difference',t[~eq.all(1)][:1])


def persist(rom, source, out):
    from shop_campaign import second_generation, inventory
    from opening_campaign import CASES
    import struct
    out.mkdir()
    original = source.read_bytes()
    keys,_ = inputs()
    # Replay the same return-to-dorm controls relative to the Academy return.
    keys.update({t-(7810-6849):k for t,k in route(True).items() if t>=8020})
    (out/'input').write_text(''.join(f'{keys.get(t,0)}\n' for t in range(9300)))
    os.environ['GX_TEST_INVENTORY'] = '1'
    for target, other in [('host','win'),('win','host')]:
        lines = play(rom,out,target,keys,9300,source)
        if [int(s.split()[5]) for s in lines if s.startswith('transition ')] != [6,4,8,32,8,4,6]:
            raise ValueError('campaign return')
        device = out/(target+'.bin')
        before = device.read_bytes()
        data = second_generation(original,before)
        if struct.unpack_from('<I',data,0xa60)!=(13,) or struct.unpack_from('<HH',data,0x185e)!=(500,1):
            raise ValueError('incorrect DP or purchase counters')
        if data[0xc74+3]>>4 != 3 or data[0xf6c+7]&65 != 65:
            raise ValueError('card 4012 count or acquisition flags')
        folder = out/('reload-'+other)
        folder.mkdir()
        play(rom,folder,other,{**CASES['skip'][1],510:16,540:1},1200,device)
        if original!=source.read_bytes() or device.read_bytes()!=before or (folder/(other+'.bin')).read_bytes()!=before:
            raise ValueError('unexpected write')
        log = (folder/(other+'.log')).read_text().splitlines()
        result,cards = inventory(log,1199)
        if result[0]!=13 or cards!=data[0xc74:0xc74+730]:
            raise ValueError('cross-load')
        print(target,'two valid saves, reloaded by',other,flush=True)
    if (out/'host.bin').read_bytes()!=(out/'win.bin').read_bytes():
        raise ValueError('native save mismatch')

def compare_save(source, out, ref):
    from shop_campaign import second_generation
    original = source.read_bytes()
    expected = second_generation(original,(ref/'device.bin').read_bytes())
    for target in ('host','win'):
        data = second_generation(original,(out/(target+'.bin')).read_bytes())
        differences = [i for i,(a,b) in enumerate(zip(data,expected)) if a != b]
        if (data[0xa60:0xa64]!=expected[0xa60:0xa64] or data[0xc74:0x156c]!=expected[0xc74:0x156c]
                or data[0x185e:0x1862]!=expected[0x185e:0x1862]):
            raise ValueError((target,'EUR points, cards, marks or counters'))
        print(target,'EUR payload differences',len(differences),[hex(i) for i in differences])

if __name__ == '__main__':
    if sys.argv[1]=='compare':
        compare(Path(sys.argv[2]),Path(sys.argv[3]))
    elif sys.argv[1]=='compare-save':
        compare_save(*(Path(v) for v in sys.argv[2:]))
    elif sys.argv[1]=='save':
        persist(*(Path(v).resolve() for v in sys.argv[2:]))
    else:
        verify(*(Path(v).resolve() for v in sys.argv[1:]))
