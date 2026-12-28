#!/usr/bin/env bash
# Run from native/ with the two current archives and private EUR assets.
set -eu
: "${WINCC:?set WINCC to the Win64 compiler command}"
root=$PWD
rom=$(realpath "${1:?pass the EUR ROM path}")
flags="-DGX_DIRECT -I. -Ipc -I../include -I../libs/nitro/include -std=c11 -O2 -Wall -Wextra -Werror -fno-strict-aliasing"
cc $flags tests/review_names.c tests/review_keyboard_name.c build/direct/host/libgxpc.a -lm -o build/direct/host/review-names
$WINCC $flags tests/review_names.c tests/review_keyboard_name.c build/direct/win64/libgxpc.a -lm -o build/direct/win64/review-names.exe
dir=$(mktemp -d "$root/build/review-names.XXXXXX")
echo "$dir"
python3 -B - "$rom" "$dir/drag.bin" <<'PYDATA'
from pathlib import Path
from prepare import read_file
from overlay_data import overlay
import sys
rom=Path(sys.argv[1]).read_bytes()
raw=read_file(rom,'card/CARD_5bg26.bin')
assert raw[16:20]==b'PALT' and raw[540:544]==b'OBJD'
assert all(raw[i:i+4]==b'OBJD' for i in range(1616,len(raw),1076))
base,ov=overlay(rom,6)
places=b''.join(ov[a-base:a-base+12*n] for a,n in [(0x21cc0dc,2),(0x21cc3a0,9)])
Path(sys.argv[2]).write_bytes(read_file(rom,'bin/CARD_IntID.bin')+raw+places)
PYDATA
cd build/solo
"$root/build/direct/host/review-names" "$rom" "$dir/host.bin" "$dir/drag.bin"
wine "$root/build/direct/win64/review-names.exe" "Z:$rom" "Z:$dir/win.bin" "Z:$dir/drag.bin"
cmp "$dir/host.bin" "$dir/win.bin"
cd "$root"
python3 -B tests/review_deck_names.py "$rom" "$dir/host.bin" "$dir/win.bin"
