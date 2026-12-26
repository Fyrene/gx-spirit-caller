#!/bin/bash
# Local test devices only. Each process starts without any previous file state.
set -euo pipefail
map=${1:?GXM1 file required}
work=$(mktemp -d build/backup-test.XXXXXX)
echo "$work"
host=build/direct/host/backup-test
win=build/direct/win64/backup-test.exe
for damage in 0 1 2 8; do
    linux="$work/linux-$damage.bin"
    windows="$work/windows-$damage.bin"
    "$host" create "$linux" "$damage" "$map"
    wine "$win" create "$windows" "$damage" "$map"
    cmp "$linux" "$windows"
    sum=$(sha256sum "$linux" "$windows")
    wine "$win" read "$linux" "$damage"
    "$host" read "$windows" "$damage"
    test "$sum" = "$(sha256sum "$linux" "$windows")"
done
