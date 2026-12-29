# EUR solo migration to 0fa037be

The isolated branch migration/solo-0fa037 starts from the official revision
0fa037be808c79008a020a8c3bd9e994019a2bd2. The reference before replay is
36f123785c88ae04600743c1dcd1e1175d618c9e on review/solo-five-b919.
The old upstream boundary is 34a5ddd1a4a3d98dfe422423625a01700db1039e.

Git replayed 836 commits without a conflict. The merge commit was flattened.
The native tree at fdf8e96be matched the reference before migration.
The four patch IDs match in order.

| Before | Replayed | Purpose |
| --- | --- | --- |
| 2148a5c58 | 5c1973249 | Trigger calls and defined writes |
| 4896cce5c | cfe20ffe2 | Base link and event proofs |
| 59d3462c9 | cd91c0b51 | Trigger insertion contract |
| 36f123785 | fdf8e96be | Rope key storage and consumption |

## Source selection

The full upstream delta has 54,046 paths without rename inference.
EUR config pairs 23,053 symbols by segment, address and kind. Of these,
4,254 functions, 7,572 data symbols and 679 BSS names changed.
The port now uses the new names in calls, assembly storage and registries.

For each platform the clean compiler dependencies contain 2,339 directly
compiled and 1,181 included upstream C files. All 3,520 are in the current
tree. The pre-rebase reference used 3,521. Width and height now share
gScriptSpriteSizes. Four interior labels are accessed through their owning
tables for sprite size, button style, duel bonus and field effect set.
The 983 source fallbacks in the older pilot correspond to 982 current C
files plus the typed Rope resolver already present at 36f123785.
All 64 extra wrapper dependencies on ov002_core.h resolve locally.
The official Nitro files ending in .legacy.c are upstream source files.

The x64 paths preserve the Nitro file position at offset 0x2c, 32-bit
serialized handles and native addresses for live pointers. Save uses offsetof
and member addresses under GX_DIRECT. The layout witness exercises the
760 count bytes, 1,520 mark bytes and 16 bonus bytes separately in the
6,924-byte image. Three AI callers use the same Ov002CardStats type as
the native readers. No source generation or Git access is part of the build.

Linux object failures fell from 1,980 to 463, 198, 154, 86, seven and zero.
The joint pass at 154 reported 147 Win64 objects. The remaining link failure
was an interior button style label. The title test needed the new save members.
pc.mk scopes compiler warning exceptions to named objects for unused
parameters, multicharacter literals, signed comparisons and aggregate braces.

## Verification

The code revision is 6f3b0ecf9a4f9fa6a931d8be71ac92d222b88d30.
Use an empty export of that tree with the normal CC, WINCC, WINAR and
SOURCE_DATE_EPOCH settings. From native/ run the following commands.

```sh
make -r -f pc/release.mk all windows release-windows
make -r -f tests/title.mk title-run
make -r -f pc.mk build/direct/host/resource-eur build/direct/win64/resource-eur.exe
python3 -B tests/review_ledger.py build/direct
bash tests/solo_linked.sh host
bash tests/solo_linked.sh win64
```

The last two commands require ROM and RESOURCE_DIR pointing at the private
EUR image and local record directory. WINE points at a network-isolated
launcher for Win64. The battle fixture redirects discard only on a temporary
copy of the compiled start object. The separate key fixture uses the actual
producer and consumer from the archive.

| Witness | Checked on each platform |
| --- | --- |
| QueueSendDeckTop and ResolveMagicalHats | 512 deck cases and 1,216 transitions. Exact events and state match the linked 36f123785 Linux reference |
| ResolveCollectedPower | 3,100 placements and resolutions including a missing previous link at depth one |
| 021e2e80, now Ov002_QueuePackedEffect | 12,672 reaction pairs and 24,576 insertions within 32 pending and 16 reply slots |
| StartRopeOfLife | 28,800 battle batches and 162 defined key transfers including order and identity |

The ordinary pc-check subset excludes the full-list and promotion-limit
scenarios. No excluded or interrupted case was replayed. The old audit
inventory remains at 1,487 justified, 112 restored and 28 open.
review_ledger.py verifies the original population fingerprint and resolves
all 1,627 addresses to unique exports on both targets. The previous attack
and pack reference fixtures and the revised upstream files are fingerprinted
separately. This verifies file identity only. It does not re-establish those
historical differential comparisons against the new upstream.

## Clean run

The archive export contained no .git directory. Both builds completed with
zero errors. Each libgxpc.a contains 5,396 objects. The final compiler lists
for all, windows and release-windows contain 5,401 host and 5,403 Win64
objects including the check helpers and PE entry point. The stripped PE
matched the worktree build byte for byte with SOURCE_DATE_EPOCH=1798498561.

The Linux title-run boot and offline Wine gx-duel.exe --play boot both
completed 600 neutral frames. Each log and fresh backup matched its own
36f123785 witness. The save-script write, reopen, read and cancel paths
matched the existing 262,144-byte witnesses and each other across platforms.
Native Windows and a full campaign were not exercised.

| Artifact | SHA-256 |
| --- | --- |
| Win64 release | 76ac1d9a914096c117efd8b20bdf0477f0acc9efeac061605420a52a8cf9fa2a |
| Fresh | 6e2e04c2e406834275d1c8573c86f1194ad55a7407f61452e73faac05737c622 |
| Cancelled | 3b874d3ba46c638fc3094f8e92fb744ca974893873f8885f54e23760f9b6311b |
| Saved | 35e57358889d5ee8f2e1a85249a196f42a493ee54365712a0e251caf7eed8985 |
| Departure trace | 1e71467c8574dab3c9f882671714ba9fb7a2121027ec45d15597d21efa8e662b |
