#!/bin/bash
# Run in native with the same direct C objects as gx-duel.exe.
set -euo pipefail
: "${ROM:?Set ROM to your EUR cartridge image}"
map=${1:?GXM2 directory under build}
entry=${2:?Entry reference directory under build}
reference=${3:?Directory from dice_reference.py --home}
work=$(mktemp -d build/return-room.XXXXXX)
echo "$work"
unset GX_TEST_SAVE_SCRIPT GX_TEST_DEFEAT GX_TEST_BACKUP_NEW
export RESOURCE_DIR=build SHUFFLE_SETUP="build/$map/map-full.bin"
export GX_TEST_JANKEN=1 GX_MAP_KEYS="$map/keys.txt" GX_CONTINUE_KEYS=../tests/map-dice.txt
export GX_EXPECT_STACK="$entry/scene-stack.bin" GX_EXPECT_REQUEST="$entry/eur-entry.bin"
export GX_AFTER_DICE=../tests/map-third.txt GX_FLIP_KEYS=../tests/map-flip.txt
export GX_MAP_RESULT=../tests/map-result.txt GX_RESULT_TRACE=1 GX_RESULT_HELD=1
export GX_ROOM_KEYS=../tests/return-room.txt
make -s -j3 -f tests/backup.mk backup-tests duel-windows
for target in host win; do
    mkdir "$work/$target"
    export GX_ROOM_SAVE="${work#build/}/$target/save.bin"
    export GX_ROOM_SCREENS="${work#build/}/$target/camp.raw"
    goal=test-entry
    if [[ $target == win ]]; then goal=test-entry-windows; fi
    make -s -j3 -f pc.mk "$goal" >"$work/$target.log" 2>&1 || {
        tail -40 "$work/$target.log" >&2
        exit 1
    }
done
python3 -B tests/compare_home.py "$reference" "$work/host.log" "$work/host" "$work/win.log" "$work/win"
for image in "$reference"/image-*.bin; do
    build/direct/host/backup-test oracle "$reference/device.bin" "$image"
    wine build/direct/win64/backup-test.exe oracle "$reference/device.bin" "$image"
done
rom=$(realpath "$ROM")
for source in "$work/host/save.bin" "$reference/device.bin"; do
    before=$(sha256sum "$source")
    file=$(realpath "$source")
    log="$work/$(basename "$source").log"
    (cd build && wine direct/win64/gx-duel.exe "Z:$rom" duel-records.bin pc-scripts.bin \
        "--resume-test=Z:$file" 180) >"$log" 2>&1
    grep 'campaign mode 6' "$log"
    grep 'Closed after 180 frames' "$log"
    test "$before" = "$(sha256sum "$source")"
done
