"""Bit-width reference for Nitro divider and sqrt registers in EUR."""
from itertools import product
from math import isqrt
from pathlib import Path
from random import Random
import subprocess
import sys


def signed(x, bits=32):
    half = 1 << (bits-1)
    return (x+half) % (2*half) - half


def div(x, y):
    if not y:
        return 1 if x < 0 else -1
    return signed(abs(x)//abs(y) * (-1 if (x < 0) != (y < 0) else 1), 64)


def root(v):
    return isqrt(4*sum(x*x for x in v) % (1 << 64))


def mag(v):
    # ADD then ASR #1 at 0208c334 and 0208c034.
    return signed(root(v)+1) >> 1


def norm(v):
    scale = div(1 << 56, signed(sum(x*x for x in v), 64)) * signed(root(v))
    return [signed(scale*x+(1 << 44), 64) >> 45 for x in v]


def expected(a, b, c):
    q = div(a << 32, b)
    v = a, b, c
    d = signed(a-c), signed(b-a), signed(c-b)
    short = [signed(x, 16) for x in v]
    return [q, signed((q+0x80000) >> 20), div(1 << 44, b),
            (isqrt(max(a, 0) << 32)+512) >> 10, mag(v), mag(d),
            *norm(v), *[signed(x, 16) for x in norm(short)]]


edges = [-2**31, -2**30, -32768, -4096, -1, 0, 1, 4096, 32767,
         2**30-1, 2**30, 2**31-1]
rng = Random(34)
cases = list(product(edges, repeat=3))
cases += [tuple(signed(rng.getrandbits(32)) for _ in range(3)) for _ in range(4096)]
inputs = ''.join('%d %d %d\n' % v for v in cases)
errors = 0
for exe in sys.argv[1:]:
    cmd = ['wine', exe] if Path(exe).suffix == '.exe' else [exe]
    rows = subprocess.check_output(cmd, text=True, input=inputs).splitlines()
    counts = [0]*12
    for v, line in zip(cases, rows, strict=True):
        for i, (actual, ref) in enumerate(zip(map(int, line.split()), expected(*v), strict=True)):
            if actual != ref:
                counts[i] += 1
                errors += 1
    print(exe, len(cases), 'mismatches', counts)
sys.exit(bool(errors) or len(sys.argv) != 3)
