# Private test input in a fresh directory, never part of the production build.
set -eu
: "${WINCC:?provide the Windows compiler}"
out=$(mktemp -d "$PWD/build/review-person.XXXXXX")
echo "$out"
python3 -B - "$1" "$out/tables" <<'PY'
from pathlib import Path
import struct,sys
from overlay_data import backwards
rom=Path(sys.argv[1]).read_bytes()
start,_,base,n=struct.unpack_from('<4I',rom,32)
raw=rom[start:start+n]
image=backwards(raw,n+struct.unpack_from('<I',raw,n-4)[0])
with open(sys.argv[2],'xb') as f:
    for address,size in [(0x020b4d60,1392),(0x020b4b1c,184)]:
        f.write(image[address-base:address-base+size])
PY
flags="-std=c11 -O2 -Wall -Wextra -Werror -fno-strict-aliasing"
cc $flags tests/review_person.c build/direct/host/libgxpc.a -lm -o "$out/check"
$WINCC $flags tests/review_person.c build/direct/win64/libgxpc.a -lm -o "$out/check.exe"
cd "$out"
./check tables
wine ./check.exe tables
