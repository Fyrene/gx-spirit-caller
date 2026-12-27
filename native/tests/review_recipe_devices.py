"""Validate the recipe test's four private devices against the EUR repaired image."""
from pathlib import Path
import struct
import sys
import zlib


def verify(reference, folder):
    repaired = reference.read_bytes()
    if len(repaired) != 0x40000:
        raise ValueError('bad reference length')
    full = (folder/'host.bin').read_bytes()
    erased = (folder/'host-erase.bin').read_bytes()
    if full != (folder/'win.bin').read_bytes() or erased != (folder/'win-erase.bin').read_bytes():
        raise ValueError('target mismatch')
    expected = bytearray(repaired)
    deleted = bytearray(full)
    for i in range(50):
        base = 0x10000 + 512*i
        record = full[base+8:base+300]
        if len(record) != 292 or record[0] != 1+i%5 or record[1:9] != f'Test {i:02d}\0'.encode():
            raise ValueError(f'wrong name or language at slot {i}')
        if struct.unpack_from('<I',record,28)[0] != 40:
            raise ValueError(f'wrong deck count at slot {i}')
        struct.pack_into('<II',expected,base,0x59475243,zlib.crc32(record))
        expected[base+8:base+300] = record
        deleted[base:base+4] = bytes(4)
    if expected != full or deleted != erased:
        raise ValueError('header, CRC, erase or neighbor mismatch')
    print('50 CRCs, 50 erasures, Linux and Wine identical')


if __name__ == '__main__':
    verify(*map(Path,sys.argv[1:]))
