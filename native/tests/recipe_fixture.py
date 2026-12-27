"""Make an exclusive test device with three recipes and one bad checksum."""
from pathlib import Path
import struct
import sys
import zlib


def fixture(source, snapshot, output):
    image = bytearray(source.read_bytes())
    data = snapshot.read_bytes()
    if len(image) != 0x40000 or len(data) != 0xca88:
        raise ValueError('expected a test device and the EUR store from mail_reference --deck')
    for slot in (0, 31, 49, 17):
        address = 0x10000 + 512 * slot
        deck = bytearray(data[:292])
        deck[1:26] = f'Slot {slot}'.encode().ljust(25, b'\0')
        struct.pack_into('<II', image, address, 0x59475243, zlib.crc32(deck) ^ (slot == 17))
        image[address+8:address+300] = deck
    with output.open('xb') as dest:
        dest.write(image)


if __name__ == '__main__':
    fixture(*map(Path, sys.argv[1:]))
