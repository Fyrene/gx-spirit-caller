"""Compare the first DS observation per counter. No time shifting or pixel masks."""
from pathlib import Path
import struct
import sys
import zlib
import numpy as np

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
from prepare import unpack


def read_save(path):
    data = path.read_bytes()
    if len(data) != 0x40000 or data[:10] != b'YuGiOhSS\x20\0':
        raise ValueError(f'not a formatted EUR device: {path}')
    copies = []
    for pos in (0x20000, 0x24000):
        magic, seq, size, crc = struct.unpack_from('<4I', data, pos)
        if (magic, seq) != (0x59474454, 1000000001) or not 4 <= size <= 0x1b0c:
            raise ValueError('unexpected first write')
        packed = data[pos+16:pos+16+size]
        if zlib.crc32(packed) != crc:
            raise ValueError('invalid block CRC')
        copies.append(packed)
    if copies[0] != copies[1]:
        raise ValueError('two copies disagree')
    image = copies[0] if size == 0x1b0c else unpack(copies[0])
    if len(image) != 0x1b0c:
        raise ValueError('wrong player image size')
    return image


def read_log(path):
    return np.array([list(map(int, row.split()[1:])) for row in path.read_text().splitlines()
                     if row.startswith('camp ')], dtype=np.int64)


def compare(ref, host_log, host_dir, win_log, win_dir):
    pc = read_log(host_log)
    np.testing.assert_array_equal(pc, read_log(win_log))
    clocks = np.arange(90275, 91389)
    np.testing.assert_array_equal(pc[:, 1], clocks)
    ds = np.loadtxt(ref / 'save.txt', dtype=np.int64)
    changes = np.flatnonzero(np.diff(ds[:, 8])) + 1
    if len(changes) != 1 or ds[:, 10].any():
        raise ValueError('unexpected DS write count or error')
    ds_write = ds[changes[0], 1]
    first = ds[np.unique(ds[:, 1], return_index=True)[1]]
    first = first[(first[:, 1] >= clocks[0]) & (first[:, 1] <= clocks[-1])]
    np.testing.assert_array_equal(first[:, 1], clocks)
    np.testing.assert_array_equal(pc[:, 8], first[:, 8] - ds[0, 8])
    if ds_write != 91153:
        raise ValueError(f'write moved to {ds_write}')
    print('write', ds_write, 'physical DS tick', ds[changes[0], 0])
    diff = np.flatnonzero((pc[:, 2:8] != first[:, 2:8]).any(axis=1))
    print('scene, step, room, object, PC, fold', len(pc)-len(diff), '/', len(pc))
    for k in diff[:10]:
        print(clocks[k], 'EUR', first[k, 2:8], 'native', pc[k, 2:8])
    if set(clocks[diff]) - {90673, 90789, 90790, 90791, 91153}:
        raise ValueError('new state divergence')
    sampled = clocks[::25]
    expected = np.stack([np.load(ref / f'camp-{clock}.npy').reshape(2, 192, 256)
                         for clock in sampled])
    for folder in (host_dir, win_dir):
        actual = np.fromfile(folder / 'camp.raw', '<u2').reshape(expected.shape)
        errors = (actual != expected).sum(axis=(2, 3))
        print(folder, 'exact upper/lower', (errors == 0).sum(axis=0))
        if errors.any():
            raise ValueError(f'pixel mismatch at {sampled[np.flatnonzero(errors.any(axis=1))[0]]}')
    if (host_dir / 'save.bin').read_bytes() != (win_dir / 'save.bin').read_bytes():
        raise ValueError('PC devices differ')
    native = read_save(host_dir / 'save.bin')
    eur = read_save(ref / 'device.bin')
    snapshots = sorted(ref.glob('image-*.bin'))
    if len(snapshots) != 3 or any(f.read_bytes() != eur for f in snapshots):
        raise ValueError('DS live image differs from the payload')
    changed = {i for i, (a, b) in enumerate(zip(eur, native)) if a != b}
    print('player image', len(changed), 'different bytes', sorted(map(hex, changed)))
    print('play time EUR/PC', *(int.from_bytes(b[:4], 'little') for b in (eur, native)))
    if changed - {0, 1, *range(0x81c, 0x820), 0xc28, 0xc2c, 0xc2f,
                  *range(0xc30, 0xc34), *range(0xc60, 0xc64)}:
        raise ValueError('new save divergence')


if __name__ == '__main__':
    compare(*map(Path, sys.argv[1:]))
