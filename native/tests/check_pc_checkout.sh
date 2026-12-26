#!/usr/bin/env bash
# Run from native/. Use the current committed revision and no external ROM.
set -euo pipefail
root=$(git rev-parse --show-toplevel)
rev=$(git rev-parse HEAD)
branch=$(git symbolic-ref --short HEAD)
mkdir -p "$root/native/build"
temp=$(mktemp -d "$root/native/build/pc-check.XXXXXXXX")
trap 'rm -rf -- "$temp"' EXIT
if [[ -n ${ZIG:-} ]]; then
    zig=$(realpath "$(command -v "$ZIG")")
    export WINCC="$zig cc -target x86_64-windows-gnu" WINAR="$zig ar"
fi
export ZIG_GLOBAL_CACHE_DIR="$temp/global" ZIG_LOCAL_CACHE_DIR="$temp/local"
export CCACHE_DISABLE=1 GX_CC_CACHE=0
unset ROM
git clone --quiet --local --shared --single-branch --branch "$branch" "$root" "$temp/tree"
cd "$temp/tree/native"
test "$(git rev-parse HEAD)" = "$rev"
test ! -e build
printf 'Clean tree %s\n' "$rev"
make --no-print-directory -j3 -f pc.mk test test-windows duel-windows >"$temp/log" 2>&1 || {
    tail -n 30 "$temp/log" >&2
    exit 1
}
grep 'original readers' "$temp/log"
file build/direct/win64/pc-check.exe build/direct/win64/gx-duel.exe
printf 'Direct archive members '
ar t build/direct/win64/libgxpc.a | wc -l
if grep -Ei '(^|[[:space:]/])python[0-9.]*([[:space:]]|$)' "$temp/log"; then
    echo 'Unexpected Python invocation in direct build' >&2
    exit 1
fi
test -z "$(git status --porcelain --untracked-files=normal)"
