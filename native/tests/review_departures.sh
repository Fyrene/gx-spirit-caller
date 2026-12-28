# Isolated differential driver. No output is linked to the game.
set -eu
: "${WINCC:?provide the Windows compiler}"
root=$PWD
rom=$(realpath "$1")
out=$(mktemp -d "$root/build/review-depart.XXXXXX")
echo "$out"
src=../src/overlay002
# ARM long is 32 bits. The event is passed by value, including on LP64.
buffer=Ov002_QueueDestroyCardInBattleBuffer
test "$(grep -c 'unsigned long' "$src/$buffer.c")" = 1
sed 's/unsigned long/unsigned int/g;s/!Ov002_GoesToGrave(packed)==0/(!Ov002_GoesToGrave(packed))==0/' "$src/$buffer.c" >"$out/$buffer.c"
echo '_Static_assert(sizeof(Event)==4 && sizeof(Obj)==20,"EUR departure");' >>"$out/$buffer.c"
sed '/^        case 0x16f9:$/i\            /* fall through */
' "$src/Ov002_QueueHandCardDeparture.c" >"$out/Ov002_QueueHandCardDeparture.c"
sed 's/if (arg3 !=/if ((unsigned)arg3 !=/' "$src/Ov002_QueueSetSlotFlag.c" >"$out/Ov002_QueueSetSlotFlag.c"
sed -e 's/DestroySlot(int a,int b,int c,/DestroySlot(int a,int b,u16 c,/' -e '/^ case 0x12d3:/i\  /* fall through */
' "$src/Ov002_QueueDependentDepartures.c" >"$out/Ov002_QueueDependentDepartures.c"
sed -f tests/review_effect_warnings.sed "$src/func_ov002_021d9828.c" >"$out/func_ov002_021d9828.c"
flags="-std=c11 -O2 -Wall -Wextra -Werror -fno-strict-aliasing -I. -Ipc -I../include -I../libs/nitro/include"
for target in host win64; do
    compiler=cc
    suffix=
    if [ "$target" = win64 ]; then compiler=$WINCC; suffix=.exe; fi
    for name in "$buffer" Ov002_SendBattleDestroyedMonster Ov002_QueueSlotDeparture func_ov002_021b4354 func_ov002_021d9778 Ov002_QueueHandCardDeparture Ov002_QueueSetSlotFlag Ov002_QueueDependentDepartures func_ov002_021d9828; do
        source=$src/$name.c
        if [ -f "$out/$name.c" ]; then source=$out/$name.c; fi
        $compiler $flags -D"$name=eur_$name" -c "$source" -o "$out/$target-$name.o"
    done
    $compiler $flags -DGX_DIRECT tests/review_departures.c "$out/$target-"*.o "build/direct/$target/libgxpc.a" -lm -o "$out/$target$suffix"
done
cd build/solo
"$out/host" "$rom"
wine "$out/win64.exe" "Z:$rom"
