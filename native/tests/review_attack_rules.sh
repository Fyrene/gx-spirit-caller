# Private differential test only. Build two renamed EUR functions outside the
# game tree, keeping the native provider archive unchanged.
set -eu
: "${WINCC:?provide the Windows compiler}"
root=$PWD
rom=$(realpath "$1")
out=$(mktemp -d "$root/build/review-attack.XXXXXX")
echo "$out"
src=../src/overlay002
test "$(grep -Fc '(u32)data_ov002_022cf16c' "$src/Ov002_CanAttackMonster.c")" = 1
sed 's/(u32)data_ov002_022cf16c/data_ov002_022cf16c/' "$src/Ov002_CanAttackMonster.c" >"$out/attack.c"
sed '/^        case 5:$/i\            /* fall through */
' "$src/Ov002_GetSlotController.c" >"$out/control.c"
flags="-std=c11 -O2 -Wall -Wextra -Werror -fno-strict-aliasing"
for target in host win64; do
    compiler=cc
    suffix=
    if [ "$target" = win64 ]; then compiler=$WINCC; suffix=.exe; fi
    $compiler $flags -DOv002_CanAttackMonster=eur_attack -c "$out/attack.c" -o "$out/$target-a.o"
    $compiler $flags -DOv002_GetSlotController=eur_controller -c "$out/control.c" -o "$out/$target-c.o"
    $compiler $flags -DGX_DIRECT -I. -Ipc -I../include -I../libs/nitro/include tests/review_attack_rules.c \
        "$out/$target-a.o" "$out/$target-c.o" "build/direct/$target/libgxpc.a" -lm -o "$out/$target$suffix"
done
cd build/solo
"$out/host" "$rom"
wine "$out/win64.exe" "Z:$rom"
