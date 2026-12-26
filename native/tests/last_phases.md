# Remaining EUR chain phases

The start for 0x0fee reads `Ov002Duel.selectedPlayer` (original global
block + 0xd70, integer player index). The choice for 0x1445 reads the
original nine-bit copy field and card ID from `PcTrigger`, preserves the
`< 3` test, and forwards the previous record at native pointer width.
Neither callback changes the game rule or the original return values.

`last_phases_test.c` uses observers for the two providers. It exercises
both player indices, every 16-bit copy field value, both sides of the
threshold, NULL and non-NULL previous records, and return forwarding.
`last_phases_dispatch.c` uses the real effect table, queue and provider
functions from the native archive. It verifies both sides, the queued
player flag, idempotence, and the early return of the choice callback.
The delegated choice path is tested with the observer, not through an
entire natural duel. This is not a DS differential playback certificate.

Run from `native/` with an up-to-date native archive built via `pc.mk`:

```sh
flags='-DGX_DIRECT -I. -Ipc -I../include -I../libs/nitro/include -std=c11 -O2 -Wall -Wextra -Werror -fno-strict-aliasing'
mkdir -p build/last-phases
cc $flags tests/last_phases_test.c pc/resolve/Ov002_StartCocoonOfEvolution.c pc/resolve/func_ov002_02242570.c -o build/last-phases/unit
cc $flags tests/last_phases_dispatch.c build/direct/host/libgxpc.a -lm -o build/last-phases/dispatch
build/last-phases/unit
build/last-phases/dispatch
```

The equivalent native Windows x64 commands use `zig cc -target x86_64-windows-gnu`
with the same flags and `build/direct/win64/libgxpc.a`. The tests do not
need a ROM or a save file.

On 2026-12-26, the observer tests passed under Linux and Wine (131072
cases plus both players). Real dispatch tests passed on both targets,
using a copied archive and separately compiled changed dispatcher and
callbacks from this review branch. Census against all four EUR tables:
125/125 start, 74/74 choice, 1706/1706 entries with both phases covered.
Full clean build, full ABI audit and natural DS/PC duel traces remain
necessary before merging into the active port.
