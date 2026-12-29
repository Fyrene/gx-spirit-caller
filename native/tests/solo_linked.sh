#!/usr/bin/env bash
# From native/ after pc.mk all windows. A private EUR data directory
# containing duel-records.bin is needed only for the equip fixture.
set -euo pipefail
target=${1:?host or win64}
b=build/direct/$target
o=$b/solo-linked
mkdir -p "$o"
case "$target" in
    host) compiler=${CC:-cc} ;;
    win64) compiler=${WINCC:-x86_64-w64-mingw32-gcc} ;;
    *) exit 2 ;;
esac
read -ra cc <<< "$compiler"
flags=(-DGX_DIRECT -DGX_ORDINARY_ONLY -I. -Ipc -I../include -I../libs/nitro/include
       -std=c11 -O2 -Wall -Wextra -Werror -fno-strict-aliasing)
build() {
    local name=$1
    shift
    "${cc[@]}" "${flags[@]}" "$@" -x none "$b/libgxpc.a" -lm -o "$o/$name.exe"
}
build reaction tests/review_{reaction_pair,reaction_ref,secondary_ref,insert_ref}.c
build equip -x c tests/review_equip_placement.inc
# Observe only this caller's discard. Leave the production archive intact.
objcopy --redefine-sym Ov002_DiscardHandCardAsCost=test_discard \
    "$b/resolve/Ov002_StartRopeOfLife.o" "$o/start.o"
build battle -Dpc_call_test_start=pc_call_Ov002_StartRopeOfLife "$o/start.o" -x c tests/review_rope_source.inc
build pc tests/pc-check.c "$b"/{card_text_suite,sprite_pools,storage_check,storage_view}.o
build departures tests/linked_departures.c
build layout tests/review_layout.c
build rope -DGX_LINKED_ROPE -x c tests/review_rope.inc
if [[ ${2:-} == --build-only ]]; then exit 0; fi
out=$PWD/$o
rom=${ROM:?absolute EUR path}
runner=()
if [[ $target == win64 ]]; then
    runner=("${WINE:-wine}")
    rom=Z:$rom
fi
cd "${RESOURCE_DIR:?EUR data directory}"
for test in pc layout reaction battle rope; do "${runner[@]}" "$out/$test.exe"; done
"${runner[@]}" "$out/equip.exe" "$rom"
"${runner[@]}" "$out/departures.exe" "depart-$target.bin"
# Identical fixture linked against the 36f123785 Linux archive.
echo "1e71467c8574dab3c9f882671714ba9fb7a2121027ec45d15597d21efa8e662b  depart-$target.bin" | sha256sum -c -
