"""Audit successful activation-eur and resource-eur logs, GX_TEST_RESOLVERS=1."""
import collections
from pathlib import Path
import re
import struct
import sys

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
from overlay_data import overlay


def read_trace(folder, target):
    rows = []
    for prefix in ('act-', ''):
        lines = (folder / (prefix + target + '.log')).read_text().splitlines()
        calls = [tuple(map(int, line.split()[1:])) for line in lines if line.startswith('resolved ')]
        if not calls:
            raise ValueError(f'empty trace {prefix}{target}')
        rows.extend(calls)
    return rows


def verify(rom, folder):
    base, data = overlay(rom.read_bytes(), 2)
    symbols = Path('../config/eur/arm9/overlays/ov002/symbols.txt').read_text()
    addresses = {k: int(v, 16) for k, v in
                 re.findall(r'^(\w+) kind:function.*?addr:(0x[\da-f]+)', symbols, re.M)}
    tables = [(0x022c357c, 812), (0x022c08c4, 477), (0x022be1ac, 193), (0x022bf3c4, 224)]
    expected = {}
    for mode, (address, count) in enumerate(tables + tables[:1]):
        for i in range(count):
            key, callback = struct.unpack_from('<II', data, address - base + 24*i)
            if (mode, key) in expected:
                raise ValueError(f'duplicate card {mode} {key}')
            expected[mode, key] = callback
    enum = re.findall(r'^    Resolve_(\w+),', Path('pc/effects/effects.h').read_text(), re.M)
    registry = re.findall(r'^GX_(?:RESOLVE|CHAIN)\((\w+)\)', Path('pc/resolve/registry.inc').read_text(), re.M)
    hits = collections.defaultdict(set)
    host = read_trace(folder, 'host')
    win = read_trace(folder, 'win')
    for i, (left, right) in enumerate(zip(host, win, strict=True)):
        if left != right:
            raise ValueError(f'transition {i}: {left} vs {right}')
        mode, key, index, side, result = left
        if not 0 < index < len(enum) or side not in (0, 1):
            raise ValueError(left)
        name = enum[index]
        if addresses[name] != expected[mode, key]:
            raise ValueError(f'wrong EUR provider {left} {name}')
        hits[name].add(side)
    if len(set(registry)) != len(registry):
        raise ValueError('duplicate provider')
    if len(enum)!=609 or enum[0]!='None' or len(set(enum))!=len(enum):
        raise ValueError('unexpected EUR resolver population')
    if not set(registry).issubset(enum[1:]):
        raise ValueError('unmapped provider')
    for name in enum[1:]:
        if hits[name] != {0, 1}:
            raise ValueError(f'incomplete coverage for {name}: {hits[name]}')
    print(len(host), 'calls per target,', len(registry), 'registry entries exercised on both sides')
    print(len(hits), 'EUR resolvers exercised on both sides')


if __name__ == '__main__':
    verify(*map(Path, sys.argv[1:]))
