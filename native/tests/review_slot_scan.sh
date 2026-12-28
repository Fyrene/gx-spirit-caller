#!/usr/bin/env bash
# Run in native with WINCC and WINEPREFIX set after review_duel_bank.py.
set -eu
ulimit -c 0
rom=$(realpath "$1")
bank=$(realpath "$2")
root=$PWD
out=$(mktemp -d "$root/build/review-slot-scan.XXXXXX")
echo "$out"
flags="-std=c11 -DGX_DIRECT -O2 -Wall -Wextra -Werror -fno-strict-aliasing -I. -Ipc -I../include -I../libs/nitro/include"
for abi in host win64;do
    for side in native eur;do
        exe=$out/$abi-$side
        set -- tests/review_slot_scan.c
        if [ "$side" = eur ]; then
            for addr in 02253bec 02253d2c 0225490c 02267644;do
                set -- "$@" "$bank/func_ov002_$addr/$abi-eur.o"
            done
        fi
        set -- "$@" "build/direct/$abi/libgxpc.a" -lm
        if [ "$abi" = host ];then
            ${CC:-cc} $flags "$@" -o "$exe"
            (cd build/solo && "$exe" "$rom" "$exe.bin")
        else
            $WINCC $flags "$@" -o "$exe.exe"
            (cd build/solo && wine "$exe.exe" "Z:$rom" "Z:$exe.bin")
        fi
        cmp "$out/host-native.bin" "$exe.bin"
    done
done
