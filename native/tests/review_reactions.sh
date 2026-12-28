#!/usr/bin/env bash
# Run from native/ with the two current direct archives and WINCC.
set -eu
: "${WINCC:?set WINCC to the Win64 compiler command}"
# EUR 021e2e80 line 50 compares int to unsigned. Keep the warning visible
# in this reference TU. All other tests and production keep strict flags.
flags="-DGX_DIRECT -I. -Ipc -I../include -I../libs/nitro/include -std=c11 -O2 -Wall -Wextra -Werror -fno-strict-aliasing"
src="tests/review_reaction_pair.c tests/review_reaction_ref.c tests/review_secondary_ref.c"
cc ${flags/-Werror/} -c tests/review_insert_ref.c -o build/direct/host/review-insert-ref.o
cc $flags $src build/direct/host/review-insert-ref.o build/direct/host/libgxpc.a -lm -o build/direct/host/review-reaction-pair
$WINCC ${flags/-Werror/} -c tests/review_insert_ref.c -o build/direct/win64/review-insert-ref.o
$WINCC $flags $src build/direct/win64/review-insert-ref.o build/direct/win64/libgxpc.a -lm -o build/direct/win64/review-reaction-pair.exe
build/direct/host/review-reaction-pair
wine build/direct/win64/review-reaction-pair.exe
