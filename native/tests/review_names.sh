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
cd build/solo
"$root/build/direct/host/review-names" "$rom" "$dir/host.bin"
wine "$root/build/direct/win64/review-names.exe" "Z:$rom" "Z:$dir/win.bin"
cmp "$dir/host.bin" "$dir/win.bin"
cd "$root"
python3 -B tests/review_deck_names.py "$rom" "$dir/host.bin" "$dir/win.bin"
