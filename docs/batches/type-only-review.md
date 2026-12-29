# Review of original-body preservation (EUR)

Base: `f821964877aa915fa299146fb14b606e0c7e7a2e`. Review branch only; the campaign implementation branch is untouched.

## Batch 1 — 81 candidates with identical generated code

The census compared existing native symbol definitions with the original EUR function bodies. Initial substitutions reconstructed 75 source bodies across 33 units; five did not actually change the existing source. One (`Ov018_Rgb555ToHsv`) was retained because the existing code explicitly avoids signed left-shift undefined behavior, and its isolated baseline did not compile in the review context.

Manual review discarded cosmetic edits, raw offset/cast substitutions that would undo correct typed access, and restorations that would reintroduce signed overflow or other nonportable behavior. The four surviving changes are:

- `Ov002_DiscardHandCard`: original direct forwarding call and conditional result.
- `func_ov002_021ba4ec`: original result variable and early return.
- `Text_IsFinished`: original conditional sequence, with the native typed text pointer.
- `func_ov002_022583b4`: original two call branches, retaining unsigned shifts and typed state accesses.

For each changed translation unit, the complete optimized assembly (including symbols, referenced constants and unwind directives; debug information off) matched the base independently with GCC on Linux and Zig targeting Win64. Both were compiled with the native project's strict warning options. No dynamic campaign test was run as part of this comparison. Identical assembly is evidence against a change to the existing native behavior, not a proof of DS equivalence. No unsafe original operations, formatting-only changes or generated C transformations are included.

## Batch 2A — the 28 remaining duel candidates that compiled on both targets

The 28 candidate diffs were checked against the EUR bodies. Eight source structures were restored without removing native bounds checks, safe unsigned shifts, typed field accesses, or common platform adapters:

- `Ov002_DiscardHandCardForHandLimit`, `func_ov002_021d7a1c`, `func_ov002_021d7c40`: original negative-index early returns.
- `func_ov002_021b025c`: explicit five Exodia checks, in original order.
- `func_ov002_0226b054`: original empty opposing deck early return.
- `func_ov002_02285984`, `func_ov002_022859b4`: original two row-copy calls through the canonical byte-copy provider, with typed row addresses and size.
- `func_ov002_022b00fc`: original side checks and nested phase selection control, keeping the native `pc_field_layout()` adapter.

The other 20 were not blindly substituted: examples include a deck-count bounds check, safe bit extraction and shifts, and an out-of-range slot guard. Localized normalizations and shared hardware/display adapters do not justify rewriting the port back into raw-memory casts. The link-packet implementation was left unchanged while multiplayer is deferred.

All five complete changed C units compiled strictly on Linux and Win64. `native/tests/type_only_restore_test.c` was linked against the isolated baseline and modified implementations, with real typed duel state and the original phase-size table, using observers at the request boundaries. Both Linux executables and both Win64 executables under Wine reported identical counts: 48 hand cases, 128 Exodia cases, 162 deck-condition cases, 256 full-state backup cases, and 12,813,312 phase coordinate/mask cases. The Linux tests link complete units with unused sections discarded. For Win64, the exact selected definitions were isolated only in temporary test units since COFF required externals from unrelated functions; full production units were separately compiled. Assertions remain active regardless of `NDEBUG`. No production build-time source generation, full campaign test, or merge into the live branch was performed.

## Batch 2B — the 115 remaining non-duel candidates that compiled on both targets

The 115 candidate diffs were checked individually. Most were typed data accesses, safety guards, canonical resource ownership, or actual DS hardware adapters. In particular, the original register addresses, fixed-width pointer offsets, unchecked array indexing, uninitialized sprite records and signed shifts were not restored merely because a compiler accepted them. Existing sprite bank ownership and error handling stay intact. The original related-card overflow behavior was not restored without proof of a bounded list.

Six useful restorations survived: `Story_LoadGoToScript` (explicit original branching with the native pending-script ownership mechanism), `SysWork_GetWeekdayAfter` (original getter with the actual `u16` return contract), `Ov011_IsPenDown`, `Ov011_IsPenLifted`, `Ov011_UpdateRadar` (canonical original map predicates), and `func_0200f01c` (original flag-update sequence with unsigned masks). All five complete units compiled strictly on both native targets. The observer test `native/tests/type_only_scene_test.c` was linked against exact selected definitions in temporary test units with the actual state types, original map getters and day getter. Baseline and modified executions on Linux and Win64/Wine matched: 64 story combinations, 983,040 weekday calculations, 576 pen cases, 1,344 radar cases and 4,096 flag patterns per executable. No game code generation or changes to the live worktree.

At this point the 224 dual-target compilable cases have been reviewed: 18 meaningful original-control restorations retained across the three commits including this one. The remaining cases either already preserve the algorithm, retain needed PC boundaries/guards, or require additional independent proof before changing production behavior. The 307 type-diagnostic cases remain a separate cohort.

## Batch 3A — additional type adaptations

A second type-only pass over the 307 original-body candidates with compiler type diagnostics borrowed only local declaration types, unambiguous member-access spellings and cast types from the native code. Of these, 56 compiled on Linux and Win64 (47 with identical full assembly). One compiled only on Linux and 250 still had diagnostics; no failure is a proof that a type-only port is impossible. The 56 were reviewed, including the two large diffs `Object3d_Update` and `Ov002_QueueDestroyCardOutsideField` whose token streams were already identical. The nine differing-code candidates would undo bounds checks, safe initialisation, correct native object sizes or hardware access adapters; they were not substituted. The useful change is restoring the original early return in `func_ov002_022b3020`. Its complete translation-unit assembly is identical on Linux and Win64 with the strict compilation options. This brings the accepted meaningful restorations to 19.

## Batch 3B — structural duel candidates with remaining diagnostics

All 59 structural duel candidates among the unresolved type-diagnostic cohort were inspected. Four useful original conditions were restored: `Ov002_EffectFitsSlot`, `func_ov002_022537f8`, `func_ov002_02280ad8`, and `func_ov002_022b3898`, with typed fields and native callback helpers retained. All four complete units compiled strictly on Linux and Win64; Win64 optimized assembly was identical. Differential witnesses in `native/tests/type_only_rules_test.c` produced identical baseline and revised results on Linux and Win64/Wine: 4,224 effect-slot cases, 8,192 field-state cases, 2,048 maximum-selection cases, and 32 HUD cases. Other candidates retain necessary pointer, layout, bounds or platform adaptations, or require stronger independent behavioral evidence before substitution. This is not a blanket proof of DS equivalence. Total accepted restorations: 23.

## Batch 3C — final static review of unresolved cases

The remaining 68 structural non-duel diffs and 123 diffs with the same control-flow/call inventory were inspected, together with the Linux-only candidate (`Ov009_LayOutDialog`, rejected on Win64 for format-string safety). No further blind substitutions passed the useful-change threshold. The main families are typed state and resource layouts, 32-bit pointer truncations, DS register addresses, resource lifetime/ownership, canonical platform adapters, safety guards and unused legacy locals. Examples: `StoryEvent_HandleDuelEnd` and `Story_LoadResultScript` keep the original script-selection arguments but queue through native ownership; `Ov006_LoadRecipes` and `Ov006_SaveRecipe` retain error handling and only update save metadata after successful I/O; `Ov020_RunQuizRounds` retains bounds handling and native history; `Ov002_AiRepliesWithTheFluteOfSummoningKuriboh` passes zero to an argument explicitly unused by its native helper, avoiding truncating a pointer. The three animation mode handlers retain the shared `SET_DIRECTION` abstraction, and the two palette transitions retain the shared fade implementation. Complex duel divergences such as `func_ov002_021f4a84`, `func_ov002_02274bc0`, and `func_ov002_022ac0c0` require a separate original-versus-native behavioral test before changing them; they are not certified by this review.

## Final count

All 531 priority candidates (224 initially dual-target compilable and 307 initially diagnosed as type-related) were triaged and their candidate diffs reviewed. 280 candidate bodies compiled on both targets after the two passes (128 had identical full assembly); 23 meaningful original control-flow restorations were accepted, including four adapted further from the unresolved cohort. The remaining 508 were left unchanged: in many cases existing native code already represents the same algorithm with necessary type/platform/safety adaptations; in others the attempted original body was not independently validated. 247 candidates (246 still unresolved and one Linux-only) have no demonstrated dual-target substitution; no claim of equivalence or impossibility is made for those cases. Three targeted differential test programs and complete-unit compile checks support the accepted patches. No full-game regression suite or DS-wide behavioral equivalence is claimed. The live Codex worktree remains untouched; this branch is a review result to integrate and retest against the latest port only when requested.

## Integration on worker/win64-34a5 after 39ad0b8fc

All 19 C units match the e8f3be883 review tree. The 23 restorations
include 3 map routines now token-identical to EUR. No gameplay fix is
inferred from source similarity. Run `make -f tests/title.mk review-tests`
with the native compiler settings. Both targets compile complete production
units and redirect only named observer boundaries in the tests. On COFF
the remaining archive is built from the same object list excluding those
exact units (there are duplicate basenames). All three suites above passed
with the same counts on Linux and Wine.

Replayed generation 127 through credits and reloading 128 with four
accelerated rounds in campaign-test. The logs and save images on both
targets match their pre-integration counterparts byte for byte. Replayed
the normal last tournament opening and post-clear Continue against the
previous independent EUR captures. Native logs unchanged. Same 1850/1880
combat states, 6091/8057 tournament and 1193/1195 Continue screen pairs.
Deal still differs at 6972. No new DS capture or physical Windows test.

Run `python3 -B tests/review_inventory.py build/direct` from native for
the common named EUR text exports. Optional --csv and --diagnostics inputs
are the original f82196487 semicolon review and third-batch-candidates.json.
Use --details for per-name triage. The private reports are not build inputs.
6078 common names (+12 side exchange, 10 original bodies, 2 host lifecycle
adaptations). The old exact/type figures are historical. The new audit
retains the original 1627 cohort, even for restored functions.

| First lexical signal | Remaining 247 | Other 1096 |
|---|---:|---:|
| Possible hardware address | 9 | 104 |
| Native call | 52 | 247 |
| Guard | 14 | 132 |
| Control | 30 | 194 |
| Calls | 22 | 153 |
| Layout or indexing | 112 | 249 |
| Expressions | 8 | 17 |

Signals prioritize inspection. A mask can resemble an address, and a
control change may simply be a guard. No untested substitution was applied.

## Progression and rewards

The chapter_state.h contract replaces local declarations in 33 chapter
units. Corrected three signed result declarations, one day return width
and one level signedness. The caller branches did not change.
The original GetPlace and GetDuelResult triggered GCC shift traps in
separate test binaries (-fsanitize=shift -fsanitize-undefined-trap-on-error).
The typed signed place and four-bit result pass the same test. These
are deliberate platform adaptations of two previously direct getters.
The spirit grant now reads all 18 IDs through the existing EUR reward
loader. No card ID constants are duplicated in the grant routine.

Build host/progress-records and win64/progress-records.exe under the
direct output directory via tests/title.mk. From the private solo data
directory run each with its ROM path. Both before and after, Linux/Wine
passed 65536 patterns for day, place and result, 65536 school levels,
33 serialized token patterns with nonzero neighbouring bytes, and all
18 grants (324 inventory checks and no live allocation growth).
These justify retaining the typed school level, grant, card lifetime and
32-bit token accesses. The unmodified DS pointer reader would also read
the adjacent four bytes on x64. No DS substitute was certified.

Generation 107 re-entered chapter 34/1 with 1496 XP, 189419 DP.
The original opponent summoned 6565 before the single LP fixture.
All four logs/images matched the prior checkpoint bytewise. Normal
Continue and tournament opening matched the earlier native logs and
the same EUR scores as above. These checks precede the material fix.

## Duel selection

One operational defect outside the original residual cohort. On GCC -O2,
func_ov002_02274ae0 only compared element zero of a declared one-element
tail. It rejected a legal second material. GCC -O0 and Wine passed the
initial 12288 reverse-order cases. The original EUR ARM at 02274b84
reads the count at +6a4, indexes +6b4 in words and branches back at
02274bac while below count. The typed reader now shares the existing
five-word material table with the writer. Both use the same count in
pc_fusion_work. The writer also uses the existing typed selection and
ring instead of overlapping private structs. No material rules changed.

Three priority cases from the 247 now have targeted evidence:

- 02274bc0 and its callback passed 28672 paths per target including
  both players, human/AI dispatch, cancellation, all material orders
  for 12 recipes, ring wrap, removal order and deck shuffle requests.
  GCC bounds-strict/shift traps also passed. Observers stand in for
  target UI, AI, zone availability and command consumers.
- 021f4a84 matched the directly compiled original C at 196608 inputs
  per target. Compared return, cursor, chosen answer and ordered calls
  across all switch IDs, flags, slots and copy indices. AI and activation
  checks are observed boundaries, not complete card-effect validation.
- 022ac0c0 retained its native allocation guard and typed lists. The
  collection-records test checks 15 ordered lists against the raw EUR
  fields and discovery marks, 257 ordinary sizes, save integrity and
  allocation release. Full collections gave 1440/1393/560 in modes
  75/76/77. No independent DS menu execution was done here.

The 247 count measures unproven literal substitutions. These witnesses
justify retaining adaptations, not replacing them. The Dark Zane
Future Fusion / Overload Fusion sequence has not been reproduced.

## Fixed population and evidence

Run `python3 -B tests/review_ledger.py build/direct` from native after
both builds. eur-review.tsv fixes 1627 original residual identities. Its
cohort and lexical signal columns record triage only. Status refers to
the specific difference tested. Restored includes shared provider fixes,
justified means keep the adaptation on the tested domain, unproven means
open. Neither a compile nor passing a caller proves a callee. The original,
duel and records keys refer to the 23 restorations, activation/material
and progression/collection tests above. Pending rows lack an accepted
witness. Excluded rows 021ee81c and 021f82b8 stay open with 0229e194,
ResolveBaitDoll and ListCardsForOverDestiny outside this census. The
previously declined five-function change was not retried.

### Video, fx and end

Run `make -f tests/title.mk review-tests review-fx review-end ROM=/path/to/eur.nds`
with the native build toolchain and Wine prefix. Tests only use local resources.

- video: 42752 in-range queries per target, 7018 wrong before and zero
  after applying the EUR extended bitmap and large-screen mode tables to
  the common accessor. Eight BG2/3 entries restored. Brightness, alpha
  and sub mode writes checked separately. No proof for unmapped banks.
- fx: EUR main 0208c334 and 0208c034 use ASR after ADD. Fixing signed
  rounding in Mag also corrects Distance. On 5824 mostly extreme triples,
  3954 and 4528 mismatches fell to zero per target. Independent integer
  register model covers division, inverse, square root and normalization.
  No claim about hardware timing or occurrence of extremes during play.
- end: 41 production wrappers (36 in census), both players, Linux and
  Wine. Single call, destination, immediate/literal argument and player
  forwarding checked against private EUR overlay 2. Observer return
  propagation verified. No downstream resolution tested here.
- Native Continue and tournament replays after each platform fix kept
  identical state logs. Against stored DS captures, both screens match
  1193/1195 and 6091/8057. Combat states 1850/1880, first gap 6972.

### Slots, script and rewards

- slots: 14528 comparisons on each target against 14 directly included
  EUR units. The observer compares the card query, masks, destination,
  flags, return, trigger identity and initialized tribute cost. Both
  players, 11 valid slots, 4 blocked indices and five response patterns.
  This does not execute the downstream move. Negative shifts excluded.
- script: 727091 checks on each target covering 19 shared entry points.
  Includes all 65536 low frame seeds and signed shared values, 125 live
  paths, the single command slot, 255 item allocations, cursor reuse,
  camera copy, request replacement, cancellation and reset. Non-null
  release callbacks and actual staged loads are outside this witness.
- rewards: run both progress-records executables with the EUR path.
  Process-local save images only. Checked all 87 recipe rows, 256 bit
  writes with neighbouring bytes preserved, 64 title flags, 159 title
  conditions, 202 mail routes and 10240 event/index pairs including
  wrap, duplicate suppression and the last open flag. Twelve additional
  entries. No on-disk persistence claim from this isolated run.

Linux and Wine also passed review-tests, review-end and collection-records.
The 6078 shared named exports are a coverage inventory only.

### Activation, walk, catalog and map

Run `make -f tests/title.mk review-supercharge ROM=/path/to/eur.nds`
with private prepared assets in build/solo or set REVIEW_ASSETS.

- activation: EUR 0220cf60 loads a word from trigger+20. The old x64
  pointer read at +24 allowed the next event to change Supercharge's
  eligibility. Two adjacent records expose 60 wrong decisions in 5400
  checks per target before the fix and zero after. Real catalog and
  predicates, Roid 6385. Divine Wrath now reads the typed slot. GCC
  shift trapping previously stopped on the promoted signed shift.
  All 131073 checks pass including the high bits. Sanctity 135168.
  Raw and full activation, owner restoration, empty records and blocked
  targets tested. No complete card resolution or DS attack replay here.
- walk: 2112 Steel Scorpion lists including early termination and
  callback mutation after capturing next. Linked archive callbacks.
- catalog and map: progress-records checks 144 French catalog rows,
  141 complete 264-byte decks and the absent deck/011.ydc for indexes
  56, 99 and 105. 24576 position round trips against byte offsets,
  2048 marks and 480 place masks. Clock remains open despite 65536
  time/area word checks. The main sources include signed declarations
  in SysWork_AddTime and SysWork_GetTimeSlot while other readers use
  unsigned. Changing just the provider cannot reconcile them.
- Linux and Wine review tests passed. Continue and tournament retained
  the video and state counts reported above. The clean release at
  34f1ef134 predates the activation corrections.

### Banks, sprites and texture

- banks: 47 more entries on the tested SDK profiles. The initial 5975
  checks found 47 register differences. E alongside F/G requires offset
  codes starting at 2. GX_SetBankForTex must update DISP3DCNT and
  palette reset must clear the corresponding enable bit until end-load.
  The expanded test found 70 additional failures after blanking. EUR
  main 02102498 starts enabled, mode zero suppresses later requests
  until GX_DispOn. All 6662 checks now pass per target. Includes the two
  sub-engine tile accessors previously covered by review-video. Bounds,
  representative owner changes, byte sentinels and logical transfer
  offsets checked. Separate backing stores remain. Arbitrary live
  reinterpretation, unsupported texture masks and DMA timing unproven.
- sprites: make test and test-windows via tests/title.mk. Sixteen
  original list lifetimes, 2048 entries, insertion order, 128-entry
  capacity, clear, hidden words and all affine groups preserved
  across sends. Full OAM uploads only.
- texture: resource-eur on both targets with the private solo tables,
  scripts, sound effects and archive-check.txt. Staged split, palette
  update, reuse, 130 compressed cycles and cancellation. Six directly
  asserted queue providers. The independent compare_decks.py check
  also passed both identical traces. 42/43 report 295 loaded, three
  missing and one incomplete. The EUR archive e0009_back lacks the
  requested e0009_back_mdlanm.bin. No substitute supplied.
- Continue and tournament retained their exact previous log and
  screen counts. The new witnesses do not establish full parity.

### Card storage, heap and queries

- cards: the common read-only declarations can coexist with scene2d.h.
  Scene callers bind the x64 owner through pc_bind_card_tables. Legacy
  CardData_SetWork has an unused int return and a 60-byte ARM work
  area. PC clears the typed owner and callers consume no return value.
  Both collection-records runs checked 15200 ID lookups and 2975
  nonterminal dialog offsets across five languages, mark set/clear for
  every bit and all 1460 records, whole save after clearing new marks,
  writable file copy ownership and repeated free. GraphicsLoad_Init
  tested from dirty bytes. resource-eur compares 1460 small pictures
  to the raw ROM and releases each. These tests cover table indexing,
  not the accuracy of translations or rendered glyphs.
- heap: group isolation, address range, 32-byte alignment, retention and
  release verified by the sprite pool, texture queue and file tests.
  No claim of DS fragmentation, interrupt timing or exhaustion behavior.
- query: both pc-check builds check every append through 80 main and
  30 extra cards against the full raw duel image, aliases in hand,
  4096 monster masks per side and chained effects including index
  255, excluded kinds, duplicate matches, zero and 65535.
- e26a0ac67 fresh Win64 release, 5399 objects, 106 seconds, no Python.
  Same PE with the warm archive after the reader declarations changed.
  SHA256 18c3bd7df85afa794d08d3cc547b3ee5f98259ba523c2b5494993159388c6781.
  Wine --play continued the cleared game through 1692 frames with the
  same input/window trace and unchanged temporary save. This is a PC
  regression check, independent of the earlier DS screen comparisons.

### Effect dispatch and slot contracts

- dispatch: tests/title.mk review-catalog checks both production archives
  against the private EUR overlay bytes and symbol addresses. All 327680
  lookups per target agreed, including missing IDs and the mode 2 kind
  0x23 fallback to 812 normal entries. All 1706 records matched across
  five columns (608 resolve, 189 slot, 500 activation, 125 start and
  74 choice addresses excluding null). This verifies callback identity
  in the catalogue, not each callback body or the downstream switch.
- Eternal Dread exercised 256 boards on each target, distinguishing
  side, blocked bit, occupancy, face and ID. The back-row count includes
  blocked slots as in EUR 02257a44, unlike masks and all-zone counts.
  The no-filter case preserves the -1 sentinel.
- Both pc-check runs verified three countdown wrappers on each side
  through the production queue (ID, side and remaining turns), and
  counter filtering with matching cards on both rows, bit 6 and
  mismatched counters. The three unused DS arguments are absent on PC.

### Clear save

- clear: all eleven scene functions retain the EUR step transitions.
  CardScene is an embedded prefix, the request now has one owner and a
  typed local copy before clearing it. Card tables use the native owner.
  No business change needed. tests/credits.c entered via the isolated
  Academy exit with a test save after the first duel, played the pair
  game and followed the title transition on Linux and Wine.
- Both platforms observed saving/retry/saved counts of 1/0/1 on accept,
  0/0/0 on cancel and 2/2/0 on a read-only copy with one retry then B
  (optional last argument retry). All three backup pairs matched byte
  for byte. Cancel and failed retry retained the source bytes. Fresh
  processes loaded each other's saved result with clear, title and
  both expected mail records. This tests refusal before a write, not
  power loss during a write or a new DS timing comparison.

### Quiz and shared cell animation

- animation: ApplyCurrentAnimResult_ publishes signed NANR translations
  for SRT and translation records. The PC script path read them, but
  the scene view only got a cell ID. One shared accessor now serves both.
  The upper quiz arrow failed 10 of 21 direct frame selections before
  and zero after. tests/quiz.c also checks the stopped clock, invalid
  selection, restart, 120 ticks, dirty controller init and release.
  No extra displacement is added to SpriteList. No claim for affine SRT.
- quiz-test checks 7469 text expansions across five languages and two
  ten-round exams. Separate diagnostic GCC coverage of the same C with
  inlining disabled observed 35 of 39 Ov020 functions in ov020_quiz.c,
  including 80 answer draws and 60 dimmed answers. The isolated run
  did not exercise touch or pagination. Campaign recordings exercise
  the page controls. Correct and incorrect marks, bars, score, timeout
  and scene transitions were checked within these routes, not every
  question, perfect-score title, translation or touch path.
- quiz_campaign_eur.py, generation 17. New DS observations via --exam.
  Ordinary and --timeout runs on the same initial save matched scores
  5 and 0, exits 11372 and 17260. All ten timeout choices were 65535
  on DS, supporting the native bounds guard. Both native targets agreed
  on every frame and kept their prior logs. Exact pairs rose from
  5283 to 5411 of 5436 and from 11026 to 11303 of 11324. Differences
  in the arrow rectangle disappeared. Keep title, question, answer
  drawing, result number and cursor open pending remaining differences
  (first 5960). Native traces unchanged on cleared Continue and tournament.

### Movement and commands

- moves: review-catalog exercises Eternal Dread through the real dispatcher
  on 256 boards and both turn orders. Each legal field target yielded
  command 0x3c, player bit, slot 10, two counters and flag 1, in order.
  51840 deck-to-hand cases check both sides, 160 keys, 80 positions
  plus misses, optional reveal and the lower 11 event bits. EUR 0229cd44
  returns zero, tested as a null record pointer on both hosts.
- review-supercharge adds 3840 move cases using EUR card records 4507 and
  4021, both owners and modes. Verified main versus fusion source, hand,
  discard and removal destinations and low 16 event bits. Initial fixture
  misplaced monster 0x1a27 in the back row. Retained it as a negative
  case alongside its active front-row case and Macro Cosmos 0x1a1a.
  Upper unused bits, additional card-specific effects and execution of
  queued animations are outside this comparison. Both targets passed.
- Clean 95e080796 Win64 PE, 5399 objects, 97 seconds without Python.
  Same warm PE SHA256 0b4714ac2519465e5a1a6131dc7cb5f72058d461912a085fdbccb89caeab567c.
  First Wine --play run missed key A at 601 (three scenes). An unchanged
  repeat in a fresh directory matched all 1692 frames and four scenes.
  Both test saves retained their source bytes. Cause of the missed input
  remains unverified. Local build/solo updated after the successful run.

### Board message timing

- messages: review-messages builds nine original EUR C units unchanged
  next to pc/message/field_effects.c. Test-only observers compare effect
  ID, flags, position source, selection and sound arguments. The EUR
  path writer accepts only the two literal formats checked at 022ccfd8
  and 022ccfec, with the PC 32-byte bound. All game objects retain
  their normal providers. No diagnostic suppression.
- On both targets 798336 steps matched for return, shared HUD visibility,
  message bytes through offset 0xd3b after pointer expansion and calls,
  including 16704 sounds and 128256 effect requests. Six step values,
  timers 0 through 230 and 64 slot/flag variants exercise the 16 slots,
  wrong IDs, waits and exits. This checks calls, not script rendering
  or audible output. The original C is the oracle here, not a DS replay.
  review-tests, both pc-check runs, catalogue, progress and collection
  tests passed. 6078 EUR named exports common to both archives.

### Shared board pool, timers and view selection

- pool: the production owner was a struct in storage but an array in
  consumers, with a second private struct in reset. board_pool.h now
  defines the owner and the trailing word once. All eight consuming
  archive members address its slots explicitly. The EUR 16-slot count
  is unchanged. resource-eur opened script 73 at each position, checked
  both objects, signed flag halves and all four combinations of optional
  vectors, then closed via the real callback. Adjacent entries survived.
  Full allocation returned null. Reset cleared every entry and last.
- review-messages now compares fourteen functions and 1228160 transitions
  per target (32032 sound requests, 169728 effect calls). The extra five
  cover pulse, coin, dice and timed waits. The original signed shift in
  pulse is tested only up to the reachable final tick 16.
- Separate real-script checks for 022bade4, 022bc798 and 022bccec cover
  selection mismatch then second-handle match despite a different index,
  shared mask and completion, five versus six cards with path rotation,
  both version branches and their one versus six sound requests.
- Board views: 29 terrains, 614 model/animation rows, 56 popup records,
  3040 keys, both owners and twelve slots, flag 0x400 and fallback on
  and off. 291840 triples per target versus linear lookup and EUR
  fallback IDs. 117888 timed path queries made 16160 bounded writes.
  Checks cover selection and formatting, not the rendered models.
- Both resource tests, review-tests and pc-check passed. Cleared Continue
  and tournament logs unchanged, pairs 1193/1195 and 6091/8057 again.
  The tournament state mismatch at 6972 remains.

### Life commands and result priority

- life: review-life (run by review-supercharge with ROM and REVIEW_ASSETS)
  compares 54720 damage records to EUR C and 98 pairs of signed changes
  at the queue boundary. 12288 command cases check queue offsets, lethal
  IDs, exact damage, player statistics, display waits, 11 timer ticks,
  recovery at zero and the special event. The initial isolated crash
  was a missing card table for Card_IsToon. Both targets use loaded
  cards now. 4096 outcome combinations check the EUR side argument,
  precedence and the only expected write, including simultaneous wins.
  These are C fixtures, not a recorded DS duel. Full review, pc-check,
  collection and progress tests passed on Linux and Wine.
- Production unchanged. Clean 8d1e83d40 build (5399 objects, 114 s)
  and warm release SHA256 4a2bc236ef41007268d877d9d7dea7cf18c55792d3cadfdbac8c5284c01c7f99.
  p1876 Wine window reproduced the 1692-frame log and unchanged test
  save. Updated the local solo executable after comparison.

### EUR device and initial player image

- backup: tests/backup_test.c verifies 6480 mailbox head/count pairs,
  259200 valid ages, bounds and holes, then 1280 flag cases including
  untouched high bits. EUR 0210693c + b4 is the same count at 02106810
  + 1e0. Invalid counts and negative ages are rejected on the host.
- Both backup-test oracle runs read the 6924-byte DS image at save677
  tick 25268 and produced the exact two 1083-byte payloads, CRC ad4769bd.
  No bytes changed on the read-only device. backup_roundtrip.sh created
  separate exclusive devices, performed five writes spanning wraparound,
  compared files and cross-loaded under Linux and Wine. With 0, 1, 2,
  or 8 damaged copies the resulting points were 5, 5, 4, or no load.
  Host files replace asynchronous CARD calls. The deliberate refusal to
  erase corrupt input differs from EUR recovery. Save_DeleteAll is open.
- tests/starter.mk checks 220 profile combinations including the EUR
  language swap, length limits and special characters. No host account
  is read. With save677/image-25268.bin and title713/save--7.bin, both
  targets matched the DS deck (292 bytes), inventory (2296 bytes) and
  all 6920 initial bytes after the clock. Play time was 0 on reset and
  497 at the later DS snapshot. No claim for unsupported profiles.

### Callback references and observed resolver coverage

- filters: four EUR request addresses round-trip through kind 7 on
  Linux and Wine. Kind 9 and adjacent addresses are refused for these
  four. 512 configurations cover reversed side, copy borrowing the
  previous link, hand and field filters, empty and blocked targets and
  the unused arguments of 02213654. Seven callers retain the EUR body
  apart from the typed callback reference and removal of trigger
  truncations at 0225764c. Light of Judgment stays open: its local
  declarations still differ from the typed hand and slot providers.
- Seven other contracts verified by effect_actions.inc on both sides:
  packed slot and copy identity, damage after destruction, the two
  target mask, field spell replacement guard, deck-top count clamped
  at 0 through 6 cards, and the 1/6 dice replies at 100 points per pip.
  This supports the type and layout changes, not all branches.
- Run activation-eur and resource-eur normally with GX_TEST_RESOLVERS=1
  and capture stdout as act-host.log, act-win.log, host.log, win.log.
  Require successful exits, then run from native:
  `python3 -B tests/review_resolvers.py "$ROM" "$folder"`.
  The test-only observer ignores flag5 override candidates and records
  the original key, side, resolver and actual result on return.
  res1884 covered 594 registry callbacks. res1888 adds existing direct
  action fixtures and four new cases (summon, field, LP, deck).
  All 608 resolver identities were exercised for each side. All 1586
  calls per target agreed in order, identity and return value. The EUR
  ROM confirms each table address, not the runtime result. The checker
  rejects res1884. Coverage alone never changes a ledger status.

### Typed slot departures

- limits: six consumers now use the same declaration as the return_slots
  provider. Typed trigger fields replace private bitfield views. The
  presence check already returns the packed target in Merciless Crossout.
  The selection callbacks use the existing typed fit adapter. Light of
  Judgment now takes the shared hand and slot declarations.
- GCC shift trap stopped at Spatial Collapse line 53 with the former
  signed shift. Its 1056 ordinary cases agreed even before the fix.
  Typed side/slot packing passed with traps enabled, including 484
  selections. The first isolated harness lacked the card table. The
  departure assertion initially omitted bit 6 of the EUR grave command
  (QueueSlotDeparture, case 14). Both are fixed in the test. 120 cases
  cover hand/field replies, stale copies and blocked transfers.
- Three functions belong to the initial ledger. The other three,
  including Spatial Collapse, are outside it. Both production archives
  passed review-limits and regression suites. res1891 matched res1888
  in all 1586 traced calls on both targets. p1894 and p1895 matched
  previous logs. Exact pairs 1193/1195 and 6091/8057, combat states
  1850/1880, first divergence still at 6972.

### Offline object audit at d83eba0a9

- Run tests/review_objects.py from native with CC and WINCC set, once
  per fresh directory below build. First use no option, then --adapt
  and --contracts separately. No normal build invokes these scripts.
  Pass the three directories in that order to tests/review_object_report.py.
  The output eur-machine.tsv joins eur-review.tsv by module and function
  and records the EUR address. Outside means not in this comparison.
  Programs keep both source and object trials private under build.
- The first pilot omitted 39 per-unit pre-includes. Discarded. The
  recorded runs use make -Bn with pc.mk on both targets and the usual
  optimization and strict warnings. Both sides of a comparison use -g0,
  local quoted includes, no dependency files and the same native context.
  Replace just one body. Optional passes match parameter positions,
  unused arguments, a limited set of pointer and filter contracts,
  or the typed mail owner. No change to a callee name is normalized
  when comparing objects. Conditions, safety checks and shifts stay in
  the production sources even when the compiled bytes match.
- machine: raw ELF and COFF bytes compared except COFF timestamp.
  Require the exported function and recheck all allocated sections
  against production objects, with alignment, bytes, instructions,
  unwind data, constants and complete relocation records. This also
  checks addends stored inline. CodeView is not a loaded section.
  tests/review_object_controls.py checks a positive and five negative
  controls per platform, including a different call and array addend.
- obj1899, obj1900, obj1902 took 61.4, 25.9 and 11.4 seconds with three
  workers. Of 1243 cases, 156 compile for both targets. 17 direct, 15
  parameter/filter and 10 mailbox matches. 114 differences remain open,
  40 compile on one target, 1039 fail on both, 6 spans ambiguous and 2
  non-C. These failures concern substitutions only. No rejected group
  or independent rebase included. Object identity is evidence for this
  context and toolchain only, not for DS runtime or all possible inputs.
- review-layout checks every byte after writes across 48 triggers, all
  slots, both hands and graves, owner marker, request/reply arrays and
  serialized save including mail and quizzes, on both targets. Field
  evidence alone does not close an entire function.
- Clean Windows build 5399 objects, 116 s, no Python. Warm release matched
  SHA256 5cf66882172f3fa4078a4711eb249d21b01ea75068476c7bf485b195d98a343f.
  Wine p1898 replay matched 1692 frames and left its private save intact.

### Shared graphics contracts after mechanical triage

- display: review-display compares the complete geometry record after
  655360 writes, including negative light vectors and all 16-bit material
  inputs. The EUR 021a1938 and 021a1960 labels are +128 and +168 bytes
  from 021a18b8. Material offsets 148 and 152 are bytes in the original
  char declaration and words 37 and 38 on the host. A raw body swap
  without the unit conversion targets the wrong address. Inverse view
  caching at +256 tested with nine translations. Singular matrices open.
- 11264 scrolls check both register banks and untouched neighbours,
  including OBJ and invalid indices. Map selection uses separate screen
  bases. 2044 fades check both directions, both signs and lengths 0 to
  510, including zero handled by the EUR division fallback. Both targets
  passed stage1905, including pc-check, review tests, progress and
  collection. These are isolated graphics tests, not pixel parity.

### Word accesses and diagnostic triage

- Pass 4 (--layouts, obj1908) tests typed 32-bit accesses at two BSS
  bases. 022d016c is 4096 bytes into 022cf16c. review-layout writes
  32 distinct words against a separate byte image, including a high-bit
  area and negative signed neighbours. Linux and Wine passed. The first
  signed-only pilot found no matches. Preserving signedness at each read
  gives 3 exact pairs out of 14 candidates in 8.7 seconds. 11 still fail
  substitution. The production objects did not change.
- Total dual compilations 156 to 159, exact 42 to 45. New pairs at
  021b12bc, 022582b4 and 022584ac checked against production. The controls
  rejected different calls, addends, operations, widths and constants.
- Run tests/review_diagnostics.py with the same four output folders as
  review_object_report.py, in order (raw, adapt, contracts, layouts).
  eur-diagnostics.tsv records 1191 pending rows at this checkpoint.
  Ties prefer the latest pass for triage only. A first error can mask
  others. Target multiplicity includes data and local references. COFF
  inline addends remain in section bytes. No diagnostic grants equivalence.

### Shared script state

- script-state: review-script-state passed on Linux and Wine. Original
  02022260 and ScriptObject_GetValue at EUR +8 vs native +12, all 65536
  halfwords in all 32 positions with high bits set on write and adjacent
  values checked. The slot table moves from +52 to +56. Stride changes
  from 1560 to 3120 and entries from +24 to +48 with 24-byte stride.
  Checked options, sizes, all 1024 entries, missing ranks and callbacks.
- Compared provider order with the EUR switches for seven kinds, including
  command-only update, six draw handlers and shutdown. Tested 128 real
  Script_UpdateAll requests including close before restart before pause,
  early break, skipped neighbour and timer advancement. Reused res1891
  on both targets for two live scripts, 69 paths, draw, 16 card pages,
  125 paths and return to initial allocation counts. Scope is valid
  decoded scripts and dispatch, not every command or rendered output.
- Script_Open stays pending. EUR scans to F1, while the port expects an
  indexed F1 header. A valid header in these examples cannot establish
  that every original caller satisfies that stronger precondition.

### Integer comparison audit

- Fifth pass (--signed path/to/raw/report.tsv, obj1915) asks Clang for
  implicit int to unsigned int conversions at comparison operands. Only
  accept an unambiguous definition and source ranges inside the replaced
  body, no macro locations, only sign diagnostics and an exact count.
  Cast the complete operand after arithmetic. Keep all warning flags.
  Plain and sum controls accepted. Macro, extra error, short and shift
  controls rejected. A separate GCC-only trial gave no extra matches.
- Six Win64 candidates in 8.2 seconds. Two rejected. Four dual compiles,
  02254efc and 02265bd8 identical to production. Fairy Box differs on
  Linux, 02285e28 on both. Total 163 dual compiles, 47 exact. First
  diagnostics now separate opaque pointer owners (37) and flow (8).
  This offline pass does not alter game sources or game build flags.

### Copy identity and coin toss

- trap-keys: the only body changes are signedness of slot/player (5/1
  bits) and key (9 bits). All fit in int. Equality with the packed copy
  compares nonnegative values. Fairy Box host objects differ at +0xdd
  by reversed CMP operands before JE with the same battle relocation.
  Only equality is consumed. Win64 matches. Ultimate Offering matches
  Win64 with the EUR body. GCC diagnoses its original unsigned key
  comparison. Neither is counted as a dual machine match.
- review-traps passed through production dispatch on both targets.
  720 Fairy Box cases cover copy rejection, attack side and event, CPU
  RNG advancement, prompt and both outcomes including command 54.
  300 Ultimate Offering cases cover the enabled halfword, copy rejection,
  battle lock, empty hand and selection retry. Checked 11 instructions
  and 13 branch destinations directly in EUR. No live DS replay, human
  coin prompt or completed extra summon claimed.

### Script entry precondition

- script-open: checked all 24 direct calls via duel_script_header and the
  remaining board effect call via the resource table in pc/script_data.c.
  review-headers reads ARM9 and the overlay 2 definition table from the
  private EUR dump. All 101 populated entries begin at F1. Two null entries
  and all 757 part kinds and first command words match both native readers.
  This resolves the earlier scan question for the current GXS6 pack.
  A non-owner F1 pointer is rejected. Eight occupied slots remain intact
  on the ninth request. EUR's unbounded full-array access is not repeated.
  Existing live opening and teardown evidence is under script-state. This
  test does not run all 757 command streams.

### Unreferenced local declarations

- Sixth pass (--locals raw-dir adapt-dir contracts-dir, obj1920). Require
  the exact previous audit input, both compilers naming the same unused
  locals, one occurrence each and a plain uninitialized declaration.
  No dead writes, casts to void, initializers or variable length arrays
  excised. Controls check multi-declarator splitting and eight negatives.
- 15 candidates took 8.2 seconds. Two rejected. 13 new dual compiles, 12
  identical to both production objects. Cyber Jar differs on Linux.
  176 dual compiles, 59 exact. The original 247 cohort has 185 unproven,
  58 justified and four restored. No production source changed.

### List storage, deck copies and Cyber Jar

- copy-list: review-copies on Linux and Wine writes 256 positions of
  022cdc88 and 022ce088 at list +16 and +1040. Tag search, owner, skip,
  restricted card 4023, hand membership and paired fusion lookup. ARM
  advances by four at 0227e7d0, 0227e874, 0227e8fc, 0227eaf8 and
  0227ee1c. 0227ee00 and 02217f4c select bit 13 before comparison
  or summon. Cyber Jar mode 1 reached the state 7d handler in isolation for 256
  words with high bits and opposite next owner. Verified copy, selected
  side, slot and mask. Other stages not inferred from that test.
- FindCard checked packed locations via byte writes for both sides and
  copy owners, 11 slots, 410 pile positions per side with exclusive
  count checks, saved battle slots and miss. 021b004c passed counts
  0 through 255, but remains open for its stricter upper bound.
- Win64 copies1923 faulted at RVA fDAD4 in the test setup. Clang used
  MOVDQA on a 256-element extern whose actual address ends in 8. An
  isolated compilation reproduced it. card_list_storage.h specifies the
  actual eight-byte guarantee for both fixed arrays. MOVDQU now passes
  copies1925, no storage moved. Compared all four affected game objects
  on both targets with their prior allocated bytes, code and relocations.
  All eight unchanged. No observed crash in the game itself.

### Target selection and stat output

- Seventh pass (--bindings, obj1926) tested nine callers, six dual
  compiles, five new exact matches in 8.6 seconds. Three substitutions
  still fail. 02229ee8 has a different relocation set on Linux.
  Total 182 dual compiles, 64 exact against production, 118 differing.
  Ledger validation now checks pending diagnostics by module and address.
- Verified six filter literals at 021f97d8, 0222a230, 022482b8, 022482c0,
  02272e70 and 02273320 in EUR overlay 2. ARM BL at 0228c628, 0228c7c8
  and 0228d4c4 targets 0227b090. review-bindings passed six address
  round trips, twelve wrong kinds or addresses and all 11 stat records
  on Linux and Wine. Controls reject provider changes and unknown output
  sizes, fields and arguments. These are ABI and machine checks only.

### Interior array alignment

- Run tests/review_alignment.py from native. 150 BSS symbols per target
  in three storage units, five large arrays with less than 16-byte
  alignment. Scope is single-line extern declarations with positive
  decimal bounds in the audited pc C files and headers. Two byte pairs
  are small enough to use their normal alignment.
- Declared the real alignment for saved battle slots, focus and fusion
  materials too. Of 34 objects compared, only Win64 02274bc0 changed,
  MOVDQA to MOVDQU at +3ed and +445, with identical relocations. That
  vector path processes eight entries and the material array has five.
  This removes an invalid compiler assumption without evidence of a
  crash on a legal summon. Linux and Wine passed material 28672, limits
  1056, requests 484, departures 120 and the list and Cyber Jar tests.

### Selection owner fields and release checkpoint

- hand-filter: review-handfilters passed on both targets. All 80 positions
  on each side, six IDs, all 32 masks (30720 combinations), opposite owner
  and wrong area. 800 mode 7d selections through 02229ee8 return 7f and
  write only the correct flag at +8. EUR ARM 02229e08 and 0222a114
  extract 13 bits, 02229e70 and 0222a17c read and write +8. Replacing
  the signed shift with the typed ID also avoids signed overflow.
  0221bee8 and 0221bf7c read +6 and +10 for mode and excluded index.
  0223ba54 calls 0223b864. Tested reversed owner and a valid last hand
  material, not the complete fusion chain. Existing res1891 covers
  registration through human selection. 02229ee8 remains a Linux object
  difference, justified for these accesses, not a byte match.
- Release 7ec642f75, fresh index export, private empty compiler caches,
  5399 objects, 104 seconds, no Python. Warm and clean PE SHA-256
  da20703220ab58f7eb8c0d422d0cda9cc2876043e4e69c13b63a16e4db20af93.
  Wine --play p1932 passed 1692 frames, four scenes, identical log and
  disposable save. Audio disabled. Local build/solo updated after
  checking and retaining the previous executable.

### Script pool ownership and window teardown

- script-pools: review-script-pools calls the six production provider vectors on Linux and Wine. 96 lifetimes cover capacities 1 through 16, 816 slots per target, exact live byte deltas, native stride/alignment, first free, exhaustion, timer and variable 31 sentinels, duplicate release and reuse. The command pointer owns a slot. The stride follows its typed record. Empty storage is detached on shutdown. The EUR resource test adds eight BG layers, shared and owned sprite lists, 112 card slots, range/counter neighbors, six channels, target detach and task ownership. Scope is the pool contract on valid positive counts. Camera hardware initialization, rendering and command interpreters require separate evidence.
- window-reset: ARM9 BL at 0202a22c and 0202a268 target 0202a998. Native finish omitted the second call. The added test failed at the first register comparison on Linux before the fix. Both builds now clear window enables, blend control and brightness while preserving unrelated bits of both engines, including a second finish with no allocation. This checks register state, not visible incidence.

### EUR duel state subview

- Passes eight and nine (--duel-fields obj1941, --duel-words obj1943) address ten functions. The BSS symbols 022d016c and 022cf16c differ by 0x1000. A native pointer at d10 in the legacy declaration would shift later offsets. Use the existing Ov002Duel with per-field offset and width assertions instead. Reject unmapped fields. Limit unsigned scanIndex to the two guarded scans, with unsigned packing for the high bit at 022647c8. Test stride, index and field refusals in review_object_controls.py.
- Five dual object matches then two more. Cumulative 190 compile on both, 71 exact, 119 different, 40 one target. Two of ten still lack the correct declarations in the substitution context. Both passes took nine seconds each excluding comparison to production. No replacement in the game build.
- spirit-filter: 0226baf8 matches on Linux. Win64 moves the zero return and uses a different register, shifting both references and the Card_IsSpirit call. Retain the difference. review-handfilters fed the registered kind 7 callback 486400 words per target using raw offsets 1d94 and side*868h+120h+4*i. Both returned 800h on exactly the 480 expected cases using the EUR property nibble, zero for the requesting player and areas 10 and 12. This covers the callback in isolation.
- Production 64c8d0381 clean index checkout with empty Zig caches, 5399 objects, 101 seconds, no Python. Identical warm PE c960791cf46cc2649dc490cfca0260e4bf2e00540e671ce7e320d6b4c1d6866d. Wine --play 1692 frames, four scenes, identical log and save. p1937/1938 both retained previous logs, 1193/1195 and 6091/8057 exact screen pairs against saved independent EUR references. Combat states 1850/1880 exact, first difference 6972. No physical Windows test.

### Text and sheet storage

- font-state: review-fonts covers the 40-byte scalar prefix, native pointers at its tail, separate global settings and state (EUR 02102c7c + 14h = 02102c90). On Linux and Wine, 65536 patterns checked neighboring bits including delay, padding, colors, fullness and space overrides. 17424 tile maps covered every width and height from zero through 32 and 16 palettes, with row and boundary sentinels.
- Read the 18 name pointers at 020b46e0 and formats at 020c3cd0 from the private ARM9. An initial all-files assumption failed. Independent EUR FNT traversal confirmed both fw_r1616l and fw_r1616a absent. Assert both absences. Test 0x1ef rather than invent those two resources. Both native builds matched all 16 available sheets in allocated pairs, first-column mode and aligned borrowed storage (2219180 bytes), and the half-width loader's 4096-byte LC08 copy. Freeing the group restores its byte count and clears references.
- The width wrappers, language dispatch and negative language boundary are checked against packed width nibbles, A-Z pairs, spaces and advances 1 to 32 at four sizes, and a double-byte glyph. This covers valid inputs and storage ownership. No assertion about requesting the absent pair, glyph drawing or all control codes.

### Text layout differential

- text-layout: optional tests/title.mk review-text-layout, with ROM and REVIEW_ASSETS as for review-fonts. Compile untouched EUR sources under separate symbol names with REFCC (Clang or ZIG cc) and WINCC, directly against the same sheets as the game. GCC rejected the standalone EUR references for signed conditional operands and a potentially uninitialized widths pointer outside supported sizes. Clang passed with the strict flags. Native host code remains GCC. No diagnostics disabled.
- 81920 comparisons per target matched the scalar state, remaining string offset, final ink and every glyph callback's code, x, y, size and color. The test samples eight Latin and twelve Japanese strings, four sizes, sixteen box widths and 64 combinations of spacing, line height, custom space, single-line mode, fixed advance and cursor state. The original C reads ahead on double-byte punctuation. Inputs have padded storage. This does not cover malformed strings or prove raster output.

### Full-width sheet and tile raster tests

- resident-glyph: 020038c0 omitted the resident branch. EUR ARM9 02003a24 adds the sheet base and offset and 02003a34 names 02102d08. The new pointer identity test failed on Linux before the fix. Resolve resident data with its own length (including borrowed buffers) before touching the file cache. Linux and Wine each exercised 256 cached and 256 resident lookups across four sizes, the Shift-JIS 7f gap, 32-slot reuse, caller-owned sheets and fallback after free.
- glyphs: review-glyphs compares 43008 complete buffers per target with a scalar pixel calculation from EUR sheet data. Four sizes, 28 glyphs, 64 tile offsets and six drawing paths cover 4bpp normal, shadow and outline and three 8bpp palette routes. The nonzero background checks preservation, including adjacent tiles. No claim about every character or screen. deck-test read the private recipes920 fixture and ref920/store.bin on Linux and Wine. All 26600 list bytes matched, three own recipes and 58 view switches. The layout and font tests still pass.

### Texture residency and movement

- residency: review-residency uses opaque node handles. Three lists of 64 source identities with equal contents, permuted insertion, skip, lock, reference increments and decrements, exhaustion and gap reuse. Checked exact range fits, transition to the second range, 0x80000 failure sentinel, minimum palette size and alignment. The odd unreachable address fallback of 0200fd1c is present in the EUR reconstruction too. Movement used the second descriptor in the fifth context with four distinct ineligible predecessors. Checked regular, compressed (including the second plane) and palette writes, reclaimed addresses and pending flags. The typed lists explicitly maintain the head. This test does not establish equivalence for arbitrary reorderings.
- The upload ring has 256 cells but equal cursors signal empty, and the owner count is five bits. Preserved the native preflight guard against 256 queued entries or 32 owner references. Tested split transfers, extra compressed plane, cancellation and repeated wrap, 255 occupied slots, existing count 30 plus two, oversized input and unchanged counters on refusal. Guard behavior outside the representable domain is intentionally stricter than the legacy enqueue.
- Clean da7369851 checkout via checkout-index, zero Python invocations, 5399 Win64 objects in 126 seconds with concurrent replay. Warm release matched byte for byte. Wine --play 1692 frames, four scenes, identical trace and private save. Local PE SHA256 ea748951962363bfd2822dc11cf4c84282241d79cd506b64defaa5ddcb16b02d. p1956/1957 matched prior logs on both targets, still 1193/1195 and 6091/8057 exact screen pairs and 1850/1880 combat states against independent EUR captures.

### Track memory and cleanup

- track-memory: review-track_memory checks four providers across 0..256 entries, 1028 allocations per target. The EUR 38h, 18h, 8 and 8 byte strides are retained. The host heap's eight-byte alignment covers the requested four. Zero-length allocations reserve one word. Dirty each array and check all siblings before freeing.
- Four independent tables in one shared buffer cover 13 material cells, five texture channels and two track types with different record sizes. Check each derived pointer. Drop a middle child and retain a final one in each tree. The common heap release accepts null and decrements live references. The only remaining allocation after releasing retained children was the unchanged input buffer. Null roots return zero. Linux and Wine passed. Visibility uses a synthetic record, not a confirmed live effect. Existing resource-eur logs cover 556 decoded animations.

### Solo card panel

- card-panel: review-card_panel reads the EUR 0202c9a0 word load and literal, preserving +24h as a four-byte selector next to mode. 16384 states covered activation, scrolling at width+96, noncanonical true values, ticks after the native text tail and untouched layer selectors. Checked StartPage clear boundaries and two cycles of the ARM9 indicator table at 020bea2c on both engines. resource-eur separately covers visibility, scroll and palette setup.
- Both targets checked actual tile and palette payloads from the private EUR BGDT and PALT sections. Six icons and nine attributes per engine include cache hits and resets. All 34 effect indices in each of six slots per engine use the EUR number table. No replacement artwork.
- 1459 populated card rows in five languages, 7295 selections per build through the actual detail panel. Confirmed name tile centering, genre icon occupancy from the raw genre table, description tile endpoints, phase gating, repeated selection and progress through the last page. 2128 page turns per build is a native regression count, not a DS measurement. The test does not check every rendered pixel, the Japanese ruby path, effect behavior or audible playback.

### Recipe storage and duel setup

- recipe-storage: run tests/title.mk review-recipe-storage with ROM, IMAGE and REFERENCE from the recipe fixture and independent DS repair in pc/README.md, plus RECIPE_TEST_DIR pointing to a new directory. No existing device is opened for writing. REFERENCE is the entire EUR device after discarding the corrupt tag in slot 17. Linux and Wine both matched all 262144 bytes after repair.
- Checked all 50 write positions in permutation order and all 50 erasures in a different order with the full device checked after each operation. Each target reloaded 50 recipes then zero. review_recipe_devices.py checked every CRC with zlib and confirmed only four tag bytes erased per slot, identical files between targets, and all surrounding bytes intact. The exhaustive writes are native tests. Only the initial repair uses the DS reference. Invalid indices, read-only failures and delayed UI publication on write failure are intentional native safety differences. No claim about power loss.
- 50 duel deck round trips with distinct data, both sides and name lengths 0 to 24 checked against the entire shared state using the EUR offsets c02, c04 and c4c. Serialized cards occupy 108h bytes at +1ch in a 124h deck. The player deck at gSave+b00h was checked through both list entry paths. deck-test also compared 26600 list bytes, checked linked cards and cleanup, loaded all 32 samples and returned the packed player deck. Percentage scope is owned decks and sampled catalog inputs. The loader retains an existing links buffer until release.

### Forwarded context

Passes 10 and 11 use --single-record then --forward-pointer. Of 1,092
eligible rows, 24 forward an otherwise unused integer to one of 16
reviewed single-record providers. Require the same callee and first
record, one definition on each target, and no use of the trailing
parameter by the provider. Reject a live value, a second record, or
an argument expression. Twenty pairs match directly. Three more match
with checked pointer types (Wingbeat, Chthonian Blast and 0222e5e4).
The discarded store in Chthonian Blast retains both damage calls.
Last Will differs on both targets and needs a separate trace.
Cumulative dual builds rose from 190 to 214, exact pairs from 71 to 94.
These comparisons cover callers under the native contract only.

### Last Will

- last-will: review-will checks all 65536 flag words at 127, 128, 129
  and 384 on Linux and Wine. The EUR instructions at 02217384 and
  02217394 extract bits 12..13 and 6..11. At 022173e0 the comparison
  uses the full word at CE288+5a8. Observers verify order, argument
  identity, return propagation and unchanged adjacent words for BL
  021e276c, 021ae400, 021d5b80 and 0221d288. The last provider ignores
  its second argument. This covers the resolver boundary only, without
  executing a special summon. Both object differences remain recorded.

### Private record views

Pass 12 (--typed-owner) accepts only a direct local assignment from
void * to the EUR parameter type with identical local structure text
and unchanged trailing parameters. Reject adjusted pointers, casts,
changed definitions and unrelated typedefs. Of 1,091 rows, 14 qualify
and 12 produce identical objects on both targets (214 → 226 dual
builds, 94 → 106 identical). One unused local and one signed comparison
remain. This establishes body identity within the native context.

### Trigger cursor and five selectable slots

- target-words: review-targets runs 135168 writes on each target.
  The three EUR stores at 0223dafc, 0223dbf8 and 0223dcb0 write
  halfwords starting at +8 after advancing byte 7. Check all 72 bytes
  including both adjacent triggers for each index 0..7, both sides,
  all 11 slots, 256 field copies and explicit copies 256..511.
  The explicit writer ignores the field and clears kind. Only the
  first five halfwords are selectable targets. At 02242434 only the
  last is read. The scans at 02243da0 and 02244b8c check earlier
  matches too. 8640 calls through the three real registered filters
  include occupied zones, matches beyond count and owner restrictions.
  This also exercises the machine-identical 02244b08. ARM inspection
  and host boundary tests only, without an active battle or DS replay.

### Trigger actions

- action-queue: review-actions exercises the production readers and
  queue with EUR card data on both targets. 306432 reads cover indices
  0..132 at all 128 ring origins, both count bytes, optional location
  output even on rejection, absent cards, wrong copies and generation
  changes. Copy 256 is refused for host safety, outside the 256-record
  domain. Check all 65536 location flags on the 100-point cost 14be
  including owner inversion and kind 35. Check 80 pairs of commands
  for both players and rows, plus 60 immunity pairs using 164e, 1814
  and 1437 to distinguish full, opposing-only and trap protection.
  Compare to EUR C branch conditions and queue words. This tests the
  wrappers and their live providers without claiming all costs, chained
  flips or a new DS replay.

### Spell immunity

- immunity: review-immunity checks 166560 cases on each target.
  The ARM load at 021c1b00 uses CE288+5c4. Literals 022cf1a4 and
  022cf1ac correspond to slot offsets 8 and 16 with player stride
  0868. Assert those fields and check all low seven flag bits,
  the field spell alias, inactive and blocked cases, two linked
  sources (types 5..12), both owners and global versus one-sided
  protection on card 1636 with and without bit 10. The two
  021b3240 calls and active-card providers are live. ARM inspection
  and EUR C conditions are the reference, not a recorded DS match.

### Independent f1bab3bb8 candidates rechecked at fe29648a7

All 17 EUR and host source pairs matched their fingerprints. Rebuilt
both versions with current flags. All 34 object pairs matched the
external checksums and the allocated sections, symbols of interest
and relocations of the production builds. Two supplied candidates
changed the call target and require additional evidence below.

Pass 13 (--reuse) independently reproduced 15 cases plus 021f81a4.
The latter uses unsigned shifts as in ARM 021f81ac/b0. Only its first
branch converts the argument to a boolean. The second forwards the
original pointer. The eight checked providers each have one export per
archive. 021ff46c forwards to 021ff3bc which ignores the parameter.
Stats use signed words 4..7. The two production storage objects place
022cf178 and 022cf1a4 at +12 and +56. review-reuse exercised both rows,
28 hand gates and 80 flip predicates with 4507 and 5418. Body identity
under the host contract does not validate all callees. 241 dual builds,
122 identical pairs, 119 differences. Four additional attempts failed
strict compilation and stay open.

- move-prefix: the literals at 021de418 and 021de90c both point to
  021de134. The first sets (14,2), the second uses (15,flags).
  review-reuse compares the live wrappers against the original six-byte
  descriptor passed directly to the same provider, checking result,
  duel state, events and command queue. Both targets passed 2816 pairs
  over both sides, 11 slots, turn order, owner inversion, field and
  flag4. Accepted 608 single destructions, 608 mask destructions,
  704 removals without check and 608 with check. These are native
  differential tests. The two original substitution failures remain
  in eur-machine.tsv because the adapter changes the target.

### AI attack stat readers

- ai-bank: review-ai_stats compiles five original EUR functions with
  renamed entries and a typed output bridge. The normal game build is
  independent of these sources. Compare 512 full 484-byte banks with
  distinct occupied and untouched slots, hidden and revealed cards,
  life 999/1000, both viewpoints and active-bit restoration. The ROM
  at 022838cc calls 0227b090 and steps by 20 and 44 bytes. The cached
  maximum reads 022cd524+40, equivalent to 022cd538+20. Verify 12288
  scan pairs (cached and live), 2048 pairs of maxima and 19200
  source/target predicates including level 3/4 and defense 1999/2000
  on Linux and Wine. ARM 0227b0fc extracts 13 bits and 0227b144
  loads the signed attack at +20. The live scan uses the original
  cached scan for one mode and a separate maximum over eligible
  records for the other. The underlying stat and restriction providers
  are shared. This does not establish a complete AI turn on DS.

### Shared stat output contract

Seven callers now use the same typed declaration as the providers.
Six former integer arrays retain the previous 16-byte stack alignment.
No alignment change to a record, array stride or save data. The first
trial without explicit alignment moved Win64 stack addresses. All 14
accepted object pairs match before/after, including the loaded sections
of the actual game build. The release linked at the previous comparison
epoch is byte-identical to the tested da7369851 PE (ea74895196…).
pc-check, review-ai_stats, review-reuse, review-limits and review-traps
passed on both targets. No new campaign replay. An eighth trial in
attack_checks.c still changed GCC code and was not integrated.
field_status.c uses a subrange of a larger buffer and was not changed.
The type migration alone closes no behavior rows.

### Selection contracts

Pass 14 (--selection) admits four exact pairs. 021f980c forwards the
actual pointer to 021f4a84 and passes an integer side to the real
CountListableCards. 02280b74 uses signed stat outputs with the array's
original 16-byte stack alignment. Omitting that alignment changed
Win64 stack displacements. 0228cdc0 maps a 20-byte slot, phase and
turn fields and opponent life. 0228df3c passes the same record to
022576d8 and all nine calls to 0228c81c. A first count of seven failed
closed. Recounted on the EUR source. Controls reject changed offsets,
used locals and changed providers. Cumulative 245 dual builds, 126
identical, 119 different. This establishes the callers only.

### AI scoring and slot exclusions

- ai-score: review-scores compares 40960 hand reads (80 slots and
  256 copies per player), 200 battle scores including card 139c,
  96 maxima and 30 actual list counts for zero to two matching
  copies. At 0228de4c ARM calls CountListableCards with literal 198e
  then returns r0 directly despite the reconstructed void signature.
  At 0228dec4 ARM loads a four-byte hand record and extracts the
  eight-bit copy index and bit 13. At 0228c840 the register shift
  excludes a zone. For skip -1 the low shift byte is 255 or 15,
  neither touches a legal monster slot on the requested side.
  Compare 768 real choices, perspective and post-shuffle seed to
  the direct selector on Linux and Wine. Fixed seeds here are
  test inputs only. No campaign timing inference.

### Single-slot movement

- move-single: review-reuse now covers 4928 comparisons per target.
  The additional 2112 compare single-card removal (flags 0 and 2)
  and source-less departure to direct calls. ARM 021de664 forwards
  r3, 021ded00 clears only the ID halfword and 021ded14 restores it.
  The object comparison covers the original trigger in the live event
  table after the call. Accepted 704, 608 and 704 respectively.
  The earlier 2816 pairs still agree.

### Attack restrictions

- attack-gate: after the initial GCC mismatch, testing the unsigned
  flags word directly at index i (1..6) retained the original bit test.
  Both compiled objects match their previous versions and the release
  PE is byte-identical to the tested build at the same epoch.
  review-gates compares 22400 inputs per platform against the frozen
  EUR gate. The ledger checks the source, only exposing the implicit
  unsigned promotion in the deck-count comparison that failed strict
  compilation, plus two symbol renames. No disabled diagnostics.
  14130 accepted, 1400 prohibited (10h), 6870 blocked (13h), including
  350 reversals from attribute counters. Compare the entire duel state.
  Covers both sides, modes, player life boundaries, deck count 0/1
  and selected effects. Providers are shared. This does not exercise
  every card-specific condition. pc-check, review-ai_stats and
  review-scores passed after the type change on both platforms.

### Field status storage

Five modules share an 84-byte field status view. The 44-byte stat
record begins at +36 and level at +80. Preserve the word view for
caption helpers. The independent navigation source remains untouched.
All ten loaded production objects match. The PE at the same epoch
matches ea74895196… byte for byte. resource-eur on Linux and Wine
checked card data and both players' five live panel records (all
stat bytes, level and guard words), 1460 catalog entries, scrolling,
pile labels and 144 deck rows including three unavailable entries.
The comparison uses the real stat provider as reference for panel
storage only. No added row in the fixed 1627-function population.

### List dispatch domains

- list-domain: read all 391 sorted rows at 022cad34 directly from
  overlay 2 in the EUR ROM. The five guarded callbacks have exactly
  2, 8, 2, 6 and 2 matching keys. Source comparison excludes only
  guard, include, unused marker and blank lines. review-domains
  verified live lookup and callback identity, list count, ID and
  area on positive and negative inputs for both players. The initial
  negative 4007 was itself the expected 0fa7 for 189a and was replaced
  with 5418. The game was unchanged. Linux and Wine passed 80 such
  cases and 668 additional list checks for index 390. That row uses
  key ffff but dispatches by a different argument. Its four piles
  passed from empty through full capacity. Keep 02253390 open until
  its callers' kind domain is established.

### Hand selectors

- hand-rows: EUR hand base +0x120, side stride 0x868 and packed copy key preserved in five callbacks. Two obtain the +12 halfword through the bound trigger instead of the DS owner pointer. Dasher reads the same event count/kinds/values at +5d4/5dc/5fc. With the production providers, review-hand_rows exercised 1,459 EUR entries on each side across all 80 positions with matching/mismatched levels, second and final reaction entries, wrong copy, player or event. Linux and Wine each passed 72,950 assertions on inclusion, list zone and trigger preservation (4,176/312/2,088/40/1,090 accepted). Scope is addressing and selection given the same card and summon services. No independent hardware run.

### Hand and grave pairing

- paired-rows: four more selectors only widen row addresses or bind the same owner halfword (+12). review-hand_rows also exercises hand +120 and grave +418 with counts at +14, both players, all hand indices, adjacent targets, high/low zombie thresholds, equip icon, ordered attack filtering, one/two gear materials and active/inactive fifth monster. Double Attack writes the level before checking slots, leaving the adjacent halfwords unchanged. 1,920 additional calls per platform (Linux and Wine, EUR IDs 6841, 6341, 6293, 6940 and 4507). Synthetic positions, shared game providers, no campaign or DS trace claim.

### Grave activation bound

- grave-owner: EUR ARM 0224ff2c reserves 80 bytes, compares type 23 and icon 0 at 0224ff98/ffa8 and stores a byte at 0224ffcc. The initial test wrongly used 1315 hex (type 22, icon 0). The adjacent 1316 (type 23, icon 0) passes. All 225 matching EUR property rows are non-fusions. With an 80-card main deck and fusion-only extra, original unmodified owner cards contribute at most 80 matches. This does not establish a bound for corrupted or transformed data. Linux and Wine review-hand_rows each passed 324 synthetic cases (0–80 retained among 110, both players, depth 0/1) including index 109, zone and owner restoration. Checked the +484 depth and -24 previous trigger adaptation by source inspection. No production capacity or rule change.

### Summon table dispatch

- summon-rows: check_frame_bindings verified all 27 original 16-byte entries and 54 callback relocations against EUR. The native stride is 24, action at +16. The five 02259a40 actions use pc_summon_without_index, matching the selector's identity comparison. review-summon_rows links the real table, searches, filters and command dispatchers, with test-only capture functions at activation and command boundaries. Linux and Wine passed 486 cases each across both players, first/last rows, accepted/rejected predicates, reaction kind 5/6 exceptions, duplicate grave IDs with distinct copy keys, reverse order, and three action indices. Checks include the unsigned sign-bit shift, grave +418 and low halfword index of 02259914. This covers dispatch and packing on these ABIs, not the effects beyond those boundaries or the independent 1a04 override.

### Pass 15, player row addresses

`--row-addresses` tests six byte-base lifts, including two fusion material selectors. Keep EUR pointer arithmetic and calls, remove narrowing through 32-bit integers, preserve unsigned ring comparisons. Six positive and 18 negative controls. Candidate compilation took 8.8 s (3 workers). Five equal pairs, bringing both-target builds to 251 with 131 identical and 120 divergent. The 022979bc COFF object uses different registers and instruction lengths. Its three shifted REL32 sites still target the duel, hand count and CountInHand, but the object is not identical. Retain the difference in the machine ledger.

### AI row traversal

- ai-rows: EUR ARM 02297b44 loads one word at 022d016c+cec, matching turnPlayer at +1cec despite the reconstructed void pointer. 02297b88/7c68/7d50 compare 67/185/276 rows. check_frame_bindings verified card IDs, targets and relocations including the 4+5 short tables. review-ai_rows tests all stop positions and misses on both sides, 129 monster candidates among 276, phase resumption and a nonzero adjacent turn counter. Test-only probes record exact addresses and arguments at the decision boundary. 810 routes plus 12,288 field checks per Linux/Wine target. All 1,024 back-row flag/activity combinations per side, adjacent hand thresholds and each front position support the byte-to-player base change at 022979bc. Retain the COFF mismatch in the machine ledger. No claim about AI decisions inside captured callees.

### AI reply scans

- reply-rows: EUR ARM 0228c1e4 and 0228c344 store one player word at 022cd524. +5d4 count and +5dc reaction kind select 61/23 temporary records, before 202 general candidates. The outer loop tries 93 first. FNV-1a on EUR overlay bytes at 022c8610 (46 bytes) and 022c863e (122) matched the loaded tables. review-ai_rows checks each stopping point plus exhaustion, both sides, inactive and active reactions, null context fallback, monster, friendly trap, 13f9 exception and flipped ownership. Linux and Wine passed 16,620 routes each including exact temporary card/function, static addresses and a canary after the player. The candidate evaluator itself remains outside this proof.

### Shop inventory and day boundaries

- pack-days: review-packs compares six linked functions against frozen EUR bodies checked by review_ledger. The reference uses the +156c byte array and 28-byte DS records, +938 and +a74 relative to the preceding 16-byte header, +9f0 interior pointers and the word seed at +38. Only binding macros, fallthrough comments and unsigned shifts are specific to the fixture. Linux and Wine each passed 30,356 full save comparisons including the next RNG output and calendar call sequence. Includes 5,828 sale masks, 256 sale/plan/delivery cycles, 0 to 64 rarity slots, age -1 to 29 across all states and 26 pack numbers plus zero. Stock above 64 is outside four 32-bit words. Calendar outputs are controlled, mail side effects and disk persistence are outside this test.

### Academy save views and EUR lesson trees

- academy-rows: EUR relocations 020c3f4c/54 point to 020c3f70/58. review-academy_rows reads the two private trees independently as 28-byte nodes and checks all 234 tutorial and 48 puzzle entries, links, admission, read and shown bytes (+1868/+1888/+18a8), and full save preservation across 256 snapshots. Includes chapter thresholds, levels 0–31, clear flag, card discovery, old bits, second calls and allocation balance. Completion halfwords +18c0/+18c2 passed 4,096 reads (all low bytes, four bits each, repeated). +156c pack percentages and new flags in stable state, and +1854/+1858 gift totals across all clerk states passed 25,166 cases. Linux and Wine also passed academy-test, five languages and 1,391 cards. Covers current EUR resources and non-null tutorial destinations, excluding malformed trees and screen fidelity.

### Academy scripts and presents

- academy-gifts: review-gifts resolves the EUR script pointer tables directly at 020b59e0/5ab8/5b30 and compares every valid store and reference-room path, including the late clerk variant and RNG state. 448 time and weekday sets, all four clerk states, 14,336 arrival decisions (notice flags already set), repeat gifts, subtraction, pack percentages, packed +18 story card and actual inventory. The 4,260 bytes at 020b5e20 match the linked table. 14,976 checks across all 33 populated people with aliases, all tiers, fallbacks and 128 seeds. Person 47 tier 2 has ten valid entries and the next row starts with -1. The native bound preserves all ten choices without dereferencing past the array. Linux and Wine passed. Empty placeholder rows, invalid script IDs, initial mail delivery and full scene playback are outside this evidence.

### Script ownership after duels

- script-transfer: review-postduel checked 94 EUR chapter rows for WIN/LOSE/DRAW with and without matching scripts. Both targets loaded 420 results, returned empty on 126 absent and 282 pre-chapter requests, and passed 32 card gifts including both first-meeting branches for 47. Also checked home, chapter progression and the missing-chapter fallback. The host pointer is consumed once, with the original 32-byte event intact except the intended gift field. The allocation count in bytes returned to baseline on each call. C byte comparisons use separately loaded expected paths. Python independently verifies the filenames, lengths and FNV-1a fingerprints of 456 loads and 408 empty results from the ROM overlay and NitroFS. These tests invoke loaders directly and do not replay 420 duels.

### Text resources, strings and typing

- localized-text: review-texts enumerates the independent EUR NitroFS name table. Both targets found 5,152 names with and without a leading slash and rejected 5,152 altered paths. Tested non-overlapping NUL-terminated copies/appends including high bytes, return pointers and adjacent canaries. Verified 486 pack string offsets, lengths and FNV-1a fingerprints using all six EUR language suffixes and all 27 rows, full and names-only. Checked context separation, negative unload, repeated free and five game text languages. The first draw run lacked the mono sheet. Loading the required 12/14 widths and 12 mono fixed the fixture. The three game draw callbacks match the EUR timer and cursor operations across 1,296 ticks including full tile buffers. All 65,536 timer/delay pairs also passed without a callback. Evidence applies to valid buffers and direct file paths. No claim about malformed input, variable-language path expansion, or DS pixel parity from shared drawing code.

### Campaign scene save and dispatch

- scene-stack: review-stack on Linux and Win64/Wine compared the complete snapshot for eight records at Save+9b8, count at a38, pop arguments and 875 valid resumes with depths 0..7, including all five skipped modes. The extra count-eight resume refusal is a native bounds guard. Verified system work at Save+12 (0x92c bytes), separate sleep word, reset and first callback 02000c44. The four cleared words retain EUR offsets while the host callback lives outside the serialized data.
- Checked all modes 0..56 against three saved parents (171 cases). Decompressed EUR 020c3bc0[4,6,8] selects 020c4204 rows 14..16, matching 021d0afc, 021cc01c and 021cb700 in overlays 11..13. Scope is effective handler selection after dispatch, including replacing the DS pending overlay request with a direct native function. No claim for loader timing, unrelated destinations or malformed saves.

### Map, sleep and spirits

- spirits: review-spirits on Linux and Wine reads the six EUR effect triples at 020b59ec, all 18 name references at 020b5ae8 and the only special location word at 020c59ec. Of 68,400 chapter/part/duelist combinations, only 10/6 ID 45 selects spot 1. Only the spot field is consumed by overlay 11. Checked 95 locations at person stride 24, 950 name choices across five languages including both aliases, and all 65,536 time/flag byte pairs for sleep.
- Ownership masks (1,152 cases for IDs 76..93) are distinct from the 16 saved level entries (816 effect cases, including no active spirit, all three levels and unchanged snapshots). Invalid indexes and levels remain guarded. This checks data lookup and selection, not every effect consumer.

### New day

- calendar: review-calendar compared 1,920 whole snapshots plus the next RNG result on each target against the frozen EUR body (from TimerEntry onwards). Both sides run the real inventory, day, mailbox and calendar functions. The test varies weekday, day saturation, sales count and neighboring bits, rest timers, delivery states and event thresholds. Independent checks cover all 80 mail flags, the sales word and day saturation. This isolates the StartNewDay layout adaptations, not the correctness of every shared callee.

### OAM transfers and resets

- oam-transfer: review-oam previously failed at byte 8 (00 vs c0) after shrinking the sprite list on both platforms. EUR ARM 0207ec70 and 0207ed9c select the mode at +20. Reset writes 192 at 0207ed04/18/5c. Whole transfer clears 32-bit words, separate mode only the first attribute. The affine upload loop uses the reserved end at 0207eeec. The native pending arrays now start at halfword c0, distinguish these transfers and retain matrix words across separate resets. Invalid ranges have zero capacity.
- 50 full bank comparisons plus resets per target including empty, full, shrinking, nonzero start, signed matrices, zero matrix capacity and overflow. The three initialization/provider rows remain open because reservation IDs, overlap detection and the third software bank are outside these tests. Visible sprite counts remain host-managed.
- pc-check, activation, real resources and replay passed Linux/Wine. p2045/46 against saved EUR captures still give 1193/1195 and 6091/8057 exact screen pairs and 1850/1880 combat states. Same state logs and first combat discrepancy at 6972. This corrects buffer contents without claiming a visible gain.

### Script animation tracks and release check

- track-control: review-tracks checks 68 mask operations including unsigned bit 31 and 19,200 frame indexes per target, 24 independent tracks borrowed from EUR menu cursor, quiz and title banks. The reference calls the individual cell APIs in EUR order. Both restart and terminal frame branches ran. Covered 16-bit argument narrowing, pause and visibility masks, single and all-track writes and release back to baseline. This isolates control logic, sharing the underlying tick primitive.
- Clean 33cc92469 checkout-index build, empty Zig caches, 107 seconds, 5,399 objects, no Python. Warm and clean PE SHA-256 0bc41e0bea42073d25bd04a397f41eef43ce26db9e009c920f6e54d3568a8bc0. Windowed Wine --play p2050 passed 1,692 frames, four scenes, exit 0 with unchanged save and trace. Audio disabled. p2045/46 RGB555 files identical to p1956/57. The private local build/solo executable was updated after verification, previous binary retained in p2050.

### Native model contexts

- model-controls: review-materials on Linux and Wine checked native Context replacing the EUR 0x284 object, and the 0x34 Result copied as eight native pointers plus five words. 34 pool searches, 96 constructor cases with and without tracks, null/full rejection, parent preservation, callback identity, eight sentinel entries in each bank, scalar defaults and resource counts after release. Scope is empty texture lists and successful initialization. The additional archive ownership and nested release paths in 0200ade8 remain open.
- Checked all four mask words (EUR +6c..78) with 272 full-context comparisons, 512 lights on 0x58 material rows at +40..43, 32 borrowed matrix pointers and replacement, and all 65,536 color words at 33 fade levels with backup restore and double cleanup. Only one palette index during a fade and amounts -16..16. Invalid index rejection is a host guard.

### Pass 16, shared prompt and selection providers

- From native, python3 -B tests/review_families.py emits open rows by module/address, first host/Win64 blocker and ordered candidate contracts, counting each primary once. This is a prioritization report only. Among 842 open rows before pass 16, duel state appeared in 256, callbacks in 44, messages in 37. These overlap. The new pass selected the request providers shared across these groups.
- review_objects.py --providers derives edits from EUR tokens, forms no new integer pointer casts and requires known exact registry addresses, unique exports and unchanged forwarding wrappers. Local message buffers are 256 bytes. Literal numbers in accepted cases are 2 and 3. Only the first placeholder is replaced. Signed dynamic values remain outside the proof. Only native fallthrough comments at unchanged edges are retained. Run tests/review_provider_controls.py for 17 negative controls and make -f tests/title.mk review-providers with ROM to check 10 filter IDs, 10 slot dispatches, 15 numeric formats and 51,065 localized name formats per platform. This covers dispatch IDs and bounded input strings, not a full duel for each effect.
- obj2058 in 10.7 s, repeat obj2062 in 12.3 s with identical report. 421 pending overlay rows screened, 61 transformed. 44 failed both compilers, one only passed Win64 and remains open, 16 equal/equal. Cumulative direct-object verification took 16.678 s, preserving relocation targets and addends. Pass plus verification throughput 35.1 new matches/minute, excluding tool development and tests. Including development from dbe2c35cd to ledger validation at 23:09:46 UTC, approximately 2.0/minute. 147 mechanical proofs in total. 826 open including 822 pending. Five previously refused sites remain untouched.

### Pass 17, duel storage

- review_objects.py --arena checks EUR overlay 2 BSS symbol addresses against their names, limits aliases to 022cf16c + 1dc0, retains byte expressions, checks native type/stride/offsets and declines the legacy pointer at d10. One double match for replyValues[1] at 022d0e6c + b2. Three more for id-only cursors at row stride 868, slot stride 20 and id offset 30 with no numerical use of the address. No wider claim about other members. review_arena_controls.py rejected 15 mutations. review-layout passed Linux and Wine including distinct neighboring records.
- obj2065 in 12.8 s: 76 attempted, 63 compile failures on both, two on one, seven with relocation changes and four identical on both. Cumulative direct verification 17.359 s. 8.0 matches/minute for the automated portion and under one/minute including development. This family exposed more additional blockers than pass 16. 151 mechanical proofs, 822 open.

### Pass 18, common list controls

- review_objects.py --ui requires matching EUR overlay 10/15 declarations through Cursor, matching source tokens after prefix substitution, no overlay-specific globals and a closed dependency set with one provider per target. Native lessons include the native mail control declarations. The two adapted sprite callees additionally match non-affine calls with room 0..128. In obj2067, 28 eligible providers, 24 changed callers or providers, 14 identical on both targets. Eight have additional compile blockers, one retains different relocations and one different instructions. Only the matching twelve lesson callers and two sprite providers receive evidence.
- review_widget_controls.py checked dependencies and twelve negative cases. review-widget on both systems checked 4,902 complete bounded OAM outputs with sentinel neighbors, all capacities, all scroll areas plus the thumb, plus 300 cursor rows and 4,288 scroll settings. No claim for affine calls, unrelated menu layouts or untested visual transitions. 13.8 seconds plus 19.79 seconds cumulative object verification, 25.0 new matches per automated minute and about three per minute including implementation. 165 machine proofs. 808 open.

### Scene bindings and register lvalues (pass 19)

- Run tests/review_scene_ports.py, then --scene-ports. Five card owners are 15-word contexts in the EUR headers. The character alias is the field at +8 per ov014 BSS and header. The separate three-word pack owner survives card rebinding. Check native owner types at each insertion. card_work.c forwards the same owner to CardData_SetWork, which clears the full expanded record. The two allocator calls preserve the owner and alignment 4, using scene_allocator.c's sole process heap. This applies to successful allocation, without equating DS heap exhaustion with host allocation failure.
- Only standalone writes of matching width to the two display controls, power control and the model register qualify. 7 positive and 28 negative checks. Eight of nine substitutions identical on both targets including game object verification. FadeInTitle stays open (DisplayControl bitfields). No new runtime or image claim. 8.9 + 20.056 seconds, 16.6 matches per automated minute. 173 machine proofs, 800 open.

### Direct script owners (pass 20)

- tests/review_script_ports.py joins the independent header test addresses to main symbols and direct enum slots. 23 addresses, 6 path expressions, 2 stride loops and 87 negative cases. --script-ports only removes path narrowing for exact consumers and checked 32-byte rows. Script_SetPath retains the pointer at the same index. No host address inserted into serialized records.
- 19 candidates, 9 exact on both platforms, 6 compilation failures (including separate Deck pointer in OpenRecipeList), 4 distinct relocations including extra abort guards at start. All ten remain open. 9.4 + 22.066 seconds for final substitution and cumulative verification, 17.2 matches per automated minute (13.3 including 9.0s pilot). Rebuilt review-headers on Linux and Win64/Wine: 103 roots, 101 F1 and 757 part kinds and initial commands match the private EUR dump. No claim for subsequent commands. 182 machine proofs, 791 open.

### Surplus duel context arguments (pass 21)

- tests/review_spare.py and --spare. Six unique providers on each target. Five EUR bodies never reference their second argument, one already takes a single pointer (02223d48, directly included). The caller may omit only an unmodified plain trailing parameter at these exact calls. A dropped caller parameter must have no remaining use. Calls forwarding the same parameter to other functions stay intact. The 021fbe90 companion AddPlayerEffect declaration widens f0 from unsigned short to a word. Its source is an unsigned short field, so the bit, ID, one and zero are all representable by the actual four int inputs.
- Five positive, fourteen negative controls. Eleven of thirteen candidates identical on both targets including game object verification. 02222cac has another pointer truncation, 02234650 an unresolved CE288 binding. 8.9 + 23.177 seconds, 20.6 matches per automated minute. 193 machine proofs. 780 open. Grouped review-actions, review-reuse and review-providers passed Linux and Wine including 65,536 cost flags through 021f49d0, 306,432 target reads and 4,928 moves. This verifies spare argument removal for the callers, not the full effects of all reached providers.

### Edit-level triage at b0c6e3121

- review_families.py retains the first six columns (verified identical on all 780 rows) and adds primary-edit and other-edits. Per-hunk changed tokens exclude unchanged providers. Prioritize explicit failure branches, then named dependencies, storage and syntax. This is a conservative triage heuristic, never a proof. The first-blocker column still records compiler or object diagnostics independently.
- 145 guard, 88 duel state, 87 field, 85 global owner, 76 provider, 46 sprite bank, 44 type, 38 video memory, 33 branch, 24 callback, 20 duel message, 19 scene save, 17 allocator, 15 archive, 14 card storage, 8 text, 8 other, 2 address, 5 excluded, 4 unscoped, 2 clock. Primary counts are disjoint. Duel state is referenced in 231 functions but has a changed token in only 108. A guard may mask several unrelated differences here.
- Passes 16–21: 842 to 780 open, 62 newly justified in 1,760 seconds by commit times dbe2c35cd to b0c6e3121 (2.11 per minute including implementation and grouped checks). No production edits in those passes.

### Registered card ID guards (pass 22)

- Run tests/review_dispatch.py, --dispatch with the private EUR ROM path and review-catalog. The new pass reads activation, resolution and selection addresses for 1,706 rows in four EUR tables. Only guard defaults outside the exact case set qualify. Two if chains use exact branches. ID is the first halfword. 0221a798 additionally accepts 14fd via 02222cac, which forwards the same record only in that case. No claim for a caller passing an unrelated or corrupt ID. Seven switch negatives and one positive.
- Nine exact pairs covering 22 registered or forwarded ID routes. 0221af90 keeps the pointer returned by GetCardWordByCopy through 0227adb8. 022260cc documents the existing phase fallthrough. 0222e404 uses the verified fit wrappers, 02243ae4 the direct typed callback. Three candidates remain open (0223fdb4 and 022414ec formatting, 0224215c context and owner calls). The catalogue test matched all five callback words on Linux and Wine over 327,680 queries per platform including 812 subtype hits. This does not execute each callback.
- 9.7 + 24.815 seconds for final replacement and object checks (15.6 matches per automated minute, 5.5 including both exploratory iterations). 202 machine proofs, 771 open.

### Grouping binutils reads after pass 22

- Fresh reads, no persistent cache. Partition by object format and identical ordered loaded section names, at most 64 paths per invocation. Check each output boundary against the paths and format. Keep each object's own sizes, alignment, flags, relocation targets and addends, bytes and disassembly. Additionally require the same unique global text symbol offset in the test and production objects.
- All 766 distinct objects across the 808 candidate/production paths had identical individual and grouped dumps. 14 synthetic control dumps matched individually including changed targets, addends, constants, operations and widths. On identical inputs the cumulative 202-proof report fell from 24.815s to 2.654s. Diagnostics took 2.153s. Both TSVs were byte-identical to their pre-batch versions. No statuses change here.

### Combining contracts (pass 23)

- --combined with the EUR path composes existing first-pointer, slot wrapper, filter address and registered guard derivations. Four exact callers combine pointer and registered callback changes, including 022107b4 as request type 7 at Magical Dimension. No change to ordering or dispatch identity. Two more combine counts with prompt buffers. 0221e2a4 requires a positive graveyard difference. 022414ec selects one of six IDs, with phase at least six and its variable increments limited by a two-bit field or free zones.
- tests/review_combined.py checks both and nine negative variants. Both review-providers targets match 7,035 additional formats (seven EUR messages, five languages, values 0–200, independent decimal construction) plus prior controls. No equivalence asserted for negative values. Six of 14 exact. Seven fail compilation on both targets and one on Linux only. 9.4 + 2.660 seconds, 29.9 matches per automated minute. 208 machine proofs, 765 open.

### Fractional cell placement

- Native direct cell submission truncated positions before applying the EUR non-affine 0207f934 bias. For example Y = -0.5 produced EF instead of F0 for the first tested part. Share signed fixed-point rounding across manual OAM, direct cell and animation placement. Script 02029a88 intentionally keeps its earlier 4-bit truncation.
- review-submit: two engines with independent 32/128 byte mappings, normal/blended, short/extended palette, all four cells from a title NCER and positive and negative fractional neighbors. 2,592 submissions per target. Comparing the six bytes per part against independent EUR arithmetic, 6,760 of 8,424 wrong before, zero after on both. Neighbor engine unchanged. Widget, track, OAM, 144 decks and 1,586 dispatch traces passed per target.
- p2092/93 real title-run replays on Linux and Wine versus p1794/95 EUR. Continue unchanged 1,193/1,195. Tournament 6,091 to 6,188 of 8,057 pairs. Compared to p2046 all changed unique frames now exact: 79,864 upper pixels in 12 mode 4 frames, 17,804 lower in 7 mode 6, 365,666 upper and 48,038 lower in 78 mode 8 frames. No extra mismatches. Identical state logs. Combat still 1,850/1,880 and 836/2,688 pairs. Raise regression floors per mode.

### Non-affine sprite owners (pass 24)

- tests/review_sprites.py and --sprites with EUR ROM path. 164 NCER banks in six solo directories have 8-byte rows. Use the owning animation and relative cell index instead of stepping a DS pointer. Preserve engine, position, order, priority, picture, palette and mode. No matrix, doubling or mosaic. 0207f934 ignores the affine index for a null matrix, including the portrait loop. Copy the two named Point members explicitly. Janken uses multiplication for its potentially negative 20.12 pixel inputs. Limits are the valid input ranges, loaded banks and available SpriteList space. Eight negative controls.
- 15 of 16 callers identical on ELF and COFF. Ov019_AddPortraitSprites keeps a loop instead of the three separate submissions, producing distinct ELF relocations. Leave it open. 23.6 + 4.911 seconds with one worker during a fresh build, 31.6 matches per automated minute. 223 mechanical proofs. 51 restored, 826 justified, 750 open.
- Release 9e1023e85: clean checkout with new Zig caches took 108s, 5,399 objects, no Python. Warm and clean PE SHA-256 478fb6aac3b02c71294ed077da8e780ce114c048f3f0e00f4512c4e71fd6800f. Wine release --play: 1,692 input frames, 4 scenes, unchanged disposable save, identical window trace and exit 0. No physical Windows claim.

### Single-threaded display boundary

- blank: five intentional platform substitutions. The two callback setters use an independent host function pointer in place of the IRQ-masked word at SharedState+4. No foreground interleave within either assignment. The short delay and WaitIrq consume one display interval. Timer 0 control C1 selects the bus clock divided by 64. Its single initialization and advancing counter are represented at VBlank boundaries, not at arbitrary CPU cycles. Four 16-byte requests begin at +88 hex, copy on a nonzero first word to BG2/3 on each engine, then consume just that word.
- review-blank on both targets exercises self-replacement and self-removal, repeated tick initialization, 256 groups of 1–17 intervals, play time wrap, all 16 transfer masks, exact surrounding bytes and a second interrupt. Also checked 9,840 Game Over fade steps in six languages and 257 paired palette publications with second-frame sentinels. No proof of asynchronous IRQ scheduling, wall-clock equivalence or of the five-frame opening gap.

### Interior symbols across five overlays

- Pass 25, --owners ROM after both direct builds. Match the return key at button 5, the tile owner after three 32-bit words, the six outline animations at ButtonSizes+16, and two contiguous button runs of 5 and 2. Verify each button's own 10 bytes and each 64-bit pointer relocation, including zero addends. Check all 374 initialized bytes against EUR per target. The Game Over allocator prefix is 72 bytes, the palette flag is at offset 0x1150 or 0x198 from the second label, and each 28-byte message ends with a halfword at +26. Keep typed field accesses, including the flag tested by review-blank.
- 36 negative controls. Of 15 affected bodies, 10 match both objects, four fail compilation and FinishGameOver retains a relocation difference. 9.3 s for the pass plus 2.954 s for the cumulative report, about 49 matches/minute excluding development. 233 machine matches in total. 735 open including 135 guard, 88 duel-state, 87 field, 75 provider and 74 global-owner primary edits. The five excluded sites remain open.

### Duel menu and selection words

- Pass 26, --project. Four EUR menu accessors read mode at +4 and pointers at +68/+70 hex. The latter pair becomes +68/+78 around the widened scratch pointer. review-providers checks 1,280 rows in five modes with reversed entries, distinct scratch and ID arrays, and independent high/low bytes. It delegates flags to the existing provider. The low-byte return is in 0..255 regardless of the signed prototype.
- The other four use review-layout words at +1cec (current player), +1d44 (dialog), +1d70 and +1d78 (player and index), and the first word of the 20-byte state. The hand lookup uses a player number even where the recovered declaration says pointer. Filter 022107b4 round-trips through request 7. Both AI case transitions already document deliberate fallthrough in production. Preserve these annotations in the comparison. Eight offset and two absent-filter negatives.
- All eight equal on both targets in 9.0 s plus 3.404 s cumulative validation. review-layout and review-providers passed on Linux and Wine. No claim about every input reaching those callers. 241 machine matches, 51 restored and 849 justified overall, 727 open.

### Script initiation with an available slot

- Pass 27, --started. Restrict to a verified F1 root immediately followed by Start on the very same slot. Valid Open plus unmodified slot implies non-null script and successful Start. The abort is an explicit host failure for invalid data or exhausted storage, outside the proof. Add this guard to the comparison body, never remove it from production. 16 negative controls. The pack-opening header passed as a slot and the extra pairs precondition remain outside this rule.
- Both platforms verified 103 roots against EUR, 757 initial commands and kinds, 2,097,152 state round trips, then the actual shared background plus 24 alternating card/pack opens and 24 credits opens with background lookup, start and release. Four exact pairs out of four in 8.4 + 3.287 seconds. This does not establish that every caller always has a free slot.

### Sequence capacities at the common sprite loader

- Pass 28, --capacities ROM. Check 13 EUR four-path tables and 14 call shapes across six overlays. Require the precise destination array type and extent, never infer capacity from pointer width. Both PDA tables point to the same filenames. HitoObj has four sequences. The reconstructed room struct declared three pointers followed by a map button array. The native fourth slot is intentional. The map also binds the typed gameText member instead of the 15-word array. pc_bind_card_tables only forwards to CardData_SetWork. Its five-button loop has an induction range of 0..5 with no body mutation, so its signed comparison is equivalent.
- 56 rejected malformed calls. review-tracks uses a private NitroFS manifest and both direct builds. 164 NCER/NANR pairs, 1,947 sequence owners each platform, sentinels before and after each run, distinct elements, release to NULL and no net allocation. 19,200 animation frames and 68 mask writes still pass. This covers binding and capacity, not every picture or palette transfer. Six matches in 8.8 + 3.131 s. No changes to the game. 251 cumulative machine matches.

### Prompt names and numbers

- Pass 29, --names. Keep source order and distinguish a dialog number below 0x20000 from a live pointer. Check all literal return values of 021f4260 and bind only explicit calls to that provider. Other inputs are card/attribute names or the immediately formatted local Reasoning buffer. Remove the unused Earthshaker declaration and apply existing first-pointer contracts where necessary. Ten negatives. Six full matches in 8.7 + 3.467 s.
- review-providers initially lacked duel-records.bin initialization and stopped on an empty resource path. Load the same private records as title-run. Both targets now run 1,725 prompts per platform across five languages, 36 choice IDs and indices -1..6, attribute and card names, counts 0..12, and control codes. Verify the AI guard before rendering, then compare row and 0x7500 tile bytes against independently expanded EUR text through the common heading renderer. This is a formatter/dispatch test, not a DS pixel oracle or a complete replay of the five effects.

### Consolidated replay of passes 24 to 29

- From native with both direct archives built and the original toolchain environment, run python3 -B tests/review_objects.py build/batch-new -j3 --batch "$ROM" followed by python3 -B tests/review_object_report.py build/batch-new. The second command checks object evidence against the archives. For a cumulative machine table pass the earlier directories 1–23 before the new directory. No benchmark or test supplies game code.
- One shared ctags index and compilation plan. Each rule receives the unmodified EUR body, multiple candidates cause a conflict. An unlimited batch requires every previously recorded success in these families at the same module, address, name and rule on both targets before checking the direct objects. tests/review_batch_controls.py takes the combined directory then six separate ones and checks every affected row including hashes and diagnostics. All 55 identical, 49 accepted and six still open. Six negative controls include changing one target or the address. The cumulative machine table remains byte identical.
- The combined replay took 13.212 s plus 3.620 s for cumulative checks. Passes 25–29 alone previously took 44.2 s for comparison without report generation. The older 23.6 s single-worker pass 24 is not a like-for-like benchmark. No new credit for replaying the 49. From dbe2c35cd to 9a27f1173, 126 additional mechanical matches over 73.1 minutes including investigation, test development and production verification, about 1.72/min. 51 restored, 865 justified (257 by object comparison), 711 unproven.

### Independent bindings and the five deck stores

- Pass 30 (--tables, also included in --batch). gCardData+0, +4, +8 are independent pointers to card, pack and picture work. Verify 15 words in each deck scene, three words in the collection and a single handle for the picture. Janken uses the interior label eight bytes into scene state. Preserve each host failure branch on store initialization. These proofs cover successful calls with valid files and recipe images. They do not prove the called store implementations. The limit provider still has an unresolved final iteration beyond the EUR table.
- Run make -f tests/title.mk review-store-owners ROM=... STORE_IMAGE=build/shop804/recipes920.bin STORE_ORACLE=build/shop804/ref920/store.bin with the private EUR reference. Both targets passed three slots with adjacent sentinels, nine picture loads, 25 store cycles in five languages, the 26,600-byte DS editor prefix and identical 262,144-byte read-only backup throughout. The initial test wrongly required a positive trunk balance. The 40-card deck consumes the available cards, and recipes do not populate the trunk at init. Check all initial amounts, the 43/85 tune lists, 95 restricted cards, recipe counts and the independent editor prefix instead.
- 20 negative controls, 49 previous matches retained, eight new in 13.9 + 3.877 s. MonsterPicture_LoadIndex matches COFF only. GCC retains the destination in RBX over File_Load in production but reloads it after the call for the EUR temporary. Leave open. 265 cumulative object proofs and 703 open rows.

### Read-only disk menu differential

- limit-tail: successful table loads, global CardStore and a non-contributing extra EUR entry only. The original loop includes index 1460 but CARD_Prop.bin is 11,680 bytes, exactly 1,460 eight-byte records. The native bound excludes that access. On the mode 18 route from the private check968-host device, mapped DS RAM following the table at post-update 1010 yields ID 5444, absent from the 98 limited entries at 020be820. The limit is 3. This observation is after initialization, not an instruction trace. The global destination is the actual argument. The remaining loop and sorting code are unchanged.
- tests/card_menus.py now checks all 51,848 pointer-free bytes at 1010 against pre-update 1011 on Linux and Wine, using the same recording from Continue for modes 16, 18 and 20. Six exact prefixes, including the 95/31/53/11 counts, amounts and starting amounts for mode 18. All six devices unchanged. First PC run used an obsolete script pack and stopped at 704. Used current solo assets for the completed runs. States and RGB555 pairs still 627 and 21 of 686, 435 and 4 of 496, 632 and 15 of 686 respectively. No general visual or heap-layout claim.

### Shared geometry state

- gx-contract: tests/title.mk review-gx, Linux and Win64/Wine direct archives. 65,536 preimages of DISP3DCNT, 11 fog shifts, both modes, enabled and disabled, all RGB555 words and fog bits with varied depth/alpha/ID. Check adjacent storage and final 8192 bytes. Both EUR DMA branches join before use. Check exact edge, fog, toon and 32-word shininess result after two hostile register fills. No asynchronous latency claim.
- EUR global initializer compiled verbatim with separate owners mapped to 021a18b8 + 8, 76 and 188, all 612 bytes compared including holes. 192 stack resets (projection 0/1 × view 0..31 × three operations), 576 loads with distinct view and direction, texture column expansion, popped vs initialized projection, write-one flags, material restoration on frame reset. Only idle synchronous command completion and load modes 1–3 used by the port. No projection-mode 43 loads claimed.
- Thumb store sequences checked on 65,536 pairs including INT_MIN, ARM transpose on all 20 overlapping word displacements (snapshot before stores). Keep cold G3X_InitMtxStack and enclosing initialization open. Matrix contents pass but command mode 2 is not mirrored at 0440 by that path. No inference of raster parity.

### Cold and frame matrix reset

- gx-reset: review-gx previously failed the full IO comparison on Linux with stale MTX_MODE. Share the synchronous reset tail. Publish mode 2, identity command and cleared depth/error bits across matrix state and IO. Test the next 43 load without reselecting mode in all 192 cases, now 768 total loads. Compare direct and NNS cold resets against EUR steady-state writes, including the global block and neighboring bytes. No DMA or busy timing guarantee.
- Linux and Wine passed review-gx, pc-check, activation, assets, 144 deck rows, 1586 resolver observations. Boot replay with independent EUR captures retained Continue 1193/1195 pairs, tournament 6188/8057 and combat 1850/1880 states. First combat mismatch remains 6972. Logs unchanged against p2092 and p2093. No visual improvement claimed.

### EUR callback return values and refreshed inventory

- review_returns.py reads the private overlay only in the audit. Four void declarations obscure a live R0. Require unique entries and targets and the reviewed EUR instruction blocks. Verify the tail BX via literal, both BL destinations followed by POP without R0, the shared final BL after the step branch, or MOV 1 / STRH +8 / POP. The only body edit is exposing that result. 28 negative checks. No change to production calls or format.
- Combined batch 18.7 s + archive report 4.15 s. 57 matching pairs retained, four gained, 269 machine proofs cumulatively. 52 restored, 890 justified, 685 open. Since dbe2c35cd, 157 additional decisions in about 98 minutes (1.60/min including development, cold build and play). Primary operation counts from review_families.py follow. Guards 124, duel state 86, field 83, provider 73, global owner 72, type 40, video 32, branch 28, sprite bank 26, duel messages and callbacks 18 each, scene/save and allocator 17 each, archive 15, card storage 10, other 8, excluded and text 5 each, unscoped 4, address and clock 2 each. Triage only.
- d06cb0ad5 cold Win64 release, 5399 objects, 103 s, no Python, byte-identical warm PE SHA256 ebc1f6e4dfbb84a721a51f8c5702949ea440f2f0cc10e039a02d95e2d14de6c4. Wine --play independent test save unchanged, 1692 frames, four scenes, exit 0. Audio disabled. Not physical Windows.

### Shared tutorial records

- lesson-files: review-lessons loads 18 paths from overlay 10 pointers, language markers and letter table. Compare Linux and Wine to independently indexed NitroFS, 2508 records including returned lengths and 465876 payload bytes per target. All writes checked with adjacent sentinels. Both text and name have a zero index at row 0 in all languages, the name table starts cleared. Japanese name 75 has length four. Local eight-byte index staging keeps returned data and avoids overwriting caller padding or short buffers. No guarantee for malformed resources or the unused bytes of the old scratch area.

### Shared read-only NitroFS handles

- fs-prefix: tests/title.mk review-file_ranges, direct Linux and Wine. Pair all 5152 independent FNT paths with FAT extents. Before, 206080/618240 seeks per target returned failure instead of clamping. Compare with the original C for three positions, five origins (two invalid), eight signed offsets per file. After, zero differences. Widen the sum to avoid overflow. No overflow cases in this domain.
- Restore the initialized handle prefix including idle command 14 and preserved reserved word. Keep zero bounds for safety after failed opens. Match the successful close fields for synchronous ROM handles, preserving unrelated bits, ranges and surrounding storage. Previously all 5152 prefix and close checks failed per target, now zero. Open flags corrected, but keep FS_OpenFile open for archive identity and asynchronous command semantics. No SDK queue or I/O timing claim.
- review-lessons, review-texts, both pc-check suites, 1586 resolver observations, activation and asset checks passed. Continue and tournament traces unchanged from p2142 and p2143, 1193/1195 and 6188/8057 exact screen pairs, 1850/1880 combat states.

### Shared card rows, save nibbles and borrowed text

- catalog-rows: tests/title.mk review-card_rows generates a private expectation file from the EUR ARM9 table and NitroFS. Linux and Wine compare all 65536 keys against the first 98 limit pairs, 3040 IDs through the independent map (all 1460 property rows), rarity bits 20..22 and pack 23..27. 48640 writes per target check both save nibbles at 02105bc0 minus 02104f4c, all 16 legal values, varied siblings, and the rest of the save after each ID. 2920 eight-byte genre reads check both live and pinned paths with surrounding words.
- 17520 localized records (1811164 bytes) including every description, Japanese reading and ordinary name across six languages. Before, all 1460 Japanese readings used a private address. Restore the actual shared scratch owner, including residual index bytes after short reads, retain bounds. 28914 game accesses include six complete index and text loads with deliberately different unused language argument, every resident pointer and all entries with two offsets in streaming mode, including the second offset retained after a four-byte string. No claim for malformed or missing language files. Both pc-check suites passed.

### Related cards and bounded list operations

- related-rows: review-related compares 35 predicate pointers in order to EUR 020be794, and 51100 outcomes per target to ID sets from the original C (synonym classes, switches, positive LV families and unions). Expand the 412 ROM pairs in order independently. Check raw results, existence queries, sorted distinct IDs and filled page records, 5836 lists per target for empty, odd, even and complete ownership. All 1459 nonzero card IDs covered. Peak 44 raw and 42 distinct. Removing obtained marks only removes entries, so the 1520 and 64 guards cannot truncate this EUR corpus. No predicate 35 in the table.
- Array_FindSorted directly against EUR C including shared word 10. Widths 1..16, run lengths 1..8, sizes 1..64, keys before/inside/after. Duplicate removal checks first payload retained and neighbor sentinel, also size zero. Original 02094688 copies adjacent nonoverlapping entries. Both targets checked all 1460 prices and password entries against EUR data including zero and first-match behavior, negative lookup and allocation balance. activation-eur res2152 checked every genre bit across 3040 IDs, 194560 outcomes per target.
- d89090d4a release, 104 seconds, 5399 objects, cold and warm PE identical SHA256 02a777634c55f4c8b6c65666bf3a9b7161d95060c086e782b78afc46d5a393c6. No Python in release build. Wine --play 1692 frames, four scenes, exit 0, audio disabled, test save and log unchanged.

### Shared LCD input boundary

- lcd-input: review-lcd uses the actual linked aliases gKeys at gSharedState+0xb00 and key data at +0xb50. Check neighboring bytes, every fast-repeat byte pair and 262144 ticks including wrap, simultaneous changes and held inputs against the EUR post-read equations with two active-low masks. Open lid only.
- Sample all 49152 valid LCD positions. Change the pending source between request and wait to verify capture at request time. Compare 147456 production samples, phase history and getters with the original Touch_Update compiled separately using an independent successful sample and identity calibration. Coordinates arrive calibrated. Only successful single requests in the native foreground contract are covered. No raw ADC calibration, wireless FIFO, hardware interrupts, error callbacks or latency claimed.

### Typed duel relays

- Offline --relays within --batch. Require unique symbols and exports, wrapper declaration visibility, the exact included provider and all three unchanged slot arguments, or unchanged check provider with demonstrably unused context. Require the caller's own EUR load or call relocation to the provider, plus registration when the slot callback escapes. review_relay_controls.py rejects 14 malformed or ambiguous contracts. The first experiment also proposed a relay where the prototype was unavailable and overlapped the R0 proof. Rejecting that class restored all previous matches.
- 170 wrappers available for analysis. 61 previous batch pairs retained and seven new relay callers identical on ELF and COFF including archive checks. 15.8 s + 4.027 s. 276 machine matches cumulatively. Does not prove every effect. Since 43bd635aa, 35 additional decisions in about 21 minutes including controls, two clean builds and replays (about 1.65/min). 56 restored, 921 justified, 650 open.

### Shared graphics block and transfer contracts

- bg-blocks: review-backgrounds derives block offsets via independent NitroFS and LZ10 readers, excluding the WiFi folder. Both direct archives matched all 1666 palettes, 747 maps including two four-byte formats and the following tile offsets. Entry size zero on 919 missing blocks. Keep the intentional NULL guard instead of constructing a pointer near zero from a failed lookup. String_Find over all nonempty substrings of the same paths, negative and high-bit patterns, and the original end-of-string result for an empty pattern. String_GetLength and strlen both stop at the first zero on this bounded corpus.
- review-video checks Layer_GetTiles through 10752 character-base configurations per target against the EUR mode tables, both OBJ stores and invalid selectors. Check 2056 aligned fills on four channels with adjacent sentinels. Synchronous completion is justified for the callback-free asynchronous use from G3X_InitTable, paired with a blocking transfer before reads. No IRQ callbacks, arbitrary DMA sizes or timing equivalence claimed.

### Overlay 2 sprite descriptors (126c7ca6c)

- field-uploads: eight routines share the file group 4, layer 9, tile +0xc,
  signed palette +0x10 and extended flag 0x10 at +0x14 contract. Reviewed
  the EUR assignments, init/run/release sequence and both -1 sentinels.
  The PC passes the native file pointer and retains descriptor defaults.
  The format at 022cc364 contains no conversion. Button labels and palettes
  are read independently via EUR 022ca4d0 and 022ca4c8, text from 020b4728.
- 022a5d28 resets +578/+580, +5b4/+5b8/+5c0 and +5e4/+5e8, preserves bit 15
  and sets cursor bits 0..14 to side | 22. Piles start at +280 stride 44,
  hands at +3e0 stride 204. 022a7e00 takes the +5a0 subobject directly,
  preserving the ten u16 entries and adjacent words. Flag, count maximum,
  card lookup, duplicate return and clear-bit operations match the source.
- From native run PYTHONPATH=. python3 -B tests/review_field_uploads.py
  ROM OUT/field.bin and set GX_FIELD_UPLOADS=field.bin when running both
  resource-eur binaries in OUT. res2174 passed 10 snapshots of 29 transfers
  per target including untouched engine and adjacent bytes, English icon,
  both selection branches, both markers, both side initializations in the
  existing field suite and 1586 resolver checks. This checks EUR inputs and
  writes, not DS scanout or every possible marker sequence.

### Placement, activation, recent cards and outcome

- board-steps: review-messages now compares 18 compiled original handlers
  with native code. message2179 passed 1854464 steps per target including
  37472 sound effects and 225088 effect requests. The five-card history
  uses all five insertion indices, both variants and flag bit 15. The
  outcome timer runs through 321 for values 0..3, including fade, music,
  effect 76, and the shared HUD callback (already checked separately).
  The EUR caller reads 022d016c+dc, PC uses 022cf16c+10dc. A first
  same-unit witness failed because GCC compared the previous value before
  storing to the other extern symbol, despite identical link addresses.
  The independent reader now lives in a separate unit like the EUR caller.
  This does not establish safety for arbitrary same-unit aliases.
- Placement and activation compare waits, return, paths and close state
  starting at step 1. Step 0 uses real script allocation in resource-eur
  and expectations from the EUR branches instead of a mocked allocation.
  The two native entry wrappers pass Sound_PlayEffect unchanged. res2180
  passed 164 initializations on Linux and Wine, both player rows, both
  flag values, five frame classes times 32 slot codes, object count,
  signed coordinates, effect flags, path strings and actual release.
  Both targets also passed the 29 uploads, decks and 1586 resolver checks.
  This verifies requests, not audio output or DS rendering.

### Shared member views

- review-member_views checks offset and width on both targets and runs 40
  refusal controls. The 021afb64 setter writes an index at +8. EUR
  Ov002_GetChosenListCard indexes the 256-word array at 022cdc88 with
  that word, also used by 02293418. All positions, including adjacent
  control fields, matched. Trigger side is bit 0 of +2 for all 65536
  values. 02291810 ignores the second native AI table argument.
- The menu point and button coordinates, field phase, HUD guards, script
  pointer and message ID use typed members. EUR 022b53c4 passes the first
  word to Script_FindObject, so 022b52c4 must clear the full pointer.
  The two leading message pointers shift +c5c by eight bytes. 3040 writes
  preserve all other message bytes.
- obj2184 retained 68 prior pairs and added eight, all matching the archive
  (284 equal, 101 unequal among 385 pairs compiled). 16.7 seconds plus
  3.978 for reporting, about 23 new matches per minute excluding review,
  rule development and runtime tests. The adapter checks reviewed source
  digests, typed parameters and unique substitutions. A digest only guards
  against changes, it does not demonstrate equivalence by itself.

### Editor text ABI and packed glyphs

- editor-tiles: the EUR text copy spans 13 words. Its last three words
  are pointers at 40, 44 and 48. The PC assignment preserves these at
  40, 48 and 56. The one-byte transfer from a stack local at 02094688
  preserves adjacent bytes for odd and even destinations. The PC store
  is appropriate in RAM. The overlay 6 call at 021b9df8 leaves r2 intact
  for OS_SPrintf with %d at 021cbf24, requiring the explicit PC argument.
- review-editor_glyphs checked all three pointers, 65538 signed decimal
  strings with trailing canaries and 62464 draws per target. The test
  decodes all 61 tiles of the five EUR banks independently, at 64 offsets
  and 16 colours, comparing the entire nonzero destination. This does
  not check subsequent compositing or deck name entry.

### Shared sprite sets, engine mapping and cell submission

- sprite-sets: EUR SpriteSet_Load calls NNS_G2dLoadImage1DMapping. ARM
  0207f628 loads the NCGR mapping at +8, 0207f644 and 0207f660 select
  the two DISPCNT registers and apply mask ffcfffef. The common PC
  loader previously used raw object writes. Reuse pc_load_obj_image
  for this path only. Script GX_LoadOBJ calls still retain their mapping.
  The available one-sequence calls supply paired NCER/NANR, optional
  tiles and positive palette sizes for uploaded colours. This evidence
  excludes arbitrary missing files, unused proxies and unsupported sizes.
- review-tracks with intentionally different previous register bits,
  43 single banks, both engines, ordinary and extended palettes. 172/172
  incorrect on Linux and Wine before, zero after. Tile and palette
  destinations and neighbours intact. 16 additional palette choices
  exercise screen, single, image and animation flags and bank restore.
- 4198 raw EUR frames, four translated, 41980 public draws and 41390
  script draws per target. Raw NCER/NANR offsets and six-byte parts
  independently checked against the pending lists including ordering,
  clipping before translation at -64/-63/191/192, negative fractional
  coordinates, priority, 32/128 mappings, blend, palette and last node.
  140658 emitted and 97392 rejected parts. A first sparse test assumed
  slot 23 visible. It is empty on entry. Slots 0 and 22 exercise mask
  composition, a null slot and a shorter declared count. Non-affine,
  available pool only. No EUR return assumed when all parts are clipped.
- stage2187 full review and collection/progress passed before the fix.
  res2191 rechecked resources, decks, scripts, 1586 resolver checks.
  p2191/2192 both hosts replayed Continue and the final tournament.
  Host logs and entire RGB streams unchanged against p2152/2153. DS pairs
  remain 1193/1195 and 6188/8057. Combat states 1850/1880, first gap
  6972. Register correctness does not demonstrate a visible improvement
  on scenes that already selected the expected mapping.

### Single script objects and Windows release

- single-image: EUR 0202928c preserves header and engine, enables the OBJ
  plane and sets target layer, flags and signed destinations. The request
  keeps these fields, pc_upload_request recreates GraphicsLoad_Init
  defaults at consumption. 02029624 uses the name at the start of the
  active union and allows 31 characters plus terminator. The callback
  clears bit 6. tracks2198 passed 128 single-image inputs, 48 queued,
  128 flag masks and 1536 raw OAM triples per target. Dimensions checked
  against all 24 words at 020c68f8. Limited to valid names, queue space,
  frames 0..3, two depths, 12 shapes, both engines, both blends and
  four priorities. Animated resource reload remains separate.
- clean2195 at 00d43e821 compiled 5399 objects in 109 seconds from the
  index with empty caches, no Python. Warm and cold release PE SHA256
  923a45695be837fea61dbb9f180a6b3e21975a9a9ed5115c6dc65d9a908ae98e.
  p2196 launched --play through the regular Wine window, 1692 frames,
  four scenes, exit 0. Output save and trace matched the previous run.
  No physical Windows test. Local build/solo refreshed after comparison,
  previous executable retained in the private run directory.

### Shared voice controls

- voice-commands: review-voices uses unchanged EUR GetStatus, GetCurrentMusic
  and SetPitch bodies with typed test providers. Native calls use the game
  archive on both targets. A synthetic metadata table allocates four music
  and 24 effect slots via the public APIs. No samples or output device.
  3670016 status outcomes (every flag word and both mode branches), 10752
  pitch requests (all key types, deferred flags, relative and absolute,
  immediate and animated), 262144 current IDs, inactive and absent cases.
- Checked selectors against EUR Sound_FadeOut, 020364c4, Sound_FindEntry,
  02037dc0 and 02037d28. For 768 group requests per command, explicit
  membership tables check class 2 handling, different mode 5 attribute
  masks, inactive slots and deferred gain. 28 overlapping alias scenarios
  distinguish fade-all from gain-first. These are source-derived expectations,
  not ARM execution. Numeric and packed IDs only. No raw pointer handles.
  Playback, allocation policy, interpolation and device gain remain outside
  this proof. Sound_PlayEffect and Sound_PlayMusic remain open.

### Duel records and move requests

- obj2202 (--batch), 76 previous pairs retained, 10 new ELF/COFF matches in
  15.8 s plus 4.2 s for archive comparison (30 new matches/minute of machine
  time). 294 cumulative. The 13 candidates require the exact EUR unit, named
  parameter types and occurrence counts. 52 negative controls. AI side and
  gear slot use unsigned extraction of the ARM bits at +2. Copy number fits
  0..511. The move filter gets a pointer without narrowing. Stat words 5/6
  are at 20/24 of 44. Slot id is low 13 bits at +0x30.
- node-rows: review-member_views checks 65536 packed values, both players,
  slot stride 20 and chain heads at +0x3a, independent EUR byte walk over
  256 starts at +0x14e4, kind nibble 0..5 and next at +6. Signed reference
  comparison would trigger Werror, so the byte walk compares as int.
  Three requests still have different objects. Compare calls instead,
  compiling both sources against recording providers. 37748736 pairs per
  target across both sides, 12 slots, two orientations, all u16 values,
  four reply masks. Compare call count, first six bytes, mask, action,
  flags and result. The filter only delegates to CanMoveSlotByEffect,
  which passes zero as the last argument to 021c2084. Its branch to
  021b59b0 reading longer records is unreachable here. This does not
  license short records for other callers or prove all movement outcomes.

### Shared script display and resource lifetime

- visual-script: review-script-pools compares EUR register masks and the
  entire 8192-byte IO image on both builds. 10240 plane combinations,
  655360 priority writes and 163840 scroll checks cover two engines and
  inactive/invalid layers. 256 background requests include empty names
  (022b74 refuses them but 027e44 still sets busy), both destinations
  disabled, callbacks and bounded names through 31 bytes. 768 teardown
  cases cover motion release or absent handles, flags, palette ownership,
  sparse 24-animation and two-file arrays and live bytes.
- The literal 029f74 C is the common color oracle for BG and sprites.
  Both routines use two integer divisions per channel and mirror phase
  around duration/2. Compare 34320 updates, normal and extended palettes
  on both engines, slots 0..3, durations 6/7 and amounts -16..16, checking
  counter wrap, bank bytes outside the transfer and live allocation size.
  CPU writes are synchronous. Hardware cache timing and invalid durations
  are outside this result. review-backgrounds exercises start, immediate
  white, queue cancellation and repeated stop for all 747 BGDT files,
  including eleven full-width sheets with short palettes and data
  following them. 0278dc remains open for nonzero map origins.

### Queued BG map origin

- bg-origin: 020278dc kept x/y outside the target sent to LoadQueue_Run.
  Store the two seven-bit fields on its native target. A queued BG uses
  GraphicsLoad_Init's 32x32 dimensions. 0201ddac returns zero for that
  shape. LoadBackground subtracts 32 once on each high axis. WriteMap
  bypasses both coordinates for width 32, otherwise copies rows with
  pitch 32. Keep software destinations and general rectangles separate.
- review-backgrounds exercises staging and consumption through the queue
  on both engines. Chosen origins (3,5) and (35,37), 706 EUR resources
  fitting the test banks and two-byte cells. Narrow mismatches 382/382
  to 0/382 on Linux and Wine, full 0/1030 unchanged, checking the first
  8192 map bytes including untouched neighbors. Script pools add 65536
  initializations across eight layers, four palette bank profiles, all
  four flag bits, signed positions, preserved cursor and destination.
- stage2217 passed, including progress and collection. res2216 covered
  144 deck rows and 1586 activation/registration calls per target.
  p2214/2215 traces and RGB unchanged from p2191/2192. Independent DS
  captures still match 1193/1195 and 6188/8057 pairs, combat 1850/1880
  with first mismatch 6972. No visual improvement claimed in those runs.

### Script draw providers and verified queued-map release

- script-draw: both builds passed review-script-pools and review-tracks.
  262144 directions/colors use EUR ARM9 020be72c indices (0,1,2,3),
  signed shifts and 10-bit components. Compare all four retained pairs
  and final register words. 110246 screen draws check both engines,
  4 windows and invalid selectors, signed edge coordinates, inactive
  calls, 33 legal brightness values and all 4096 plane pairs. Excludes
  out-of-range coefficients and hardware FIFO timing. 512 sprite masks
  check the wait/busy gate independently of palette advance. 41390 real
  animation draws also pass through 029204 with unchanged OAM checks.
- clean2219 at 60a711a87 built 5399 objects in 101 s from a clean index
  with empty caches, zero Python commands. Warm PE byte-identical.
  SHA256 d8f1f5397261637c4507270b94b62631161bc22117fe6c8af6d57f5f57984a25.
  Wine --play p2220 exited 0 after 1692 frames, four scenes, identical
  trace and private save, audio disabled. Physical Windows untested.

### Island overlay records and picture lookup

- map-rows: review-map_rows reads independent EUR overlay 11 data and
  resolves the six paths at 021d38e8 with NitroFS case folding. Both
  builds match all six files, tile and map offsets and entry widths.
  Replacement releases the previous file. Clearing dangling views after
  release is intentional, including null and repeat cleanup. All ten
  people checked in permuted order with whole-pool comparisons. EUR BSS
  021d4660 has aliases at +4, +16, +20. Host stride includes two native
  callbacks. Areas start at 021d334a, exactly 114 bytes past 021d32d8.
  Compare 2580 searches including absent values, all 13 place slots and
  their touched-place pictures, retaining the colour vs number distinction.
- Restored the byte preceding each picture row, including centre spot
  zero at 021d3187 (high byte of relocation 021d3184 to 021d3a80).
  Read only serialized overlay bytes. 1045039 samples matched before
  with centre zeros excluded due to the abort. All 1122432 now match
  the EUR lookup for the hit colour, including 77393 centre zeros.
  This does not establish that these coordinates are walkable. pc-check
  passed on both targets. p2226 and p2227 match previous event logs,
  still 1193/1195 and 6188/8057 exact screen pairs and 1850/1880 combat
  states against the independent DS captures.

### EUR trigonometric table across four consumers

- rotation-table: review-rotations compares all 4096 signed pairs to
  ARM9 at 020bef80 on Linux and Win64. The three object axes use u16
  angles from NodePose. Compare 196608 full matrices with neighboring
  sentinels. 65536 sprite matrices use unequal positive Q12 scales and
  independent reciprocal and rounding, with review-fx passing 5824
  vectors per target. The two script operations mask to eight low
  input bits before indexing in steps of 16. Compare 262144 writes for
  both destinations across every signed halfword. Other operations
  unchanged. Camera table alias 020bf280 starts at pair 192. Check
  pair 215 against the dump and compare all bytes with the original C
  in 16 default or selected camera initializations, idle timer.
- clean2230 at ebba397e5 compiled 5399 objects in 103 seconds, empty
  caches, no Python. Warm and clean PE SHA256
  2318f21c0da9eb4690d25b0437f785f0d7c1a10f9e331a0e6f43604d7d86fb12.
  p2231 under Wine --play matched p2220 across 1692 frames, four scenes,
  identical save, exit 0. Audio disabled. No physical Windows test.

### Native list owner at the target filter boundary

- filter-owner: EUR pointer at event +0x48c is a separate host binding.
  Four named callbacks in review-hand_rows use the actual registry,
  both players, nested owners and a packed-field sentinel. 021f8a14 and
  021f9624 take player 0/1 as int instead of u32. Side at +2 bit zero,
  attack limit +12, same owner passed without narrowing to the fitting
  slot provider. Compare wrapper outcomes against the original predicates
  using shared providers over 2918 rows, including wrong-side and zone
  rejections, 142 discard accepts and 128 fitting results. Armed Dragon
  requires table mode 3 per 02257464. The initial mode-zero fixture
  produced no positive cases and was rejected.
- 022476e8 and 022477a0 only change how they obtain the owner, preserving
  the ritual index and offer count at +8 and +10. Verify all 28 EUR records
  at 022cacc0 for both sides, absence then presence of material, remaining
  levels, first offer and exclusion across ring wrap. Both builds passed
  review-bindings too. This covers the filter contracts, leaving the full
  ritual sequence 02247b6c and its final slot transfer open.

### Solo reward storage and amounts

- bonus: review-bonus compiles three EUR bodies alongside the production archive. 021064a8 minus 02104f4c gives save byte 155c. Across 256 patterns each byte takes every value. Both Linux and Wine match 33280 reads and 33024 writes including adjacent save bytes, with the PC limit at 128 retained outside the valid write domain.
- 1101600 amount comparisons on each target cover levels 0 through 99, three results, four modes, 17 partner IDs, three ranks, card present or absent and nine kinds including default delegation. The first fixture lacked DR01 and divided by zero. Require a loaded table and positive supplier samples. Compare kind 116 at lengths zero and one with the original one-element declaration, then check 24832 prefixes through 96 independently via the EUR bit predicate including continuation rows. Solo only. No claim for payout sequencing, individual default providers or link play.

### Five animation commands and preservation of track position bits

- mode-bits: review-modes compiles all five EUR controls unchanged in the reference harness. Independent host graphs hold three channels and a sentinel, five animation values, thirteen tile cells including zero heights, and two track formats with 1/3/5 keys and repeated timestamps. Compare complete packed entries for 256 initial patterns, nine modes, three loop selections and 19 values, plus null and absent inputs.
- Linux and Wine each found 0/0/0/27930/27930 differences in 131328 cases per function. Rewind and seek assigned a whole TrackValue, losing bits 30 and 31. Write only index, previous and tick as in both EUR bodies. Now all five match. No inference that the reserved bits are visible. Both targets also pass review-track_memory, review-tracks and review-rotations, including 19200 track frames and 41390 script draws.

### Six shared duel panel transfers

- panels: review-panels uses the EUR overlay addresses independently of the production DR01 paths. On both Linux and Wine 3762 filter draws match the complete sub BG bank and ordinary palette for rows 0 through 18, one-hot and complementary masks, all and none. Three sheet pairs use distinct strides of 92/36/24. Another 4279 layouts match sub BG and OBJ banks, ordinary and sub BG extended palettes, and the menu including software row padding. Cover ritual, results, negative mode, generic frame heights through 32, all seven-bit phase selections and every in-bounds tab row/count pair. Reference reads raw BGDT and OBJD payloads via the shared file service. This checks uploads and layout, not the final composite. review-providers passes including 1280 menu rows.

### Release after the track fix

- clean2245 at 17f995729 compiled 5399 objects from the index with fresh caches in 112 seconds. No Python in build log. Identical clean and warm release SHA256 6d1c9beadb42c857dbce4988329d7275d4073de3e938fb410068c1d8a94d65fd. Wine --play p2246 traversed four scenes over 1692 frames with unchanged log and disposable save, audio disabled. Windows hardware untested.
- p2243/2244 reloaded the two private saves on Linux and Wine. Host captures and traces identical to p2226/2227. Independent EUR pairs remain 1193/1195 and 6188/8057. Combat states 1850/1880 with first divergence 6972.

### Player rows and callback bounds

- pile-counters: review-counters writes the EUR bytes of both 0x868 rows through four side arguments. Linux and Wine each match 648 deck counts including alternate IDs against the EUR name predicate, 49284 callback orders and bounds including growth and shrink on first visit, and 227328 grave counts across all 512 packed owner/index pairs and lengths 0 to 110. A kind 6 node must be skipped before a kind 5 match. Test distinct IDs, used flags and high bits.
- The five-slot predicate matches callback IDs, order and counts on 2097152 scans covering every active halfword and combinations of flag bits 1/2/6. Flags suppress the low bit only. Slot ID transforms for special cards remain the supplier's responsibility. review-hand_rows and review-member_views also pass.

### Game Over and quiz NCGR upload contract

- over-cells: the EUR calls NNS_G2dLoadImage1DMapping, which applies the resource mapping before the transfer. Reuse pc_load_obj_image for both overlays. Game Over starts at 128 bytes but its NCGR requires 32. The quiz requires 128, usually already selected. Reclassify its prior animation proof as restored after detecting the stale register under a changed initial mode. Do not change plain GX_LoadOBJ script transfers.
- review-over on Linux and Wine went from 16 wrong modes to zero. The first test harness used the DS register macro, then lacked sound metadata and later tried to free a borrowed cache entry. Use display_regs.h, owned metadata and no audio output. Check overlay 22 addresses, widths and messages, independently indexed NCER parts, 324 capacity checks, 55320 published sprite attributes with affine matrices, 7680 animation ticks and 18 releases covering interrupted, held B and timeout in all languages. Native pools require explicit teardown. Both groups combined return to the same live size. No allocator proxy is read by the native cell path. review-blank and review-tracks still pass.
- On the unassisted Titan route, same EUR input stream and save as p1464. All 949 Game Over samples match both screens on both targets (944 distinct counters, 942 sampled once). Single counter pairs improve from 156/942 in p2254 to 942/942 in p2258, eliminating 2217406 upper pixels. Lower unchanged. Logs identical across the change. Transition to title still two ticks later, chapter 13/4 resumed at 23329 with unchanged saves. tests/story_losses.py --titan --pixels --verify checks both private captures. No claim for surrounding scene parity.
- Replayed both day 15 routes against cached independent DS samples. p2259 answered 5411/5436 pairs, p2260 timeout 11303/11324, both unchanged.

### Shared image loader on title and list screens

- title-images: review-over now checks 53 NCGR mappings and uploads on both targets. All three original title call sites use the sub engine at offsets zero. Check all 36 version/language/set combinations against overlay 18's 48 references including the initial slash normalized by File_Load. Verify the 512 palette bytes against TTLP. Overlay 10 and 15 use base 021b2280, unlike 18 at 021aa4a0. Check each table independently, then exercise their common list bank and release. This is coverage of the shared graphics transfer only.
- 76308a02d clean2264 compiled 5399 objects from the index in 103 seconds with empty Zig caches, no Python. Warm and clean PE SHA256 f615526354c319bd72cb3338f4b70718d2a94f4bc5258a22920aa11ef7ff284a. p2265 --play under Wine completed four scenes in 1692 frames, unchanged window trace and test save. Updated the private local executable after comparison. No sound device or physical Windows test.

### Bounded duel records

- duel-bounds: review-bounds compiles EUR input and free-node functions, marking the ignored formal only. Compare all bytes of 5022 successive deal states covering 0–80 main and 0–30 extra cards at both 264-byte offsets. The actual extra array starts at 202. On Linux and Wine all 3825 first-free combinations match, testing nonzero kinds 1–15 and indices 1–255, followed by actual record or slot insertion. Retain the exhausted-pool guard outside this domain.
- The list contract reserves the last of 256 words for a miss at count 255. Check both table offsets, 66048 hits, duplicate tags and misses, 44 multiple-choice replies, and review-copies. This proves lookup on valid input, not every consumer declaration or every branch of 0226d00c.
- review_deal.inc compares 324 solo 021ae89c initializations with its EUR body and actual shuffle and queues for controllers 0/1 only. Leave it open. An attempt to add controller 3 was denied before execution due to the command transport restriction. No retry. test-shuffle still exits nonzero on the earlier natural 43592 fixture (RNG and both decks). Its isolated 43557 control matches on both targets. No runtime counter change.

### Scene reset timing

- EUR Scene_Run proceeds to Scene_StartNext in the same call after resetting cases 36 and 38. Preserve the two cold-start ticks only on cold boot. This affects the dispatcher outside the tracked 1627.
- p2274 natural Titan, same inputs as p1464. Both targets match all 949 Game Over pairs and all 489 subsequent logo pairs including repeated DS ticks, mode 1 at 21038, mode 2 at 21525 (was 21527), resume at 23329 with no save change. No claim for title pixels or the earlier handoff at 19069 vs 19091.
- p2275 isolated save, retry and cancel backups match across targets, successful save reads across targets. p2277 final 45500 ticks from generation 127, same input and four accelerated outcomes in the campaign test only. Linux and Wine agree, credits to 38 at 33911, logos at 34095, title at 34582, Continue at 34840, 45/1 with 193376 DP. Backup byte-identical to p1793. Independent DS ending timing still open.

### Resolver pointer contracts and refreshed unit proofs

- Family census at 532 open (families2280) assigns 145 to duel state, 45 sprite banks, 42 video transfers, 41 allocator, 36 scene/save, 223 other. Primary tags are for ordering only.
- review_resolver_views pins eight EUR files and typed parameters. Keep the 0x868 player stride and 12-byte hand count offset, 0x120 hand base with 4-byte cards, direct grave element pointer and deck offset 0x260. review-reuse, review-hand_rows and review-counters passed both targets. Clay Charge retains the damage call. Major Riot indices compare against unsigned counts and cover only the bounded field and hand. Vanity's Call visits zero before stopping, suppressing the dead pointer before the array. Instant Fusion selects bit 14 over all 65536 words. Only the unused forwarded argument ends at the original single-parameter 0223bdb8, pinned through 0223be40. This says nothing about the remaining changes inside that callee.
- obj2281 gave four identical pairs. Explicit hand addressing, unsigned bit extraction and a positive loop bound after checking the algebra yielded seven in obj2285. Conscription still differed on both. Restore the original side read at the deck transfer after the guard calls, retaining a native pointer. No claim that a real guard changed the side. res2287 actual transfer test for 0x192f on both sides, 1586 activation/resource trace records per target, 608 resolver identities, all four logs unchanged from res2216.
- The old quiz translation unit failed production comparison after the image mapping fix. obj2283 --refresh-original Ov020_UpdateCursor repeated the full comparison successfully. Only a later equal pair with the identical proof key supersedes an old pair, and current production must still match. obj2288 --batch retained 86 and added eight, 18.239 s plus 4.352 s for cumulative checks with obj2202, obj2283 and obj2288 after the first 23 directories. 21.2 new matches/minute for the automated portion. 32 rejection controls and object mutation tests passed. 302 machine proofs, 524 open. This proves body adaptations in the native context, not complete card behavior.

### Position records and caller

- review-positions runs the original C calculation and C++ two-card caller alongside their native providers. Compare all 16 signed XYZ triples to EUR overlay bytes and require the fallback address to equal row 11. The offset array, two cards and two vectors follow the two widened pointers. Vary viewer, hand counts, scroll, selection, spacing flags and stack heights across 36864 direct position calls including -1 and 16. All 65536 packed values in both card positions via an odd permutation, whole owner compared after remapping only the four written fields. Linux and Wine passed. These checks cover message memory and positioning, not downstream geometry.
- clean2290 from 38c722b8c with empty caches, 5399 objects, 104 seconds, no production Python, identical warm build SHA256 7bfd324f9730c3985d5947269a6751a3b5a5acc03d829cd4ac2aaf30d9a500c7. Wine p2291 --play four scenes, 1692 frames, exit zero, same log and backup, sound disabled. Local previous executable retained.

### Life HUD input, draw and transfers

- hud-state: review-hud verifies the EUR 022b303c literal at +0x15c and LDRH at +0x10 against the local overlay. It reads gKeys+0x52, the held word, not +0x54. Through duel_keys_update over five samples for each supported mask, 16255/40960 latches differed before, zero after on both targets. No change to key sampling. A first cross-link used the host library by mistake and was discarded before the successful Win64 baseline.
- Six checked-in reference bodies verified against EUR by review_hud_sources.py, with host addresses, typed parameter carriers, matrix storage and one unused local removed. No production conversion. Compare 64 visibility paths, 17426 state transitions, 36 timed portrait changes, 74016 life changes, 74016 turn displays and 1028 result countdowns per target. Include repeated and held keys, DR01, life deltas through zero, both orientations, all six modes, sprite bytes including affine slots, blending, palette and RNG state. Draw comparison restricted to the original five-digit magnitude domain. Same platform primitives on the two paths.
- review_hud_images.py uses overlay pointers and direct NitroFS extraction for 1278 independent main/sub OBJ and palette checks per target. 1200 portraits including 204 fallback cases, 12 phase pairs, 36 localized result grids, 30 ten-entry solo sheet loads with marker variants. Preserve the larger native path buffers. No wireless variant tested or inferred.
- res2298 Linux and Wine game units, 144 deck checks, 1586 resolver records and LCD regression passed. p2299/2300 production replays same logs and images as p2243/2244. Continue 1193/1195, tournament 6188/8057 against DS. Combat state still 1850/1880, first gap 6972. No visual improvement claimed from the key correction.

### Island grid and route owners

- walk-fields: review-grid verifies the source changes across all three grid, route and sort units. The grid retains the four meaningful bits, with no reliance on indeterminate padding. Read the five walk sheet paths from overlay 11 and 5120 BGDT entries, test growth to 8192 and 81920 blocking queries. Finder allocation alignment, 512 buckets, signed packed X/Y at all 65536 values, map alias, unreachable then reachable path and cleanup pass Linux and Wine.
- All 25 from/to pairs checked against the signed EUR route table including 28 reversed sections and 148 points. Stop before indexing -1. The omitted person callback is a single BX LR at 021d12bc, checked in the ROM. 11264 occupancy/order cases, including ties with uniqueness checks. BG3 registers compared for 11264 scroll/scale combinations from the five EUR pivots, including all 256 highlight bytes at identity where the pivot cancels. Invalid nonidentity pivots remain rejected.
- ad93bc6c7 clean2305: 5399 objects, cold 104 s, identical warm SHA256 0a149db4f3ced04a36a4d733f239ebc470114dcc0713cfa54917af520ec292ea. Replaced only local build/solo executable after p2306 Wine --play checked 1692 frames, four scenes, exit 0 and unmodified backup. Previous binary retained. No physical Windows or sound check. 302 machine proofs rechecked against both current archives.

### Sprite, text and portrait destinations

- tile-addresses: review-tile-rows checks eight complete source deltas. Only resolve the three path tables, widen tile destinations, use either engine's OBJ storage and preserve the original layer and offset arithmetic. Read all 36 icon names from the EUR pointer tables, compare every row at three sub BG bases against the file's raw palette and BGDT tiles, then clear. Include Ritual at the overlapping attribute-table base. All 432 cases passed on Linux and Wine.
- 393216 label byte addresses, 35056 full sub BG clears with defaults and every legal aligned nonzero offset in each bank, 84 dialogue layouts covering name, named/centred, waits and immediate text, null and non-null. The initial label test used indices instead of engine IDs 1/2, corrected in test only.
- Ov000_SendPortraitColours sends the same data as SpriteFile_SendPalette cases 1/2, where the output proxy is local and never read. Explicitly initialize both extended banks as required by the SDK (missing in the first test). Compare every 32-byte-aligned offset for 32/64/128/256/512-byte payloads, ordinary and extended, both engines, all untouched palette bytes and freed file state, 2616 updates plus idle callbacks. No inference about uninitialized hardware or malformed inputs.

### Open nodes and path capacity

- route-list: review-grid adds the C sort from the EUR header. Verify its source after widening address subtraction and discarding the unused comparator field. Pad the reference array so the original preincrements can form their sentinel addresses. Compare every sorted list element after 10624 insertions across 72 passes including ties, ascending, descending and full 1024-tile sets. Pop exactly once per nonempty element, compare order and counts and observe the empty condition. The sole original caller checks nonempty before dereference. Preserve the native empty-list abort outside that contract.
- Verify 90 same, shrinking and increasing reservations through Ov000_InitPath. Count and tangent validity reset, exact allocated sizes and final release checked. The DS function loses the previous pointer on equal and smaller reservations. Native releases that unreachable allocation. Tests passed on both targets.

### EUR letter records and list lifecycle

- mail-rows: review-mail-rows checks the six private NitroFS indices, subjects and text (732 rows, 432 populated). Subject pointers are compared for populated entries only. Empty slots have no usable string and return NULL. File reads use coherent host memory. The name copy uses the caller's zeroed destination, including the final terminator, and preserves Japanese pairs. 9,084 expansions, 480 scroll maxima for the 151-pixel list and 77,760 icon pairs per target. The two unused tree getters only read item fields.
- tree-test checks tile ownership, repeated close, redraw and the BG0 control read-modify-write (only color bit 7 changes). Linux and Wine both passed 2,316 message steps. Four reached the one-past row where EUR uses > and PC uses >=. Keep UpdateMessage open and retain the bound. No claim about identical raster output.

### Reply pointers and trigger masks

- obj2326 --batch retained 94 pairs and added two in 15.6 s before archive checks. Across the cumulative runs 304 of 402 dual compilations matched, with only these two changed rows. review_resolver_views now has 40 rejection controls. The source digests fix all branches and occurrence counts. In Human Wave Tactics only the free-zone branch carries a pointer via a dead int to the same void pointer argument. The local entry is not read again on this path. Return of the Doomed reads the phase at 0x1cf8, list result at 0x5a8, side five times and ID three times. review-layout on Linux and Wine checks all 65,536 packed side and flag words and the 4-byte reply stride. These comparisons cover the two callers in native context, not C declaration compatibility across providers or execution of the complete effects.

### Story sprite banks and overlay lifetime

- story-banks: review-portraits derives the eight formats and both suffixes from EUR overlay 0 at 021b5744 and 021b68c8/cc. Compare 2,352 paths after NitroFS slash/case normalization. Zero has no files. Both builds loaded all 384 distinct assets across 570 BustupSet combinations, checked both banks and tile bytes and verified that the 512-byte palette changed only on dispatch. The first isolated run lacked the sub OBJ extended palette bank. Added its normal setup to the fixture. The comparison covers the story caller with separate colours. FreePortrait remains open for pending cancellation before dispatch.
- The window and two menu loaders retain the EUR transfer arguments. Icon and cursor bank outputs overwritten by EUR are not draw inputs. Draws use the three separate arrays including buttons at 021c760c. Native SpriteSet_Free requires its bank and matching view array. story-test checks all six replacements against KNBA counts and ownership, stable live bytes, undrawn menu text release and repeated teardown.
- FreeMap clears VBlank before releasing transient search, highlight, sprite and script storage that would survive a host overlay change. All six languages reached the dorm at tick 278 on each target, with all six sprite file pairs released, live bytes back at baseline and an unrelated allocation intact. The same run matched 17 recorded EUR script/portrait updates. Tick 278 is a native regression value.

### Shared list parts for mail, tutorials and puzzles

- list-cells: the four overlay 10 bodies match overlay 15 after prefix normalization (one comment differs). All three native clients load DataRoom/parts and pass fresh sequence zero and its own bank. tree-test checks 424 button and bar bindings against all 53 eight-byte NCER entries, then animation speed, active state and defaults. Independently read the ten NANR frame durations and cell numbers. Compare 8,960 cursor updates at capacities 1..128 against the six-byte parts, including untouched padding, both directions, intermediate rounding and clipped counts. First expected-position calculation used remaining time instead of elapsed time. The corrected test passed on Linux and Wine. Touch and sound branches are unchanged, not exercised by these movement cases.

### Overlay 15 lifecycle and packed message flags

- mail-scene: put the scrollbar setup back in the graphics step after binding icons, and remove a duplicate button area assignment. Start previously published scroll state in 30/36 cases per target. After the change, zero. No change to the list height formula. review-mail-scene on Linux and Wine covers 6 languages × 0, 1, 9, 10, 72, 80 letters, 1,032 rows, unopened and already-opened flags, wrapped storage, fade state, and teardown back to baseline. PC frees its own sprite, font and list resources instead of losing them when the overlay ends.
- Read overlay tables at 021b5a8c, 021b5ac8, 021b5ae8 and 021b5ba0. Compare 128 palette entries, both sprite banks, OBJ bytes, palette, cursor, scroll cells and button bindings. UpdateMail matches the source after the owner/type substitutions, the two flag writes at +4 (all 65,536 values), and the reviewed tick helper. Two full cycles of each new-icon sequence checked against raw NANR durations and NCER records. obj2341 --refresh-mail revalidated nine adjacent object pairs. The cumulative report is unchanged.
- mail2340 vs ref858: read, save, cross-load, read again, identical EUR backup. Unshifted 326/339 pages, 312 upper, 203 lower and 203 pairs. Page gaps at 775–782, 866–867, 882–883 and 986. The EUR counter repeats at 755–759, 761–763 and 867–868. This identifies timing differences, not a proof of causation. No artificial waits. The pixel mismatch starts at 755. UpdateMessage and OpenMail remain open.

### Tutorial and puzzle entry, navigation and completion

- lesson-owners: review-lesson-scene checks the complete entry and exit bodies against source adaptations. The shared global bar is cleared on each entry. The allocator and unused control have no remaining consumers, proxy uploads use the shared list bank. Verify the two main tree pointers, both overlays' sprite paths, card table identity, language at offset zero, 12 scene lifetimes, 480 fade steps, twelve down/up trips and B exits, both sprite pools and three allocation groups. Puzzle initialization retains both counting calls and omits only the discarded local sum. The two Strlen contracts count bytes up to NUL. review-lessons rechecked 2,508 localized records.
- GCC with -fsanitize=shift -fsanitize-undefined-trap-on-error at -O0 stopped at id 31 inside both hasBit helpers, during InitTutorial and FinishPuzzles. The -O2 shift/bounds build stopped at the same callers. Use 1U for both masks. The instrumented combined -O2 host run now passes. All 46 completion patterns pass in Linux and Wine (all solved, then omit each of the 45 real leaves individually). Three difficulty groups plus the terminator fit four slots. Both ELF objects were byte identical to the pre-fix copies. Win64 loaded sections and relocations matched with CodeView differences outside them. No claim that these compilers misplayed puzzle 31.
- obj2359 --lesson-ui checks the six background paths and enums, overlay 10/15 provider pairs and descendants, cursor proof and register widths. Reject altered registers, unavailable providers and renamed roots. Four dual matches in 11.6 seconds before archive checks, cumulative 308/406. lessons2356 on both targets reproduced 6,700 tutorial, 6,700 cancel and 8,500 puzzle inputs with unchanged backups. ref874 matched 336/387 pages, 301 upper and 133 lower, 133 pairs. First screen gap 5752, page 5774. DS return 7452, PC 7410.

### Card image files and CPU decompression

Restored the original palette call and shared the file block contract with the deck and map readers. The image payload begins 20 bytes into IMGE. The original software decoder uses weights 3 and 4 for the final opaque mix. Keep that rounding even where hardware rendering differs.

On Linux and Win64 under Wine, review-card-images compared all 3,040 EUR IDs against raw NitroFS slices before and after the change. All 1,460 distinct rows have increasing offsets, fit the table and return their exact bytes with live allocation size back to baseline after release. These conditions justify the loader guards, private stream seek before allocation and coherent host memory in place of cache maintenance on valid files. A separate pixel decoder matched 23,920,640 output pixels per run across all four modes. This checks software output before compositing only. Background, panel and lesson scene tests passed and the 308 object proofs remained unchanged.

### Shared list graphics and frame dispatch

review-lesson-scene checks four complete bodies against EUR with 19 shared callees. It verifies identical typed descendants for direct calls, the separate background file tables and title selectors, and the three list-cells contracts for cursor sequence zero and NCER records. Both lessons select sequences 1,1,2,3,4,5 from the same parts bank as mail. The typed card owner replaces the puzzle first-word binding. The test requires the original call order and preserves both branch trees.

Linux and Win64 under Wine each ran 12 lesson lifecycles with 126 list updates per language and mode, 480 fade steps and 46 masks. The shared player and lookup were independently checked against raw NANR and NCER frames over two loops in populated mailboxes, including initial speed and activity. tree-test checked all 53 cells and the cursor. These are provider and dispatch checks. The page copy limits and the known visual timing differences remain separate.

### Scripted card visibility and transforms

review_card_model.inc runs in test-resources and test-resources-windows. Both passed. 02025880 selects bit 10 of the card flags when bit 2 is set, otherwise bit 1 of the target word or zero. 020265e4 uses the same lookup for the current or indexed type-3 card. Script_FindObject is a pure scan on this domain, so skipping its result for zeroed opacity does not change state. Tested all 65,536 flags with four polygon modes and independent target activity and opacity, 1,048,576 updates per target. Checked packed words 60/7c including untouched bits, alternating polygon IDs, indexed visibility, clock and colour. The existing controls test covers transformed positions, rotations and positive and negative palette updates.

02025678 passed 384 dispatches, including 18 immediate geometry packets and 96 model updates, both scale paths, signed coordinates and adjacent register sentinels. 020258c4 preserves the typed script header, clears six axes, copies the shape and sets defaults before calling the loader, which returns one on all returning paths. 108 resets covered missing, empty and valid texture names, option bits, negative and zero addresses, queue contents and callbacks. The resource run also exercised 17 EUR shapes and 92 vertices. Keep 02025f00 open because the nonempty queue rejection guard differs on exhaustion. No claim about final rasterization.

### Geometry list boundary and texture matrices

The zero-size transfer test failed at !calls in both ELF and PE before the fix. The EUR DMA function returns before checking the source. Restore that behavior before the host sink lookup, and the node-zero null test before pointer arithmetic in 0200da18. No evidence that either edge was exercised during the campaign.

review-materials passed on Linux and Wine after the changes. Sizes 0 through 237 words span two 118-word DMA boundaries. The synchronous host submission preserves channel, order, bytes and source lifetime. This claim concerns valid aligned commands at the FIFO, excluding DMA timing. 0208ea74 uses mode 3 and shifts the first 12 words of the texture matrix four bits, retaining the final four. All 16 distinct words checked directly and on submission. 1,024 node combinations covered visibility, mask and track precedence, material rejection, ambient substitution, transforms, unsplit and split lists, direction and position matrices, callback order and final colour. 256 lists emitted. The 0x14 inside an operand did not split the packet. Scope is valid EUR streams with in-range masks and indices. Both resource suites passed, and the object ledger remained identical.

### Camera ports and the two camera slots

The EUR projection routines select mode 0, and LookAt selects mode 2, only on load. The port updated the arithmetic mode but left the command register stale. In review-gx Linux and Wine each failed 64/128 orthographic, 64/128 perspective and 12/24 view mode checks before the change. All 280 now pass per target. The test derives both fixed point quotients and rounding independently, includes the actual orthographic focus and object frusta, checks six axis directions, optional outputs and nonloading calls. Matrix publication now synchronizes both consumers. The 308 object proofs, GX stack checks and texture-list tests still pass.

Both resource runs checked 16 index/mode combinations against EUR scalar offsets through 0xab and native callback slots. Two pre-projection hooks ran on the expected owners before overwriting their matrices. 02023a68 translates both points in temporary vectors. For script coordinates representable after the four-bit shift, addition commutes with scaling and the original shift back preserves the input. Inactive, translated, rotated and animated cameras verified the view, normal, angle, projection, transposed basis, register state, untouched script input and adjacent slot. No claim for overflowing script coordinates or frame parity.

Prior 1b9966b50 clean Win64 release took 101.946 seconds for 5,399 objects, matched the warm PE byte for byte and invoked no Python. Wine --play matched the previous 1,692-frame trace and backup on an isolated copy.

### 3D object ownership and playback

Both review-materials runs checked native strides and alignment, cleared storage, preserved ambient, both matrix/fade resets and double finish with no outstanding allocation for 1, 8, 32 and 112 objects. The release count occupies bits 21–24. All 16 seeds per pool covered wrap, delayed release and callback argument at the last slot. The two queue cleanup calls retain their EUR order and have separate texture proofs. 35,937 fade schedules compared binary32 division, multiplication and truncation with the main brightness registers, including the untouched halfword and inactive tail.

All 1,895 EUR update tokens match after Obj becomes Context, disabled becomes active (bit one, also on the parent), and the implicit unsigned conversion against Anim.count is spelled out. Single-bit flags are tested as booleans. Signed ten-bit counters and the two different length-table owners remain distinct. Both targets passed 96 five-track ticks with direction, one-shot, wrap, parent and child gating, two entries, 13 cells and five channels. Mode 6 sets the tick in frame zero for the five-channel case. The first fixture incorrectly expected a frame index and was corrected after comparison with 0200f13c. The five existing EUR control comparisons each passed 131,328 cases.

Clean 91e0c4452 PE matched the warm link over 5,399 objects, 98.030 seconds without Python. Wine --play on the isolated copy matched all 1,692 frames of the previous input log and backup. SHA256 763da0d3dd67b3ea35e41733e4764108be6429d119b209d458fc1cdc7982d490.

### Matrix modes, traversal and storage

review-nodes initially found 165 stale explicit store selectors and 768 stale identity registers per target. Publish the explicit slot number without treating a stack push as an explicit store. Synchronize selection and identity through the same platform functions for object drawing, traversal, materials and camera projection. Restore both missing-root exits while retaining bounds and depth guards.

Linux and Wine now show zero stale values. review_object_life checks the complete draw body including both rotation orders. All 1,024 camera masks cover both callbacks, hidden parents and 16 group values. The test compiles the original static EUR visitor on its RAM path with defined unsigned shift arithmetic. It uses the original nine-channel sampler for the animated input. The code check verifies identical traversal after sampling, including the alias at 02186ae8+d4 = 02186b60+5c. 165 five-node trees cover siblings, nested transforms, 32 frames and five shifts. All 825 matrix pairs and hardware slots matched. Scope is valid EUR trees, nonnegative frames, nonzero channel periods and supported shifts. GX, materials and both resource suites passed.

The first object report correctly rejected the stale context of 0200cf64. Repeating the scene-port proof with the changed material unit produced equal ELF and COFF and the same 308 proofs across 406 candidates.

### Texture parameter ports

The named scene-texture rule checks the entire source body before mapping material bit 10, wrapping bytes 49/4a, texture format and sizes and the two 32-bit register destinations. Two unsigned shifts preserve the high bits. Both new control objects matched, including relocations. The ledger now contains 309 dual matches among 407 compiled pairs. review-materials checked 73,728 combinations of both dimensions, repeat, flip, texture format, texture coordinate generation and colour zero, including adjacent register sentinels. Missing texture and missing context take different paths. The enclosing material animator remains open.

### Copy dispatch and selection records

Four further exact ELF/COFF pairs with --resolver-views (14 positive, 56 negative rule controls).
Serial Spell and 022338b0 forward both records through the typed 02257cfc
dispatcher. The first halfword is the temporary ID, the next record starts
at +24, and the 0x1975 override reads bits 5 and 2. Scope requires a valid
next link for that check. The last-record guard remains. Resource tests
exercise 183e copying 14f0 and 1935 copying 1926 on both sides, including
restoration and continuation. This verifies callers, not every copied effect.

Beast Soul Swap and Dramatic Rescue keep 022107b4 as a callback for AI
and carry its request reference for player input. 021ff46c only forwards
argument two to 021ff3bc, which ignores it. The ring head is invariant
during enumeration (no calls). EUR 022ce720 aliases events+498 hex.
review-layout checks 256 starts times ten writes against packed bytes
including wrap, first_result at +5b4, result and target. review-providers
and both resource suites passed on Linux and Wine. No new DS playthrough.
Clean b89a6e432 PE matched the warm binary and the previous 1692-frame
Wine trace and save matched byte for byte.

### Shared trigger, hand and callback contracts

Eleven further identical pairs in obj2398. The 25 resolver-view rules reject
100 controls. 021ea2b4 and 021f1e94 recover private types from the fit
context. 021d8010 passes the grave word itself by address. 0220e77c keeps
its byte base at pointer width. StartPhantasmalMartyrs uses player stride
868 hex, count +c, first hand word +120. 0222d230 reads bit 13, checked
for every low halfword with a nonzero upper word in review-layout.

0220b7ac and 02230ff4 call the one-argument special summon provider.
The dropped extra halfword load has no side effects on a valid trigger.
02234650 forwards a presence flag to 021ff3bc and drops the unused
argument of 022287c4. Provider sources pinned. 021f96d8 uses player as
a side, consistent with the hand queue, and 021f9624 as request 7
(review-providers round trip, wrong kind and adjacent ID rejected).
02244064 forwards the pair to choice (+20, absent returns one) and
restores Serial Spell. No change to start or resolve. Linux and Wine
layout, provider and resource suites passed, including 302 effects in
303 forwarding cases per side. These are caller comparisons with the
native interfaces, not independent ROM results for each effect.

### AI predicates and packed decisions

obj2400 adds eleven ELF/COFF pairs. 36 pinned rules, 144 negative
controls. Cost Down preserves unsigned handCount comparisons and wraps
02292da4. 02281a74 uses a three-argument predicate matching 02281a20
(constant true). Monster Reborn makes existing && precedence explicit.
022930ec drops two never-read assignments, preserves the minimum and
passes the slot context at full width. Toon Defense loses only a dead
pointer. 0220e254 calls 021ff3bc with its declared pointer contract.
ChooseAttacker tests a nonzero counter at 30+14*i+c hex. The layout
test now writes distinct counters on both sides.

Linux and Wine review-layout execute the linked readers. 0220472c and
02256150 each receive 131072 inputs covering every tag word with both
outcomes of bit 21 or the ID comparison. 021fbf30 matches 33 counts by
514 copy queries. 0226a488 indexes descending instead of forming a
pointer before the array. All lengths 0..16 at 022ce588 (entry 32)
match full event bytes including protected 12d3 and 147e. No live AI
strategy or DS match equivalence inferred. Resource tests from ms2399
use these same unmodified production objects.

### Attack calls, command flow and material selectors

Seven equal pairs (obj2402, 43 resolver-view rules with 172 negative
controls). Attack selection passes the same four inputs plus the address
of the 32-byte choice. The Flute reply keeps the second record for
0228b5f4 and null testing. Only 02291214 ignores its second parameter.
021f2ca8 and CommandShowSummon lose unused offset calculations. The
fallthrough from zero to one is unchanged. 022663cc reads the 32-bit
turn owner directly at +1cec for CountListableCards(int,int,int).

0226f4dc selects 0226d9e4 only on 19a3,19a4,19c8. It selects 0226df10
only on 196b..196e. That function stores the key before 0227548c. The
other path through 02275ebc and 02275670 dispatches on the same four
keys. Proof restricted to these valid selections. Default aborts stay.
02253390 remains pending because list capacity tests alone cannot
establish its complete caller domain.

Linux and Wine review-domains passed 748 list checks, 30 threshold
checks, 32 paired IDs and two empty Last Turn starts. test-eur and
review-providers passed on both, including attack estimates and
request lookup. No new ROM gameplay comparison.

### Field selection window

review-pick compiles the three original EUR bodies separately from the
production archive. The first compilation detected +4 at d48 and d84
because the original f_d10 is a pointer. The test now uses a 32-bit
reference in the packed view with thirteen static offset checks and
the real 022d016c alias. No production layout change. 02259774 can
read once because GetCardWord only resolves addresses, and neither
selection IDs nor copies alias a card. Both sides, both owner bits,
every normal field sum through ten, every hand, extra, deck, grave and
removed index give 1904 identical full duel states per platform. Includes
the effective 19a6 to 18f9 alias. Saved battle slots beyond sum ten
were not exercised.

The shared select_slot routes kind 8 and 10. Forty whole-state pairs
cover five registered filters, both sides, controller zero and AI.
The first AI fixture lacked an owner. The corrected test binds a live
trigger, restores its predecessor and exercises real 0228fa1c with no
eligible slots. EUR translates the reference at the call boundary.
This tests the wrappers, not AI scoring or the filter bodies. Both
Linux and Wine passed.

### Selection messages and hand copy fields

Five additional exact pairs in obj2408. 48 pinned rules reject 192
controls. 02272e84 chooses 022717f8 or 02270ba0. 0227309c keeps
02270ca8, the three selected fields at 1d70..78 and the indexed hand
word for a valid 15a3 search. 02273ca4 uses player stride 868 hex
and combines hand[0] bits 13 and 22..29, checked for all 512 copies.
Execution covers stopping at hand sizes zero and one. The later
discard is not an independent gameplay check.

022737dc uses 022713a8 twice and expands two names in order.
02273d74 uses kind 9 for 02271278, and formats the five prompts
d6..da together with 022737dc. Across five languages and both sides,
review-providers compares the tiles and row from actual requests to
the same renderer given independently expanded strings. 370 prompts
per ABI cover all 15 amount keys, both stages of the three paired
attributes and both states of effect 14a0, plus the two-name request.
The low byte at 022cd318 is the phase at 022cd300+18 hex. This checks
message composition and routing, not DS pixels. Linux and Wine passed
review-providers, review-layout, review-domains and review-pick.

### Card words, queue fields and acknowledgement

Five equal pairs in obj2411 (53 positive controls and 212 negatives).
021c3d84 passes complete four-byte words. review-domains compares the
entire duel after 324 shuffles including all counts 0..80, open and
closed hands, both sides and the EUR LCG state. 021cfda8 uses the
three queue halfwords and active/next at 80c/810. 28 early exits and
four grave messages verify 1571 clears only bit 17, 1570 leaves it
alone, the adjacent copy is unchanged and command 21 waits for mode 8
to end. The test explicitly ends that mode, not a timing oracle.

02221ab8 reads node pair, subkind, value and trigger side. 320 inputs
check the gain command and half-value including odd values. 0223f5b4
uses second_result at +5b8, exercised on pending and confirmed targets.
022796ec passes the three-halfword list without truncation and uses
the phase alias. Both AI starts take the 1669 early result, not a full
posture evaluation. Linux and Wine passed.

### Overlay 6 list preferences and filter aliases

Five full EUR bodies match both object formats (obj2415, --deck-views).
The pinned rules check the unique page argument in both scene headers,
the save byte alias +8 and all six halfword column aliases. The two
default exits protect invalid indices outside the five-list domain.
review-related exercises 384 solo mode/timer/preference combinations per
target with whole-save sentinels, duplicate counts and ten frame filters
on all five lists. Both targets passed 5,836 list comparisons and 1,460
prices/passwords. review-store-owners passed 25 read-only device cycles
against the independent store capture per target. This checks data,
not displayed pixels. No game code changed.

The separate board test proposal (new review_board_ref.c, review_positions.c
and title.mk changes, review-positions run) was denied before execution to
protect title.mk. No retry. 022b809c, 022b84c0 and 022b859c remain open.

### Overlay 6 section rows and first popup item

Three more pinned bodies match (obj2417 --deck-views, eight positives
and 32 rejected mutations). review-related checks row bases 817e, c676,
c87e, all 2,825 halfwords including untouched neighbours across five
calls, and the previous list and price regressions on Linux and Wine.
The invalid-list guard is outside the five-list contract.

In DrawPopupSections both letter paths, points, level and all six
inner cases corresponding to their enclosing switch assign section
before use. UpdatePopupItems assigns item at index zero if the grid
is nonempty, including the negative-item fallback. The first test
incorrectly assumed all raw grids were nonempty. Both tables have
one zero-column entry, MENU_MISSING_CARD. Neither solo button place
table selects it. The only caller OpenListMenu rejects amount zero
outside deck edit/trunk, then sets withMark there. SetPopupCard saves
that flag and OpenPopup adds one or two columns before UpdatePopupItems.
Both targets verified the 58 fixed dimensions and the two dynamic
templates with both related-card flags. This establishes initializer
irrelevance on solo inputs, not pixel parity or a zero-size caller.

### Shop and password contracts

Six complete bodies matched obj2420 --counter-views on both targets
(24 negative controls). CheckPassword reads a halfword at gSave+AE0,
not a new discount policy. In the EUR overlay, 021ad1e8 subtracts one
from the pack and 021ad1f4 tests 1 shifted left by the register. A zero
pack gives shift byte 255, hence zero on ARM. The C guard avoids a
negative shift. The literal at 021ad200 plus 864 is gSave+1864.
password-test passed 48,147 checks (1,459 IDs, all 32 individual bits
then owned without packs, 68 pack-zero IDs) per target. The original
price, cancel, purchase, title and 26,496 touch checks passed with the
discount fixture writing the raw EUR offset.

From build/, pass solo/pc-scripts.bin after the ROM to password-test
for the additional resource check. Both binaries passed it. The
initial attempt lacked the script headers. The corrected test runs
from build/ as required by card_open_eur. Button halfwords 0/1/4/5
are x/y/priority/list, both currency labels match their independent
overlay addresses. All 16 cursor tiles and five active colours match.
Only setup loads those arrays. Drawing reads them without mutation.

The shop writes swap word 1. Password initializes manual=1, W=0.
G3_SwapBuffers preserves bits 0/1 separately in the submitted frame.
Existing unchanged resource tests (ms2389) cycle all four pairs across
546 swaps per target. These checks cover submission and resource views,
not DS raster output or a complete interactive session.

### Overlay 20 text flags and overlay 21 submission

obj2424 --counter-views adds five full matches, 11 contracts / 44
negative controls. quiz-test on Linux and Wine checked line bit 23 and
the two margin nibbles (8 and 12) against 65,536 low words with their
complements in the high word. No callback intervenes between the two
margin assignments. Titles at rounds 0..10 and result literals fit
the 64-byte buffer for all six languages. All ten score labels fit
12 bytes. The existing five European quiz corpora and two sessions
passed. Image and palette proxies have no consumer outside the two
upload calls in the EUR unit. The restored over-cells supplier loads
directly to the selected bank with a local descriptor, retaining no
previous proxy. The negative-round path still loads the lower set
on the sub engine and shows page zero.

Credits uses the same validated swap contract as password, with the
original use3d condition intact. InitScreens sets manual=1 and W=0.
No new credits run or pixel comparison in this test-only batch.

### Overlay 2 AI slot scans

obj2426 --resolver-views: 57 equal pairs, 228 rejection controls.
Four added contracts. Keep the EUR logical negation before comparison
with 3 for Obelisk: even with five monsters the left side is at most 1.
The converted pointer in the next condition is unreachable. The other
three use player stride 868, slot stride 14 hex, id low 13, active +8
and flags +10 hex. 94 is the first back slot. A null fourth argument
denotes no opposing trigger.

review-domains passed both ABIs with 65,536 occupancy / flag / active
masks, the mode-zero delegate, 128 fit scans and 80 comparisons of
0228c3d4 with the direct eligibility call for 137d, including full
duel structure comparisons and wrong side/ID checks. The first
positive fixture lacked life points. 021fd270 rejects LP <= cost
even for zero cost. Keeping zero alongside 8000, only the ten live
face-down cases with a legal grave target accepted. The initial
expectation was wrong. No production changes. This tests placement
and dispatch, not every effect callable via the predicate.

### Overlay 2 material and card selection

Six more complete bodies matched obj2431 --resolver-views (63 positives,
252 rejected mutations). GCC correctly flagged two unannotated falls in
the first trial. The native fall-through comments at case 79 hex and
case 2 preserve both edges and strict flags. 0223be40 passes arg1 only
to single-argument 0223bdb8 (pinned chain). 0223cb40 retains other at
the activation test. Casts for n and left make the usual unsigned
conversion explicit. 022321e0 drops only unused scalar address math.
022427ec extracts bit zero without signed left shift.

review-providers passed on both targets with the EUR filter addresses
0223ba28 (kind 7), 021e7584 (8) and 0223fd74 (10), ten numeric
templates x 201 values x five languages including 0C, 71 and A1,
and the existing rendered prompt tests. No end-to-end fusion claim.

In 0226d00c the getters only read list storage. replyValues belongs
to a separate owner. Taking one snapshot and using bits 0..12, 13,
22..29 leaves all other bits unobserved. review-domains exercised all
256 positions including the tail and 44 reversed tag selections with
sentinels in unused halfwords. All previous AI and queue checks passed.

### Overlay 2 previous links and protected slots

obj2433 --resolver-views adds five complete matches (68 positives,
272 rejected edits). The five EUR callees of 02222cac that receive
arg have no read of unused1. Four PC prototypes drop it. The fifth
(02210104) ignores the presence bit, also after 0221eda8 has passed
the actual previous pointer to CanActivateEffect. 0223f684 keeps the
previous pointer for both routes. 0221365c uses the existing typed
021e8b34 forwarding wrapper, direct hand pointer and kind-7 reference.
022115cc keeps the row pointer and trigger full-width.

Both review-domains binaries exercised the canonical entry adapters:
16 owner / reverse / controller / previous combinations, eight hand
selection gates, 40 protected targets (including exact temporary flip,
card, wait and hide commands) and 80 mismatched copy references with
whole-duel sentinels. No claim that these inputs exercise successful
destruction or every chain branch.

### Overlay 2 summon trials and AI scoring

Seven further dual matches (obj2436, 75 resolver rules, 300 negatives).
The initial host diagnostics were a pair of adjacent ifs on one line
and a grave loop with different codegen. Keep both statements and use
the actual bounded int types (110 grave cards, 13-bit IDs). No
relocation differences were discarded. 0227d8c4 returns only 0..3.
An iteration starts at most at index 2. A double tribute advances the
destination once before the second write, so capacity 4 is sufficient.
Only count elements reach 02286110. Its eleven words keep the original
stat offsets. No claim that every double tribute is reachable in play.
In 02285e28 only the slot >= 0 branch uses the flag. Avoid reading a
negative slot while retaining the original restoration on either path.
The hand index is bounded by the player's hand capacity.

review-domains passed both targets with 18 LP boundaries, 1,998 grave
queries, Hammer Shot in each of ten positions, 30 threat variations,
two full-field fallback stat checks including untouched words and both
player rows, and actual count-three returns. Reuse unchanged trial_eur
(ms2404), which exercised summon evaluation with real cards and backup
restoration. No claim of fresh full-game play or new ROM traces.

### Overlay 2 material records, node walks and choice keys

obj2440 reaches 79 dual matches with 316 negative controls. Initial
0223bcb4 used a walking pointer. COFF compared the loop bound with
32 bits instead of sign-extending it for indexed addressing, changing
branch distances and relocation offsets. Indexing the same input word
at i (p begins at entries and both advance exactly once) reproduces
both objects without normalizing these differences. The original
unsigned shifts extract bits 22..29 and 13. Only in-range copies
0..255 are claimed. Both targets passed 1,280 material combinations
for 19EF with all four positions independently invalidated across
the full record array. This does not test the Dark Zane chronology.
The typed node callback accepts the extra null context, reading the
same pair, kind and subfields. Twenty checks exercise steps 8 and 9
from the second player searched across slots 0..4.

review_domains.py cross-checks the four effect tables, EUR relocation
addresses and actual overlay words against the nine card keys of
0223fdb4 and 0224215c. No other EUR references were found. 02203330
ignores its second parameter. review-providers verified all nine
prompts on both sides in five languages, including the slot counter
variant and second selection for 0224215c. The tile comparison uses
the native renderer and independently expanded strings, not DS pixels.

### Attack requests, activation queue and hand scoring

Five new ELF/COFF matches in obj2443 (84 matching rules, 336 rejection controls).
The two fall-through comments preserve the EUR switch edges. EUR symbols 0225b2e8
and 0225bcf4 resolve to the original predicates for requests 7/9 and 7 respectively.
The menu halfword at 022d0e6c+0xb2 is replyValues[1] relative to 022cf16c.
The queue index comparisons already undergo unsigned conversion against u32
counts. The list reset writes the third int. Hand indices 0..79 fit both int
and unsigned callback arguments. review-domains ms2444 checked offsets, all
three mappings, a distinct reply among eight and 162 scans (empty through 80
on both sides) on Linux and Wine. These are storage and dispatch checks,
without a new DS duel replay.

### AI target dispatch and saturated list counts

obj2445 adds one dual object match. The call site now uses the previously
verified 0228de34 integer return contract directly, with hashes for the
provider, declaration and integer callback consumer. The 198d branch reads
the same u32 hand count as the hand-score rule. The random hand branch
already holds an Ov002Player pointer.

The first test inherited a list count of 255. EUR AddToCardList saturates
at 255 and CountListableCards computes the delta then restores the count.
Both scores were correctly zero. ms2449 now checks counts 253..255 before
resetting the fixture, then scores 2 versus 1 and the winning ID, area,
side, action and copy for 320 calls (both sides, five placements, 32 seeds).
Linux and Wine passed, as did review-scores ms2448. No production changes
or independent DS replay in this batch.

### Predicate returns and tribute rows

At 021efd38 the EUR header halfword +10 routes 1706, 1709 and the fallback
to three BL instructions immediately followed by POP {r3,pc}. review_domains.py
checks the literal, conditional jumps, call destinations and preservation of r0
directly in the private EUR overlay. Return the int from each call despite
the inferred void prototype. For 02270184, pos starts at 100 and increments
by 20, so pos = 20 * count for slots 5..9. ID and active are at player
offsets 0x30+pos and 0x38+pos. The comparison against unsigned Card_GetType
already converts its int operand. Two new obj2450 dual matches. ms2451 passed
30 filter exits (including a positive default) and 600 inactive/active scans
across six cards, both sides and all five monster and back-row locations on
Linux and Wine. No claim about every downstream predicate.

### Effect messages and end-phase questions

obj2452 adds two matches. Keep the EUR switch and numeric IDs. For the nine
formatted branches of 0223e21c, preserve the controller gate of 021ae400 and
pass text directly to the same mode-0 menu used by command 49. Mode is the
halfword at byte 12 and controller reversal is bit 14 at byte 2. At 022651c4
the only formatted question is message ee for card 150e. AskYesNo maps to
command 49, mode 1, option zero. Six switch annotations document fallthrough.

review-providers ms2454 on Linux and Wine checked 220 rendered cases plus
their CPU gates, including the two 1298 modes, and 40 end-phase branches
(hand, controller, side) across five languages. Independent expansion used
EUR strings. Tile comparisons share the native renderer and establish
message selection, not pixel parity with DS hardware.

### Queue text at 021d1c1c

The two EUR scratch buffers have disjoint lifetimes. Command fields +4/+6,
+80c/+810 use the verified queue layout. Next increments from zero once.
For a9..cb the EUR copy and two appends become one bounded concatenation
with the same separator (private overlay 022ca9b4 checked as 0a000000 in
byte order) and cc suffix. All 175 localized strings fit. For 8c the name
expansion already covers all nonempty EUR names in review-providers. Both
paths call the command 49 menu directly, preserving mode and options. Other
IDs keep the original gated provider, and all paths keep the busy check.

ms2455 Linux and Wine checked 760 routes including a8/cc neighbors, both
controller assignments, mode/option, heading tiles, waiting without reopening
and completion. The test clears menu active to exercise completion, without
claiming a real user dismissed every prompt. The separate record-index guard
at 021ae4bc remains open.

### EUR headings and two-row sprite labels

022a0e60 distinguishes zero, a 16-bit text ID and a resolved pointer.
The typed row is at byte 48, x/y at 8/12 and map byte 70 is halfword 35.
ms2457 checked 30 headings, both heights, untouched neighbors, text rows
and 30,720 map cells against the 26-column, stride-32 EUR formula.
Only the text rasterizer is shared with the expected buffer.

022af1f0 and 022b1494 use 3 and 4 groups. Each 128-byte upload contains
four tiles. Advance 256 destination bytes per group, interleaving two
source rows of 384 or 512 bytes. Coherent host memory requires no cache
flush. Verify each tile, adjacent bytes, width and released storage.

022ae744 enumerates at most three entries in ascending bit order.
022ae7b4 starts at -1, 022aea30 receives 0/1 and subtracts one. 022aed20
uses modulo three or 022ae430 hit minus one (positive hits at most count).
022aec74 takes the current selection or zero. Thus selected >=3 is outside
this solo domain. The fourth apparent EUR entry aliases shrink at byte 40.
Across five languages ms2457 checked all 10,240 masks, 150 distinct reachable
entry-position pairs, negative selections and 20 solo result labels in
Linux and Wine. No multiplayer result branch or DS pixel comparison.

### Cursor uploads and menu closure

ms2458 Linux/Wine checked modes -1..32 against five independently read
EUR files. Extract 16 halfwords from PALT and bound the aligned OBJD
payload by the actual allocation length. Compare 8 KiB covering both tile
destinations and 96 palette bytes, including unchanged bytes, icon-only
tiles, palette-only pointer, three skipped modes and the menu palette copy.
The DS palette at 05000740 maps to host_palette+740 hex. The destination
member follows widened pointers. No assertion of identical struct offsets
past those pointers. All allocations returned to baseline.

The close wrapper binds 0229a414 to the common routine. Verify closing
at byte 68 and the shared focus/busy words at 022d0fe4+16/+28 (decimal).
100 combinations cover both active states, modes including 12 and 32,
focus and five delays around 16. The unfocused cases use the public entry.
Focused cases observe the callback argument and count without executing
the focus scene. Both paths verify 022ae9c0 resets all three action slots.

### EUR button table across widened pointers

review_domains.py ms2460 reads all 18 filename and palette rows from the
private overlay at 022ca3d8. Kind zero uses the first filename, later names
follow the previous palette in the typed table. The last palette stands
alone. Only kind 15 has no filename. All formatted paths fit the EUR 32
bytes. Initializers in menu/open.c and menu/list.c supply constants 0..17
or labels derived from modes 1,2,7,8 (2..8). Draw consumes these records.
The guard addresses invalid table indices. This does not certify the
separate menu option count guard.

ms2459 verified 90 initialized records and the exact localized BGDT payload
or skipped upload on isolated BG2/BG3 destinations. 1,440 frame combinations
compared both full tile maps with the EUR width/height, state and palette
rules, including skipped phase buttons. Linux and Wine passed with balanced
allocations. No claim about final compositing.

### EUR list ordering

review_sort.inc compiles the original recursive merge with a test symbol
name. For nonnegative indices the midpoint division equals the EUR shift.
The left copy uses disjoint scratch storage of count/2+1 words. Compare
the unsigned high half and take the left on ties. ms2461 checked complete
entries, neighbors and scratch against that implementation for all lengths
0..1460, including unsigned extremes and repeated keys.

022ac0c0 bounds lists by 256 and collection IDs by the 1460-entry table.
Sort starts at 0. Cursor 2..9 minus two, repeated Select modulo 8, and
touch x in [36,228) by 24 all yield 0..7. The low half is the original
index or ID, the upper half truncates the EUR key to 16 bits. Collection
modes 75..77 temporarily alias the ID array and substitute key 1 for 0.
The released scratch pointer is cleared and has no subsequent reader.

On each target, 160 sorts compared every position against the EUR merge
with independently formed keys across five languages, ordinary 255-entry
lists and three synthetic full-table collections. Selection, slider,
ownership and allocation balance checked. These synthetic collections
exercise capacity without assuming eligibility for each card. Marker
appearance and physical DS ordering were not separately captured.

### Card strip resources, list entry and marker rows

ms2465 checked all 14 path and destination pairs directly at EUR 022cc658.
OBJD payloads reconstructed from the individual files matched 128 KiB of
sub OBJ including holes, with no palette changes or live allocation delta.

ms2468 Linux and Wine compared 58,360 marker rows for all 1,459 card indices,
five languages and eight sorts. Blocks 3+122 tiles, 4+58 and 4+62 map to
de80, 10e80 and 10f80 hex. Text takes the first four bytes within the
allocation, shortening until it fits. The native bounded copy may stop at
NUL since bytes after it are unobserved. Numeric rows use a separate
per-pixel address calculation with distinct synthetic source tiles and
decimal digits. Unwritten rows remain poisoned.

The two numeric list formats fit for all 0..256 (2,570 cases). The
022ac2fc wrapper calls the original focus transition after opening.
740 cases cover kinds 1..74, same/other player and counts six/seven,
checking heading, actions, stable indices and slider bounds. The first
full call exposed missing audio initialization in the test. Attach local
SDAT and advance the native audio driver. Verify transition away from card
focus via the script bit, panel and pressed flag. No active focus animation
or audible playback comparison. Collection sorting is covered separately.

### Mode 1 choice entry (obj2471)

The only non-table reference compares handler identity in 02257db4.
Seven mode-1 rows match the private EUR overlay. After typing four slot
arguments and mapping eleven player reads, both objects match. The
first step through the actual dispatcher for 1656 covers both sides,
CPU/human and empty/nonempty opposing deck in five languages (40 starts
per ABI). Compare enabled and disabled tiles using independently formed
strings and the same PC font. No claim about later resolution or DS pixels.

ARM 022a1100 reserves 264 bytes with buffers at SP+8 and SP+136.
Italian 1b1 needs 142 bytes before NUL or 136 when stripped and prefixed.
Keep the larger native arrays. The ROM check reads data and instructions
without executing an overlong copy.

### Longest choice height

0229f9a4 mode 3 via 021ae514 uses seven headings including the
dynamic 021f5824 case. Choices from 021f4260 and direct callers lie
within 196..1d7 hex. Compare stripping digit tags (0229cfa0) and byte
length (020aaddc) for that superset in five languages. All fit 256
including NUL. For 2,310 four-choice layouts per ABI, use first strict
maximum, tile 32*row+1 and the original 24 by 18 area. Compare tile
bytes and height, rounding nonnegative y plus 12 for a partial line
up to eight pixels then subtracting one. Shared font, no pixel oracle.

### Selection updates on the solo menu

The five drawing branches share 0x680 bytes and 32 map cells cleared
per remaining row. EUR tile starts 1/b9/49 (hex) and offsets 88/6/18/46
in bytes correspond to typed u16 map indices. The 14 headings from
021ae514/5f0/60c/70c/770 all stay in bounds. Compare full 64 KiB
character and 2 KiB map windows against independent placements with
sentinels, original formats, common native font, enabled/blocked/absent
choices, 20 types, six attributes with three masks, 256 numbers and
five boundary values per 0226b400 label. 6,225 comparisons per ABI.
512-byte buffers preserve complete Italian labels, without promising
DS overflow behaviour.

Negative modes retain the ID lookup and zero fallback. With bounded
indices the two scroll branches are disjoint. The typed slider holds
f234 and buttons 1/2 hold f1b8/f1d0 and f1d8/f1f0. Check 1,480 moves
across the six-row boundary in 74 list types, alternating high-byte
ranks and leaving single-choice button states untouched. Hidden phase
4 ID visibility remains delegated to 021afbd4. Other nonnegative modes
return untouched, including 9.

### Primary and secondary activation

Run bash tests/review_reactions.sh with WINCC and the two direct archives.
The EUR bodies differ only in previous pointer and insertion mode.
PcTrigger keeps 1/5/6/2/1 bits and nine copy bits at bit 6. Unsigned
packing avoids signed left shifts. Queue count is capped at 32 by
pc_queue_reaction, kind starts at 5dc and value at 5fc. Both paths
pass the same mutable card through checks in order, keep any mutations,
then encode its fields, using zero kind/value on exhaustion. Secondary
insertion remains secondary for NULL. The same real activation predicate
runs on both sides. EUR 1460 has 02203738 only in the mode-zero table,
also selected by mode two for kind 23 hex. The initial test incorrectly
expected the LP gate in every table. The ROM check pins all four.

12,672 full event comparisons per ABI cover both sides, 0..32 reactions,
3000/3001 LP, first/last/no match and both secondary contexts. 32,768
additional in-capacity insertions compare the original and canonical
objects with distinct occupied bytes and duplicate indices. Keep 021e2e80
open for capacity and other paths. Its unmodified EUR reference alone
emits GCC sign-compare at line 50, visible without treating that TU's
warnings as errors. No production flag changes. This compares compiled
C on both hosts, not ARM execution.

### Hand requests (obj2481)

The dispatcher passes integer requestPlayer in cases 3, 4 and 6.
Masking its low bit and passing flag != 0 need no pointer carrier.
Keep TargetFilter until the stored reference is required. Check all
three constants against the independent EUR overlay and reject adjacent
addresses and incorrect filter kinds. Same objects on both targets
after these changes only. The 92-rule run took 10.7 seconds and passed
368 negative controls. The full machine ledger grows from 408 to 410
equal pairs. Per ABI, review-providers exercises 20 filter selections
and eight empty then single-card hand sequences through the real
queue, both sides, flags and send/discard modes. Check reply identity,
command ordering and one RNG advance. No general AI equivalence claim.

### Magical Hats hand storage (obj2490)

EUR 02289988 selects handCount at 022cf178 and 022899c4 starts at
player + 120 hex, not the deck at 260. review_domains checks the
independent ARM loads, four-byte stride and unsigned loop. Rename the
misleading private deck[60] to hand[80] and take 80 bytes from the
following padding. The stride remains 868 hex. The old view would index
outside its declared array from 60 onward. No claim that normal play
produces a hand of 80.

review-scores exercises both players, six matching IDs and a deck decoy
at hand indices 0,1,59,60,79 with each match excluded, included and
removed (180 decisions per ABI). The first fixture used 4007 and failed
the low attack precondition. Equal attackers and defenders with 4002
meet it. The direct host and Win64 objects retain the same allocated
sections, relocations and instructions before and after the declaration
change. The independent substitution keeps the hand loop unsigned,
types two slot arguments, maps the field and retains four fallthrough
comments required by GCC. 93 equal pairs and 372 negative controls.
test-eur, test-eur-windows and review-scores passed.

### Hand names and multi-slot requests (obj2491)

Keep native callbacks for the AI and store only the ROM filter ID for
human selection. Pin both literals, the BL at 02275e4c and all five
words of the SendSlotsToGrave wrapper, which preserves the first two
arguments and supplies 14 and 0. Only the six-byte effect prefix is
read. The zero descriptor has just the player bit set. Filter 02275ab4
admits slot 0..10 for player 0/1, hence unsigned shifts stay below 27.
For 16d3 the human-only 021ae400 route takes a formatted pointer, not
an integer. Template 60 now joins the full five-language name sweep.

95 object pairs match in 10.8 seconds, 380 controls. On each ABI,
review-providers checks 10 human prompts through rendered tiles and
hand copy replies, plus 30 multi-slot sequences for 19a3/19a4/19c8.
Check the callback, duplicate rejection, stored keys and 80 actual
slot departure commands. Inject selected inputs at the request boundary.
These tests do not establish stylus navigation or DS font identity.

### Shared request storage (obj2495)

Kind 9 uses selected player/area/index at 1d70/74/78, state at 1d9c,
16-bit masks at 1db2/4, and the low byte of the request count.
Card bit 13 is owner and bits 22..29 are copy index. Kind 10 filter
0226c708 shares the same player and slot offsets. Player is 0 or 1,
index is nonnegative, the first five slots are eligible, active is
the halfword at +8. The earlier unsigned parameter is now the same int
as the callback contract. Both typed views match the original objects
on both ABIs, 97 pairs in 12.2 s, 388 controls.

Per ABI, check 176 slot gates, 30 empty then populated tribute requests
for counts 0..2, masks, duplicate exclusion, neighboring reply sentinel,
and an extra return through selection for two tributes. Pin eight
callback literals in the private overlay.

### Kind 10 callback domain in solo

The sole caller 0226a928 reads requestValues[0] for kind 10. The
0226acf8 caller passing 10 is 0226b034. Match all 14 BL sites to
the EUR overlay. Nine effect handlers use the trigger ID from the
four effect tables (Creature Swap calls twice). Four attack branches
pass literal 139c. These ten keys each replace the incoming c with a
callback before it is read. The new default rejects an unknown key
instead of treating the 16-bit argument as a callable address. Keep
the callback typed through AI dispatch and store its reference for
the human picker. This proof assumes the solo dispatch contract.

Check battle offsets 0/28 and shared request fields. The original
picked copy still comes from Ov002_GetCardCopyAt. On both targets,
test all ten keys and both sides, cancel, restart, pack selected slot
four with copy 510/511, then finish. Synthetic replies exercise packing,
not legality of that slot for every filter. No network coverage.

### Ritual activation and field costs (obj2501)

02247b6c used to declare 021dec10 with a private Request pointer,
while its implementation expects the full trigger. Declare both once
in links/ritual.h. The dispatcher passes its original PcTrigger and
the resolver uses Request only as a local view at 0/2/4/8/10/12.
The move provider takes the complete trigger, including slot and flags.
Preserve the two typed references to 022476e8 and 022477a0, checked
by review-bindings and owner filter tests. The original source unit
is 02246e5c, not a file named after the entry.

98 pairs match both targets in 12.8 s with 392 negative controls.
test-eur and test-eur-windows include the fixed ritual from hand.
review-providers exercises 1245 step 64 hex at ring index 127 with
each of five field slots on each side. The first test incorrectly
expected regular departure 40. EUR 021dec10 supplies flag 1000 hex,
which selects command 46. Verify side, slot, kind 14 and copy 4/5.
No change to payment or selection rules.

### Deck and recipe keyboard transfers

Run bash tests/review_names.sh "$ROM" with WINCC and the two direct
archives. Keep the two overlays' private Dialog types in separate
test units. The four EUR bodies match exactly after one bounded copy
substitution each. Pin the four ARM calls and typed buffer literals.
Deck.name stores 24 bytes plus NUL. The keyboard allows up to twice
12 bytes and returns through 28 bytes. Both records are cleared by
the original callers. The guard rejects unterminated or oversized
input. These transfers are justified for safety. All five symbol pages
include percent at index six. Keep it literal rather than passing a
user string to a variadic formatter. DS behavior for format characters
is unverified.

102 open/close pairs on each target include lengths 0..24, cancellation,
a literal percent and a Japanese/non-Japanese mismatch. Supply bytes
at the keyboard boundary, without simulating typing. Check language,
record padding, card data, adjacent recipe, 24 persisted names and
read-only reopen. Fresh 256 KiB backups match byte for byte including
the tag at 10000 hex, name at 10009 and unmodified second slot.

### Recipe request and display storage (obj2505)

12 deck pairs in 8.2 seconds, 48 controls. Four new dual matches.
review_names.sh checks 82 own/sample choices with a cleared request
after the copy. A deck pointer at offset 8 needs a 16-byte request,
not a 12-byte list command. The dialog branch passes it to the typed
recipe entry. No claim about exchange scenes. The recipe path table
has exactly 125 rows of 32 bytes. Check all 125 addresses, script
roots 88/90/93 against overlay literals and review-headers (103 roots,
757 part kinds on each target). review-script passes 727091 checks.
Both ARM callers of UpdateRecipeCards set r1 to 1 so the three counts
are explicitly filled before use. The initializer also makes the
otherwise unreadied array deterministic outside that domain.

Compare wide decimal output for all signed halfwords and both signed
int extremes at both alignments, terminator and neighbors included.
131076 writes on each target. The EUR table has 824f..8258 and 817c.
Unsigned magnitude matches the normal range and avoids negating INT_MIN.
That extra boundary is a native safety check, not a DS result.

### Sub BG2 and solo popup domains

Run bash tests/review_names.sh with WINCC and the EUR ROM. Both archives passed
in review-names.Tdq5bj. At length one, ARM 02094688 preserves the adjacent
byte by masking the paired halfword. The native byte assignment is on
disjoint source and destination storage. All 1460 distinct NTBG rows selected
by the 3040 raw IDs gave the expected 24 by 31 crop (source x=2, target y=1),
12 map cells, 512 palette bytes and intact sentinels elsewhere across 128 KiB
sub BG and 32 KiB extended palettes. Live heap bytes returned to baseline.
Bank H must be configured as in the scene. The first fixture omitted that step
and hit the expected bank check. No production change.

OpenListMenu only initializes and checks menu. Each of five card cases assigns a
nonnegative enum. The two solo button tables match the eleven EUR records at
021cc0dc and 021cc3a0, menus 13 through 21. Jump overrides select nonnegative
menu enums or clear found, which already exits before the new check, as do
unmatched buttons. This proves guard redundancy within the solo domain, not
execution of every popup. MoveSelectedCard remains separate because the related
list and drag path may use a different source index.

### Duel thumbnail requests

The same raw NTBG input now checks a second consumer, the overlay 2 OBJ cache.
The original 40-byte record writes +0 file handle, +0xc tile offset, +0x10
signed palette offset and +0x14 low five bits 9|16. BackgroundLoad uses a
native file pointer and the named tileOffset, paletteOffset, layer and
useExtendedPalette fields, retaining GraphicsLoad_Init defaults and releasing
after the synchronous transfer. The unused table argument is passed as an
object pointer on both target ABIs. This checks the binary calling convention,
not C type identity across all caller declarations.

review-names.VT1FF0 passed Linux and Wine. Slot 0 uploaded the raw palette and
default tiles. The real 0229d0b0 filled all 53 slots then selected each forced
oldest slot in rotation. All 1460 distinct rows matched raw 1024-byte tiles,
return offsets, table key and zero age, the entire sub OBJ aperture and
extended palette and baseline live bytes. This is a cache test, not a replay
of the menu or a comparison of final composited frames.

### Deck tuning payload

review-store-owners (ms2508) passed 25 read-only store cycles per target.
The two paths at 021cbeb8/021cbecc in EUR overlay 6 name SS9801 and SS9802.
Read each YDC independently of Deck_Load, starting at byte eight and consuming
main, fusion, side. Check against the original 0x108-byte record with counts
at 0/8/4 and arrays at 12/202/172, including unused zero slots in the second
record. The wrapper's PcDuelDeck extra[30] plus final halfword fits the original
31 slots. Copying at Deck+28 leaves the language and name untouched. Both
files load successfully. In all five languages string 1158 is present, fits
and has no percent directive. All copies from the first record match deck,
side and fusion lists, and the second matches the trunk by ID and multiplicity.
The backup is unchanged. The native early exits cover missing tables, bad labels
and load failures outside these EUR inputs.

### Solo list names and dialog arguments

Run python3 -B tests/review_deck_dialogs.py and review-store-owners as above.
The source check restricts all three bodies to the reviewed differences.
Only the unused outer j is removed. ARM 02094688 copies the specified bytes,
masking adjacent bytes on unaligned ends. Each of four sites reads card data
into a disjoint 36-byte stack buffer. The fixed prefix lengths leave three bytes
for dots and NUL. For EUR languages 1–5, 3040 IDs at widths 156/180/192 gave
45600 width checks per ABI with 2259 truncations. Every shortened prefix was
0..33 bytes and fit, including the related-list width of 192. The native
width call retains the full pointer. This checks the copy domain separately
from drawing every list row.

ms2512 ran the real open, draw and close path for 24 solo layouts in five
languages per ABI. Compare the records at overlay 6 address 021cee4e,
argument identity, dimensions and live script root 91 (020fbd50, see
review-headers). Initialization requires the private pc-scripts.bin.
Only card formats had a directive, one %s. Even the longest name in each
language (45/49/52/53/48 bytes) fits the 256-byte formatted result. The
other labels contain no directive. Host-sized recipe references are stored
separately, never inferred from card IDs. This conclusion is scoped to solo.
No runtime claim for send/receive, trade or time-out layouts, Japanese text
or final screen parity.

### Target keys and rejection result

review-actions ms2513 on both targets exercises 16 depths by 133 positions
(five inline plus a 128-entry ring wrapping from 127). The same owner starts
at ce288 with ce588 at +768 and ce720 at +1176. Write packed location,
byte count and high-bit noise and test the original target reader through
both matching and mismatched source, target, depth and count. The native
reverse loop avoids forming a pointer before the first entry.

For 021c2850, EUR overlay 2 BL at 021c2924 targets 021fca38. The next words
e28dd018 e8bd8038 preserve r0. At 021c8334 BL to 021c2850 is immediately
followed by e3500000 0a000004, requiring that value despite the missing
return in reconstructed C. The provider reads only id, side, zone, mode,
flip and key from its six-byte Card prefix. Its only pointer escape to
021f3ba0 reads just the initial halfword. The unused remainder of the
24-byte EUR temporary is not needed. The 13-bit ID, bit 13 owner and
bits 22..29 index map to id and 9-bit key owner+2*index. 448 decisions
exercise zones 4 through 10, both sides, local identity, owners, four
indices and an active/inactive matching prohibition. Both the return
and the conditional message 20 agree. No claim for all downstream effects.

### Shared trigger storage and response state

The EUR literal pairs at 021e72a0 and 021e739c both point to 022ce288
and 022ce588, 32 records apart. The insertion table spans 48 records
before the counter at +0x480. In the **bulk** promotion, 021e71f0
compares against 16, branching before the loop increment. The shift at
021e724c reads after the first copies, including any overwritten rows.
review-actions ms2514 compared entire work areas for every physical
count 0..48 on Linux and Wine, with a byte oracle using two sequential
range operations. This is a storage test, not a claim that every count
occurs in play.

021e7418 retains the exact dispatch body after naming words at 0x688,
0x5a0, 0x598 and 0x490 and replacing 022cd318 byte 1 with selection
byte 25. Check all 256 step values at five counts with no eligible
trigger, preserving all adjacent bytes. This does not certify callees.

021e72a8 remains OPEN. All 561 count/first-match combinations through
32 passed, including multiple matches. EUR scans up to the primary
count at 021e7364 and uses the same secondary base. Above 32 the
selective copy could overwrite a pending entry. The port stops before
that operation. The insertion path 021e2e80 also remains open pending
evidence of real counts and transition behavior. No guard was changed.

### Attack choices and change detection

review-actions ms2515, Linux and Wine. The EUR 022cd3f4 battle object
contains the 68-byte snapshot at +0xec, with separately exported copy and
count vectors at +0xf4 and +0x108. Check all three addresses, then write
through the two vector names and read through the snapshot. Build card
words from packed bits 13 and 22..29, with unrelated high bits set. Bits
13..14 of each record supply its count. The copy comparison short-circuits
before lookup, so the saved key and live key must agree at the count read.

Both sides, 256 valid record indices and four counts gave 2048 paired
snapshots per ABI, comparing all 17 words in guarded local and global
destinations. For each of five targets verify changed copy, changed count,
an adjacent count, direct attack and attacker changes. The alternating
empty and ordinary slots verify the five eligibility results only in this
domain. The separate CanAttackMonster rule audit stays open.

### Differential slot reads for eligibility and control

Run bash tests/review_attack_rules.sh with WINCC and the EUR ROM. The previous
interrupted run left just the two ELF comparison objects. The driver needed
pc/duel.h explicitly because -I. also contains the older duel.h. No changes
to production. The offline driver renames both original functions and
removes one narrowing cast before byte-pointer addition in the attack scan.
The control unit only gains a fallthrough comment. Both use the same linked
providers and storage as the native units.

The 0x868 player stride and 20-byte slot stride give slot fields at player
offsets 0x30, 0x36, 0x38, 0x3a, 0x3c and 0x40. Effect nodes start at
0x14e4, stride eight. The four EUR pointer walks start on the first
opposing slot and advance once per iteration. The corresponding native
subscripts i, j, k and l preserve those reads. The controller's chained
effect lookup preserves pair, low kind nibble, value and next.

ms2516 passed Linux and Wine. Per ABI 123200 eligibility and 64000 controller
queries agreed in return value and the complete Ov002Duel after each pair.
Cases include both sides, all five positions, both modes, empty targets,
activity and suppression bits, linked nodes 1 and 255 and five effect kinds.
This isolates the two caller adaptations, not the shared providers or every
possible combination of cards.

### Five departure and effect-list callers

Run bash tests/review_departures.sh with WINCC and the EUR ROM. The separate
test links four renamed original units unchanged. The fifth uses 32-bit
unsigned int for ARM long bitfields and parentheses around the existing !
operand to preserve precedence under strict Clang diagnostics. Its object
is 20 bytes and the event passed by value is four bytes. DepartureEvent
preserves the nine-bit copy, side, four-bit slot, flags 14..18, four-bit
kind and bit 23. The two battle slots and the field slot array use the
same 20-byte stride. The head halfword at +10 indexes eight-byte nodes.
The callback reads pair as low player byte and high row byte, kind in
the low nibble, and the same packed context.

ms2521 passed both native ABIs. Compare duel, battle, both trigger queues,
command queue, request and result for 1920 battle-buffer cases, 3840
destroyed-monster cases, 34560 slot departures and 3840 node callbacks.
Empty and nonempty command queues occur for each producer. With zero LP
the callback never inserted a trigger. The final fixture uses 8000 LP
and requires 20 successful insertions. For 1024 walks over lengths 0..255,
clear next during visitation and verify early stop, visit order and the
returned node address. The successor must be read before the callback.

These comparisons exercise the binary call boundary with shared providers,
not every dependent departure, activation or trigger. The temporary EUR
objects never enter the game archive. No production changes.

### Hand events and slot flags

The same differential driver now includes the EUR hand caller with
a fallthrough comment and flag caller with its implicit unsigned
comparison made explicit. Both compare full state and queue contents.
The hand side is card bit 13, the player field on PC. Index bits 22..29
and owner give the low nine bits of the event. The original zeroed
word is read via memcpy in the native version. Preserve the 14a5 to
16f9 fallthrough. ms2522 passed both ABIs for all 26 named switch IDs
plus a default, both owners and players, hand positions 0 and 79,
three modes, activation, enabled, removal and command flags. Of
5184 cases, 2384 queued primary triggers. For the flag caller, 3072
combinations exercise both sides, 12 slots, 32 bits and all old/new
boolean pairs. Check neighboring bits and require exactly one command
on a change and none otherwise. These are storage boundary tests, not
a claim that 80 cards occur in a normal hand.

### Dependent departures

review_departures.sh ms2523 compared 23936 paired inputs per ABI,
including all 33 IDs in the original switch, one default, two players,
11 field slots and 32 mode combinations. The EUR comparison unit
uses the provider's u16 card-ID declaration and a fallthrough comment.
The 13-bit source ID fits this parameter. Full duel, battle, event and
command states agreed. 17892 inputs produced commands, 6140 more than
one. The initial slot is already leaving, as in the actual caller.
Include a return link and a second edge through the last node.

The old link view read only the pair and kind nibble at the start of
each eight-byte record. 021b43a4 only reads those two fields and never
stores the argument. Its native local input therefore needs neither
the rest of the node nor the address of the original slot. The next
link is still read after the predicate, before recursively enqueueing
the departure. These comparisons use common downstream providers and
do not assert that every conditional branch fires for each ID.

### Departure effect dispatcher

review_departures.sh ms2525 uses a renamed copy of 021d9828 with the
existing unsigned equality conversions made explicit, breaks on their own
lines and fallthrough comments. Compared the normalized test unit with EUR
and checked that all 135 original switch IDs occur in order in the native
implementation. Packed event and slot contracts are shared with the
previous tests. Battle +0x70 selects a side by packed key, +0x50 with
stride 56 is its type. Duel +0x1cec and +0x1cf8 are turn and phase.
Counts at player +12/+20 index the hand and grave, not the deck. Check
the second and final records at capacities 80 and 110 and two-node
value chains including index 255.

Both ABIs matched for 40 combinations per ID, with kinds 11/13/14/15.
The 1459 IDs with nonzero EUR mapping gave 58360 paired states including
901 nonempty primary lists and 6252 nonempty command queues. The other
63240 pairs are explicitly synthetic, including 58 of the 135 switch
IDs that have no distinct EUR row. Compared duel, battle, queue and
event states, not all downstream callbacks or DS playthroughs. No test
source rewriting occurs in the production build.

### Two janken coin sets

Run `python3 -B tests/review_coins.py` from native with WINCC set.
At 021cd7dc all six loops advance the view by one CoinSet per side.
For i = 0,1 the EUR address is owner + offsetof(coins) + i*sizeof(CoinSet).
The host indexes the actual array and never forms a shifted Janken pointer.
The script checks both bounds, both increment orders and all thirteen
member accesses. The only other change removes a redundant negative
test under a nonzero signed result with no intervening call or assignment.
Production flags, same path, debug info off, identical ELF and COFF
(including relocations, only COFF timestamp normalized). This establishes
the view and branch adaptation, not parity of the sprite backend.

### NPC deck table and preview

Run `bash tests/review_person.sh "$rom"` with WINCC and Wine configured.
Both archives match all 1,392 bytes at 020b4d60 and all 184 at 020b4b1c
from the private decompressed ARM9. Test-only arrays back the original
EUR selector. All 96 duelist IDs map into 87 rows, covering each one.
Duelist_ChooseDeck uses func_02011a94 and Ov019_DrawInfo uses phase minus
one after the same person mapping. Both column computations agree in 0..45
and stay within eight cells. The 31 negative cells reference lists 1..27
with enough elements for fixed offsets, including three for list 21.
The walk consumes exactly 92 halfwords including the empty leading list.

Linux and Wine each matched 1,068,120 calls over all cells, chapters 0..45,
parts 0..9, both preview values and seeds 0..15 for list cells. The 161,728
RNG changes each advanced by exactly one EUR LCG step. No preview changed
the seed. This compares isolated callers' input domains including synthetic
combinations and checks the memcpy views and guards, not menu rendering.

### Upper bound for the map's NPC selection

`python3 -B tests/review_schedule.py "$rom"` measures the overlap of
inclusive EUR schedule intervals. For each of eight phases it covers both
weekday classes, 16 time slots, all 95 NPCs and all 21 categories requested
by Area_PlaceAllDuelists via Area_PlaceDuelists. Occupancy increases only at
an interval start. Even without excluding disabled characters, spirits or
story-gated rows the phase maxima are 4,4,6,6,6,7,8,9. The 16-entry check
cannot fire for these schedules. Independent EUR types plus the same guard
and an unused parameter annotation produce identical ELF and timestamp-
normalized COFF with native compile flags and debug disabled. This proof
does not apply to the unrelated 32/48 duel trigger capacity discrepancy.

### Place, portrait and button owners

Run `python3 -B tests/review_sprite_owners.py "$rom"` with WINCC set.
Five callers, ten equal objects with the same production flags and debug
disabled. The comparison uses the existing non-affine cell contract and
checks the three distinct indices and orders before folding the loop.
Overlay 19 has four physical ten-byte buttons at 021b5ba0. The highlight
runs for positive selection only. GO and BACK toggle as 3 minus selection,
so the old indices 1 and 0 mean GoButton[0] and BackButton respectively.
All four records match ROM bytes.

The four SpriteSet_Load calls keep the owner and destinations. The map
caller in VIEW_AREA uses areas 1..5. Overlay 11 at 021d3138 has twenty
pointers, including the separately named north row at 021d3178. Its five
animation counts are 4,8,6,6,4 against capacity eight. All 96 Bustup banks
contain 18 sequences against 19 slots. For portraits the EUR negative
size disables SpriteFile_SendPalette (s4 > 0), represented by zero in
pc_load_cell_set. The explicit subsequent palette loads remain in place.
These are caller proofs on the valid input domain. The native helper skips
the temporary palette load and release on that path. No inference about
transfer timing, transient allocations, or final pixel equality.

### Restore card language initialization order

The closet and PDA now reproduce both EUR source files with only
CardData_SetWork(array) replaced by pc_bind_card_tables(&typedOwner).
CardData_Load sets language after releasing old tables and loading three
language-independent resources. Both extra pre-load writes were removed.

Before and after, rebuild title-run from tests/title.mk on both targets
and run tests/closet.py and tests/pda_records.py from a fresh resource
directory with a disposable copy of the same post-puzzle device. Local
runs review-menus-before.4yEXKn and review-menus-after.QeZPSe compared
780 closet rows and 265 PDA rows per platform including return to the
dorm, preview, undo, R and disabled Go. All four 256 KiB output devices
are unchanged. Identical full RGB555 streams before/after for 1,757
closet pairs on Linux and Wine plus 1,057 PDA pairs on Linux. PDA Wine
records screen hashes only. These are native regressions, not new DS
captures or a physical Windows run.

### Texture manager reset and release verification

Build tests/review_vram.c with tests/gfd.c and tests/frame_vram_test.c
against each direct libgxpc.a (-I. -Ipc -DGX_DIRECT -O2 -Wall -Wextra
-Werror -fno-strict-aliasing). Both Linux and Wine passed the existing
allocator checks followed by all 65,536 stored counts and all 32 masks
of half-size banks. Compare 120 bytes after every call, including distinct
untouched words. Counts above four are synthetic, not hardware configurations.

8e70d6407 clean8e70.QjuI2q had finished all 5,399 objects without Python.
The initial stripped links differed only at byte 129 (PE timestamp).
Re-linking both sets with pc/release.mk and SOURCE_DATE_EPOCH=1798449776
gave identical SHA256 fcc27fa0bf66cc2aeb992b7978e40b9544cefe6c6c8832f0eaf2f1713a106ed0.
Wine --play smoke8e70.rNH7ys on the release matched all 1,692 frames of
the previous window input and scene trace and the test backup. No physical
Windows or sound output test. Prior private executable retained.

### Encounter preparation, duel return and script handoff

Run tests/review_story_fields.py from native with WINCC set. Build
tests/review_story_fields.c as a direct test on both targets (-DGX_DIRECT
-I. -Ipc -I../include -I../libs/nitro/include, corresponding libgxpc.a
and -lm). The raw word masks are checked against the entire save after
each field write on 256 byte patterns, including the met bit for every
duelist ID 1..95. GetSystemWork is gSave + 12. The script record starts
at system offset 0x810 and remains 32 bytes. Check the queued pointer
survives one take, cannot be taken twice and clears only the old reference.
The only caller of HandleDuelEnd passes that same owner. The preparation
thunk ignores its pointer. The high 32 bits of the unsigned 64-bit state
already fit u32 before the 64-bit multiply by 101.

Rebinding those accesses, six script pointer stores and provider signatures
in the EUR bodies gives six equal ELF/COFF comparisons, including the
original reward branches and encounter roll. The postduel regression
(ms2530) also passed 456 EUR payload fingerprints and 408 empty lookups
per target including 32 gift scripts. Domain assumes a free pending slot
and valid encounter state. This does not replay every campaign encounter.

### Restore LC foreground, shadow and tile write extent

Run `python3 -B tests/review_ink.py "$rom"` with WINCC and Wine configured.
The offline comparator compiles the three original wrappers, both glyph
selectors and both packed-word blitters with host pointers, bounded
unaligned reads and defined ARM shifts. Text layout and sheets are shared.
The real ARM9 verifies the conditional loads at 02002c68/70 and 0200301c/28
and two different branches at 02002c8c and 02003044. The initial test
requested an absent proportional 16-pixel font. Only the eight LC sheets
are needed here.

Each platform initially differed on 1,500 outlined and 2,560 shadow rows
of 5,120 each. A@3B changes the context ink during layout. Restore the
initial foreground for the last pass and select shadow independently.
The remaining 112 outline differences included Japanese 8px glyphs. The
EUR short row path writes only two tiles even when the widened bits
would reach a third. Restoring that limit removes all differences.
Expanded to all ten controls, 4 sizes, 8 alignments, 16 colour pairs,
Latin and Japanese layouts, mixed text, newlines and nonzero backgrounds.
All 84,480 comparisons per target matched tiles, state and colours.

review-texts ms2533 passed. Production test entries ink.FzFN0P used
the saved independent EUR recordings with unmodified inputs and separate
device copies. All four native RGB555 streams match the pre-fix replays.
Continue remains 1193/1195 pairs, final tournament 6188/8057, combat
1850/1880 with first state gap at 6972. No visual improvement claimed
on these routes. The colour fixes were observed in the focused tests.

### Japanese reading annotations

tests/review_ink.py additionally compiles the EUR ruby parser with typed
pointers and the EUR LC blitter. Compare all 1460 card name rows (991
annotated) on Linux and Wine at the real 64 x 3 tile destination, including
the destructively split name, state, cursor and pixels. Use the same input
address each time. The first attempt used different addresses, mismatching
the retained rest pointer for ID 4006 despite equal pixels. The native
4096-byte prefix matches the full LC08 font prefix. The test shares the
base glyph and layout services and covers guards on actual EUR data.

Clean f7e6a62e5 took 85.717 seconds, 5399 objects, no Python. Release
SHA256 f43c7ad486575e3348168c484d0a145be35619dfc313ac127ab27d0764981db7
matches warm and cold builds. smokef7e6.DHPXSb --play through Wine
matched the previous input/scene trace over four scenes and 1692 frames
with identical backup. Updated build/solo locally after validation and
kept the prior executable.

### Save match window and frame seed

Build tests/review_words.c against both libgxpc.a targets with the
direct flags, run from build/solo with private ROM as first argument.
The full 17-word ARM9 region at 020a991c includes the LCG code, masks,
a single store at 020a9954 and the same 02102aa0 literal twice. A word,
not an address, is passed from the frame counter. 262,144 writes and
1,048,576 subsequent draws and state checks matched per target.
review-packs ms2534 repeated 5828 sale masks and 30356 comparisons.

For 02094a20 the EUR source is unmodified apart from symbol naming.
Prepend 4096 real bytes to every test array so subtracting the window
before clamping stays in the same allocation. Both calculations select
begin + max(0,position-4096). Compare lengths and distances including
untouched sentinels, overlapping runs and ties, 0..8192 positions and
eight lengths across five patterns. 327720 comparisons including
189360 matches per platform. This concerns compression, not the whole
save protocol.

### Restore image owner sequencing

The historical tables-images pass retained the owner in RBX across
File_Load only on Linux. Restore the original temporary as a real pointer
before assigning through picture_slot. This makes the lookup follow the
load explicitly even if a future provider changes the binding.
The existing tests/review_tables.py rewrite applied to the complete EUR
body in card_readers.c now gives equal/equal instead of relocations/equal
in the historical machine snapshot. ELF 4a92343a4000, COFF c9abaf69a252
using review_objects.build and compare. No observed game regression was
attributed to the prior code. review-store-owners ms2535 on Linux and
Wine passed three independent owners, nine loads and 25 read-only cycles
using recipes920.bin and ref920/store.bin.

### Duel bank at e917c7e61

Run python3 -B tests/review_duel_bank.py build/new-directory with WINCC set. Clang AST found 172 typed member occurrences (24 fields, 31 of 36 bodies); both targets checked offset and width for those fields. Five indirect cases have no such witness. These are partial checks only.

Only 02263b54 and 02267f90 had identical complete EUR substitution objects on both targets. The other 34 failed compilation of the substitution and stay open. Time for the 36 comparisons including AST and static checks: 11.1 s.

* 02263b54 uses player stride 0x868, slot origin 0x30, stride 20, active +8, flags +16. The original shifts select bits 22..29 and 13. tests/review_duel_bank.c linked to each direct archive checks these bits with all 512 combinations across both players and all twelve distinct slots, including adjacent active and flags sentinels. Both 12288/12288.
* 02267f90 uses int turnPlayer at 0x1cec and unsigned unk1d24 at 0x1d24. XOR already converts the former and the signed player operand of equality to unsigned. Only that comparison cast and parameter names were adjusted in the original nested conditions. Short circuit and callee unchanged.
* review-ai_rows, review-scores and review-hand_rows passed Linux and Wine, including 12288 AI field checks, 40960 hand reads and 2918 hand rows each. No claim of DS visual equivalence.

### Slot consumers at 6ca92d955

Extended the same 36-body comparison (11.11 seconds). Five complete dual object matches including the previous two, 31 substitution diagnostics remain open. No change to production code.

* 021bdde0 addresses 022cf1a4/a8/ac select active, counter and flags at offsets 8/12/16 within the same slot. Preserve both loads of flags across calls, signedness and switch fallthrough. The packed-card fixture now also distinguishes all 12288 counter values.
* 021f8fc0 and StartManticoreOfDarkness use selection words at 022d016c+d70/d74/d78. The DS side word is a player index even where declared void pointer. Hand offset 0x120 plus 0x1d2 four-byte words gives the DS player stride 0x868. Guarded live range is 80 hand cards. The test visits every index on both sides, distinguishing id, player and copy. Filters 022107b4 and 021f8a14 round-trip for kind 7 and reject kind 9.
* The first Manticore projection reread the side word and differed on COFF by one bank reference. The second takes nonvolatile side/index locals immediately after the successful pick with no call or write before either consumer. Complete ELF and COFF now identical including relocation positions. review-providers passed both builds (31 filters, 14 dispatches, 1725 rendered prompts). This proves the host representation adaptation, not every card sequence.

### Slot pair ABI (outside the original residual count)

The 02253bec and 02267644 differential runs diverged on IDs 1ad6 and 1ad7 in 78 and 91 cases. 021b3958 returns u16. Native GCC put ffffffff in eax on a miss while callers 021fffa8 and 0220db18 compared the full register to 0000ffff. The third caller (battle damage) already used the right return type. All now include one host declaration. The activation bodies are unchanged.

Run python3 -B tests/review_slot_pair.py "$rom" after building both archives. The oracle checks LDRH, the failure literal and the three calls and comparisons in EUR overlay 2. Empty chains, unrelated nodes, last-node hits with zero and nonzero pairs, both players, five slots and both cards: Linux went from 80 failures in 160 checks to zero. Wine stayed at zero. The shared duel test now gives identical state on both targets. Also passed review-providers, review-ai_rows, review-hand_rows and review-scores.

### Slot scans, behavioural evidence only

Four differing object pairs required separate control-flow review. Run tests/review_duel_bank.py first, then bash tests/review_slot_scan.sh "$rom" build/new-directory. Each comparison replaces four objects with the EUR bodies projected onto the tested slot views. All other providers come from the game archive. No simulated callbacks. Two native archives and two projected runs agreed byte-for-byte on the result, duel state, event lists and command queue (94,714,880 bytes per trace). The cases are synthetic, not a DS replay.

* 02253bec: monster bounds 0..4 and spell bounds 5..9 give first through first+4. Both visit turn player first, then the opposite side. The two flag bits reduce to mask 6; shift the side as unsigned, slot never exceeds nine. 1525 flag commands, 1074 accepted triggers.
* 02253d2c: test bit 5 then counter limit, enqueue before the skip check and reread bit 6. Advancing two field cursors by 20 gives the same slot for id, active and flags. Both traverse 2x5 positions. 1658 commands including 353 effects and 695 counter changes.
* 0225490c: 0x94=0x30+5*20 and 0x64+0x38=0x94+8. Both views traverse slots 5..9, preserving the counter read after queueing. 27795 commands, 1677 positive returns.
* 02267644: the loop reads the current unsigned scanIndex on entry and after each increment. The same twelve IDs, same first active hit and same index increment before either loop exit. Tested indices 0..7, 295 accepted triggers. All four scans had 2080 inputs each.

Regression at 5fa5e7ff2: fresh archive built 5399 Win64 objects with empty caches in 87.379 seconds. No Python. Cold and warm PE identical at fixed epoch. Wine --play 1692 frames, four scenes, same trace and backup (audio disabled). Unchanged prior RGB555 output on both platforms. DS pairs 1193/1195 and 6188/8057, combat states 1850/1880, first mismatch 6972. Physical Windows untested.

### Union pair ABI

The earlier overlay inventory also showed mixed return declarations for 021b39c4. Five of eight canonical consumers declared int. All eight now include slot_pair.h. The two pair providers have ten distinct importing units and eleven calls in ARM. The ROM checks verify three shift pairs and five literal comparisons for Union plus zero extension on success and a 65535 literal on failure. The archive import list matches the header dependency set on each platform.

The C harness exercises both sides, five field positions, node kinds 9..12, absent chains, a non-Union card and inactive/active Union 5552 at the last node. Check both lookup modes. In callers 02205d70, 021e7918 and 021e8fcc, Linux failed 120 of 160 each before this change and zero afterwards. Wine stayed at zero. No edits to game rules or DS sources. The remaining consumers are covered by interface checks, not individual behavioural tests. These issues lie outside the 1627 residual ledger.

### Target reader and parity at 788a796e1

review_slot_abi.py found the same 133 importing units on Linux and Windows. One excluded unit remained out of scope. Three Clang batches of 44 (Win64 frontend) found 128 unsigned short declarations and four int declarations. TargetsOneMonsterSlot, CanActivateBigBurn, AiRepliesWithFormationUnion and AiRepliesWithRareMetalmorph consume only the low 16 bits via conversion or masks. This does not establish C prototype compatibility; the mismatch remains open. review_target_ring.c linked directly against both archives passed 393216 reads per target. It checks all packed words, five local positions and wrap through all 128 shared entries. No ledger credit.

Cold build 101.079 s in parallel with frame replay, 5399 objects, no Python. Warm and cold SHA256 2af78bdd468f1affbe17b6a293eef3d2812a6b82a90cb833d40204675cc47fc7 at fixed source epoch. Wine --play 1692 frames, four scenes, unchanged test backup. Unchanged 8320 scan results and four RGB555 streams. Same DS differences as at 5fa5e7ff2.

### Prompt argument and callback contracts

Five complete dual matches using tests/review_prompt_project.py. Its negative controls change one used buffer per function to sixteen bytes; each is refused. The checks bind keys 13,24,39,45 and 4b (hex), existing stack strings and data arguments separately. Time Wizard expands two names successively, then uses the original mode 1 and option 0. Formation Union passes a card name pointer. 021f52f0 keeps the 512-byte buffer and the typed fit adapter forwarding all three arguments to 021ea390. 02210810 uses the registered kind-7 filter. Chosen One uses the same filter reference 0221beac for kinds 7 and 9; the selected name and returned hand pointer no longer pass through an int. Both original and adapted discard loops preserve the selected index.

tests/review_prompt_data.c linked against each direct archive: 22020 substitutions in five EUR languages, up to 120 bytes, plus filter round trips and an invalid kind. review-handfilters, review-domains and review-providers passed on both platforms. This verifies the localized providers and object-level adaptations; full duel play with each card remains unverified.

### CPU attack choices (choice-views)

Offline tests/review_ai_choice.py places each original body into its own PC context.
Use the 44-byte records after 022cd524+20, preserving unsigned counter comparisons,
both side aliases at 022cd3f4+44, the two damage records and the eight words at
022cd71c. Copying these disjoint 32-byte records by assignment has the same
destination-first contract as 0229cd70. Damage additions compare in the domain of
representable duel totals. tests/review_ai_choice.c stamps offsets on all records
and reads both aliases, all eight words and both slot-5 windows on Linux and Wine.

Initially 8/10 equal objects. 02284324 cached ATK across card lookup and position
checks. Restored EUR reads through the original row, now 10/10 identical including
relocations. This restores evaluation order without claiming an observed change of
target. Per ABI review-ai_stats, review-scores and review-ai_rows passed including
19,200 attack predicates. Four title replay RGB555 streams stayed byte-identical.
EUR still matches 1193/1195 and 6188/8057 pairs, combat 1850/1880 (first delta 6972).
These are native-context proofs, not full ARM or animation equivalence.

### Battle state and field columns (battle-queue)

Run PYTHONPATH=. python3 -B tests/review_damage.py build/NEW "$ROM" from native.
The private EUR instructions at 021ab934, 021ab9b0 and 021ab9e8 confirm the
post-loop read for effect 1930 uses 022cd420 + 2*56 = 022cd490. That is the
first damage amount. The PC accesses that word directly without indexing beyond
the participants. Both native projections compare the same 32 bits for equality.
For direct attacks, the five opposing spell slots start at 0x94, with opposite
columns 4-i and 9-i on legal monster indices. For both queue readers the current
halfwords are at 0,2,4,6 and active/next at 80c/810. A full Loc word is packed
from 1+5+8+1+1 assigned bits. Copy ids use the low 13 record bits, player bit 13,
index bits 22..29, mode bits 15..16. Grave count uses signed subtraction.

All eight ELF/COFF comparisons equal. Wrong damage, column, status and queue
fields rejected on each ABI. The shared runner also rechecked the five choice
functions. tests/review_damage.c linked to both game archives checks 110 columns,
20 redirects, 10 saved slots and 6 fallback copies per platform. Initial fixture
lacked card data and crashed at Card_GetData. Load EUR tables before testing.
These checks do not cover every effect or prove the whole duel.

### Resource ABI survey at 442543033

228 open, first distinguishing change: 80 flow, 51 guards, 51 providers,
13 layout, 7 expressions, 13 held, 7 offline exclusions, 4 shared units and
2 special cases. Categories describe triage and can include previously held
scene cases. No attempt to clear those cases.

tests/review_resource_abi.py measures 38 functions touching common video,
resource and script services. Clang identifies 72 direct native references
across 22 functions. The other 16 need helper or missing-call analysis.
For example 96 original operand reads move out of the nine entry bodies.
Both archives have the same 13 operand reader importers. Added those units
and the actual providers to the tests. 47 type checks on 33 units produced
identical objects before/after on each ABI. Both compilers rejected an
integer File_Load return. Seven additional units have no direct reference.
33.23 seconds alongside a cold build. Zero whole functions closed on
this evidence. Static type checks do not prove call order or operands.

Fresh archive build 92.709 seconds, empty Zig caches, 5399 objects, no Python.
Fixed epoch warm/cold PE SHA256 d641fc8ce945e2835c6895e90446da7a4a0546a535c9a27d0ef85bb55bdea122.
Wine --play 1692 frames, four scenes, identical window trace and test backup.

### Motion cursor readers (motion-cursors)

tests/review_motion.py "$ROM" compiles the original two bodies in temporary
test units. Adapt frame and slot declarations, signed scale by 16, typed vector
callbacks and one cursor copy at host width. ARM9 pointers at 02022908 and
02022a7c select 020c6894, verified to hold linear and shake in that order.
The second callback ignores its third argument. The six coordinate reads
are shared through destination. Script_GetFrame and operand reads are pure on
valid indices. Skipping those reads for a pending negative duration or moving
the frame read past lookup cannot change state. Both valid callbacks overwrite
all three output coordinates. One stored cursor fits the 12-byte payload.

396 paths and 1638 snapshots per ABI including both modes, immediate, blocking,
asynchronous, busy, cancellation, negative duration, signed endpoints, local
and shared operands. Compare flags including seven neighboring bits, position,
vector, id, return, advancement, frame and cursor identity. Also test a freed slot.
Initial busy fixture issued a new command after completion and rejected its
new cursor on both sides. Stop that trace when the original motion ends.

Domain: valid live items, supported modes, immutable aligned GXS6 script streams.
Among all aligned words across 103 scripts and embedded data, 280 candidate
nonzero-duration motion words with subcommand outside 0..2 all occur inside
printable NUL-delimited EUR asset names, outside script entries and interior
reference targets. Invalid selectors and exhausted pools remain explicit stops.
No claim for malformed data, older packs or all rendered trajectories.
review-script, review-script-state, review-script-pools and review-rotations
passed on both targets including 96 pool lifetimes and 816 reused slots.

### Tutorial picture bounds (lesson-pages)

tests/review_pages.py build/NEW checks the six shared overlay 10/15 providers
and the two bounded copies inserted into the EUR context. All four native object
comparisons identical, all four early-stop controls rejected. tests/review_pages.c
uses the tutorial unit directly for access to private types. Build like review-lesson_scene
with -iquote pc/academy/lessons -iquote pc/list -include game/ov005_local.h
-include pc/display_regs.h, run in build/solo with the EUR ROM.

On each ABI 1236 real pages across six language settings, 1037 shorter than
32 rows. Limit the initial copy to the allocated rows. The remaining map entries
point to blank tile 0. Check all 26 columns and all 32 map rows. Across 104674
single-pixel updates in both directions compare the scroll register to the previous
offset and the resident rows to the actual tiles. The original inclusive prefetch
can read beyond the final row in 53 cases, 18 with a wrapping picture. No wrapped
page displays that row, even at maximum scroll. Short pages have blank map cells
for the bottom margin. The visible span is at most 20 rows and a 12-pixel step
adds at most two, below the 32-row ring capacity. This establishes the host bounds
guards on valid content, not equivalence to bytes outside the EUR allocation.
No frame-level parity claim. review-lesson-scene passed both platforms with
12 cycles, 480 fade steps and 46 puzzle masks.

### Player state gates (script-gates)

tests/review_frame.py build/NEW projects only the typed owner, header words
and clear extent. The seven original loop stores and both switches match the
native memcpy and conditional dispatch byte for byte, 6/6 object comparisons.
Removing the seventh copy or changing a dispatch case fails on both targets.
The 52-byte header and eight DS slots (24+128*12 each) clear 0x30f4 bytes.
The PC uses a 56-byte aligned header and eight (48+128*24) slots.

tests/review_frame.c loads the seven words directly from EUR 020c6878.
Check all formerly poisoned player bytes, frame count and iteration cursor in
states -1 through 3. Updates only in state 1, drawing in 1 and 2, using the
real empty-slot handlers. review-headers also compared 103 roots, 101 F1
headers and 757 part kinds and initial commands against the ROM on both ABIs.
This establishes dispatch, not every command handled by the player.

### Hardware OBJ reservations (oam-reservations)

tests/review_reservations.py "$ROM" checks the nine ARM9 bank fills and four
reservation lengths. The two real display engines previously accepted overlaps,
left ids at zero and cleared the trailing word. Restore independent owner tables,
the shared wrapping 16-bit sequence, and partial success when the second table
is busy. The SDK scans the inclusive range but fills exactly (last-first)*2
bytes, preserving the last entry. Module initialization frees both tables
without rewinding the sequence. Whole-copy mode derives its matrix area from
the slot range. Tests cover hardware engines 0 and 1, legal areas and whole
requests with at least four entries. No third SDK software bank or invalid
underflowing range is exposed by this hardware port.

The two original legacy_sp3 units compile offline with their fill destination
typed as a pointer. On each ABI 405510 calls, 198660 conflicts. Before: 198660
wrong returns and 405510 wrong manager records. After: zero of either, including
the partial failure, boundary probes, sequence wrap and untouched trailing word.
No overlap was demonstrated in a normal campaign. The isolated tree suite
previously requested each independent manager over the last one and failed
at review_list_cells.inc:52. Initialize the module between capacity fixtures.
All prior assertions retained. Both targets passed tree-test, review-lesson-scene,
review-oam, review-blank and review-hud. All four replay streams unchanged.
EUR 1193/1195 and 6188/8057 pairs, combat 1850/1880, first gap 6972.

Release a20778c5a, fixed epoch warm and clean archives match, 5399 Win64
objects without Python, 85.287 seconds with fresh caches. SHA256
8c74749069e7142d9959996e3c564966f9e81d16a635f9c98a46db791e29c8be.
Wine --play, 1692 frames, four scenes, exit 0. Window trace and both
test saves byte-identical to their pre-reservation references.

### Draw and main phase bindings

review_turn_bindings.py checks the real callback wiring and projects the EUR bodies onto
the native phase interfaces. Four ELF/COFF comparisons matched and four changed constants
failed. Draw selection preserves the three outcomes. The reverse search avoids forming
a pointer before the array. review_turn.py also runs the independent switches against the
same providers as the port. Across 2304 fixture states, 448 commands and 242 triggers,
all four 26228736-byte traces match. This covers selected main states, not every game.

The shared QueueDrawCards provider had 32 Linux/Wine differences, exclusively bit 31.
EUR ARM at 021e0898 reads the old stack word, the low index mask at 021e1028 is
511 and writes at 021e0904/14 set bits 9 and 10. PC now clears the remaining bits
of both words by construction. The test checks the source against EUR with only that
initialization and comment, plus 2048 draws including Appropriate active and inactive.
No claim of matching incidental stack data. No change to either platform's RGB555
replays. DS pairs remain 1193/1195 and 6188/8057, combat states 1850/1880.
Provider and AI row regressions passed on both targets.

### Solo queue, grave event and context calls

review_packed_calls.py produced six matching comparisons and rejected six controls.
The queue maps halfword 2 and int 0x80c, with record words at 0 and 2.
0229cd54 returns one in EUR, so the record dereference is unreachable here.
The grave lookup consumes a card address and the event initializes its 21 spare bits.
review_packed_calls.c linked against each direct archive and ran 65536 queue kinds
(only active cleared) and 2048 grave return events for card 4007 (both players,
all 512 packed identities, both initiators). The missing-card result is zero and
the original >=0 condition is preserved. These are isolated payload tests.

021facbc retains the actual context for 021f4a84. For the other calls, 0220cdd4
and native 0220b7ac have one input. EUR 0220b7ac, 021ff500 and 021ff3bc ignore
input two. 0220bcdc and 0220ae74 pass it only to 021ff3bc, so pointer truth
preserves the consumed inputs. This is a call contract proof, not a playthrough.

Clean 2b740831f release with empty Zig caches took 84.916 s, 5399 objects, no
Python. Warm and clean SHA256 4232422c11fefb1ddd41028b07daad4f5afc78197244a821d53dfc9dacbaf14f.
Wine --play matched all 1692 input frames, four scenes and both save copies.
The previous local binary is retained under smokedraw.yNuxdn.

### Save and enum domains

review_enum_guards.py matched 10/10 objects and rejected all ten mutations.
Both archives have the same seven importing units for the four bounded APIs.
The 21-byte player name starts at 02105989, and 02105f3c+874 maps to the 32-bit
pack mask at save offset 1864 (hex). The list visits 26 packs. Card_GetPack
is five bits and the other caller excludes zero before subtracting one.
No out-of-range shift is required. The keyboard switch covers all five kinds
and preserves the full BG pointer. The shop sign handles every defined state
after its early return. The activation predicate uses bit zero of the side
halfword and its five cases cover all registered IDs through both forwarders,
direct checks and 0222831c. No equivalence claimed for corrupt enum values.
Both platforms passed review-actions, review-packs (30356 comparisons),
review-catalog (327680 queries) and review-texts (486 localized fingerprints).

### Duel storage sweep and local screen gates

review_shared_views.py measured 38 functions in 32 units, 11.47 s. Clang found
188 references in 32 functions. 41 complete type extents in 29 functions fit
the ELF/COFF ranges with unchanged objects, and the inverted bound failed on
both targets. Three functions had only incomplete arrays, six had no direct
reference. An extent alone proves neither valid indexing nor equivalent logic.

review_busy.py compared all 27 message mode reads (+8 after two widened pointers),
seven field state and three HUD arguments. Both objects matched and rejected the
adjacent-field control. With the original C gate and signed bitfield readers in
separate translation units, 262144 local states and 1024 screen decisions matched
per target. Includes both players, queue activity/count, turn state, selection,
menu modes 12 and 32, all signed nibbles and opposing neighboring bits.
022cd968+300 is the flags word 022cdc68. The four-bit sign extension maps
8..15 to -8..-1. The count helper retains the original short-circuit and adds
the same Boolean before comparison. Only solo was run. No remote session tested.
These three closures use the independent field or body proofs above.

### Summon and flip payloads

review_summon_words.py rebinds the EUR phase byte to the owning selection,
retains full list pointers for 022862cc, and maps the 11-word stats output
and fusion fields by offset. Matched 8/8 ELF and COFF comparisons. The eight
wrong-field, ID and threshold controls failed. The original slot row starts
at +30 with value at +6 (hex), so 022cf1a2 is its halfword, not the card ID.
The low nine bits of the union key select the same physical copy.

review_summon_words.c on both archives checks the final phase word at +24
and fusion count/value at +6a4/+6a8 hex. All 1048576 twenty-bit payloads
matched the integer encoding with spare bits cleared. 327680 cases used the
actual 022768b4 phase 4 for both players and five monster slots, with phase
continuation already complete. All emitted the expected reaction and preserved
adjacent state bytes. This is not exhaustive gameplay or a Dark Zane replay.

pc.mk test-entry and test-entry-windows passed. The fixed entry fixture reached
draw 354, summon 584, AI 1501, target 2500, damage 2715 and resumed at 2960
on both, with 8000/8000 LP after equal attack and defense.

### Keyboard, closet and duel preparation

review_local_views.py found 6/6 matching objects, with six rejected mutations.
The ten keyboard buttons and 20-byte key/palette object match the private EUR
overlay bytes on both targets. Return is element five. The four constant
colours are read only by PulseColours. The solo setup compares fourteen
32-bit field offsets and the deck selection call. Both control values are one.

The closet's second rectangle writes at x=44 on a 512-pixel layer, equivalent
to x=12 at map base +2048. review_spirit_window.c calls the original window
through its native providers for all 16 spirit choices, French text, checking
288 cells from the private BGDT and 1760 untouched cells per choice on Linux
and Wine. Initial fixture lacked display_regs.h and faulted at a DS register
write. Using the same two platform includes as the closet units fixed the
fixture. No production change. This comparison covers BG2, not text pixels.

### Release of deferred palette and archive owners

review_ownership_views.py verifies the original release order and the native
model prefix and union aliases, then accounts for each extra retain in
card_model.c. Four object comparisons matched and four controls failed.
review_archive_refs.c and review_cancellation.c link together with libgxpc.a.
Across all 64 choices of three retained owners or null for each archive slot,
including aliases, caller-owned bytes remained live and returned to baseline
after the last release. Both targets also passed 570 cancellations before
palette upload, replacement before upload and repeated release. The other
portrait remained pending and its final palette agreed byte for byte.
This explicitly tests the extra cancellation behavior. review-portraits
verified 570 normal uploads against private data. review-materials passed
including 96 constructors and 32 matrix slots.

### Island initialization and room lifetime

review_scene_owners.py verified the six path entries of overlay 12 and matched
six objects with six negative controls rejected. The port loads the ROM tables
before the map step and uses the common four-byte-aligned scene allocator.
review-map_rows and review-grid passed on Linux and Wine including 25 routes,
28 reversed sections, 81920 colour checks and blocked and open paths.

review_room_life.c uses the real local SDAT driver during room startup. On
both targets all six languages returned to baseline with a pending portrait,
including the script, window and fonts started by Ov012_StartRoom. The unused
path still occupies offset 50 hex in its owner. The 36 VIEW_MAP path loads
are isolated probes, not a claim that the campaign selects that dormant view.
The bounds checks cover all six original table entries.

### Phase strip and life change display

review_phase_bar.py compiles the original routines separately for the tests.
The private EUR path literals lead to six 1024-byte frames in each OBJD.
Phase 7 clears the selection, 6 has no resource and is outside this proof.
Both direct archives agreed with the original on 588 phase transitions,
comparing all five state words and both OBJ banks. Four save layouts with
opposite neighboring bits, both selectors -1..6 and selection priority gave
512 full OAM comparisons. Sixty life change cases checked HUD bytes, OBJ,
palettes, transfer and no-transfer controls and three effect statuses.
The same native driver handled both callers. No audio sample parity claim.
The unchanged resource tests passed on Linux and Wine including 24 transfers
and 120 touch checks. Both still report the documented missing animation
e0009_back_mdlanm.bin. No replacement was added.

### Field register steps and descriptor consumers

Run tests/review_field_steps.py ROM OUTPUT with WINCC and the prepared solo directory.
For 022a4a30 and 022a4ed8 the four indexed sequence words, save view and sub-engine
register bindings yield four matching object comparisons across ELF and COFF.
Changing the 32 or 48 boundary fails the comparison. For the other three
initializers, independent EUR bodies decode the low layer nibble, extended bit
and slot bits 14–16 into native descriptors. The six filename pointers are checked
against overlay 2 including the duplicate. On each ABI 48 cases change display
memory and match across all 1,255,424 captured bytes, owner fields and live
allocation totals. The comparison shares the graphics backend and does not
establish hardware pixel parity.

### Two-layer field maps and shared registers

After eac8ca51c the 185 open cases split into 65 control flow, 44 guards,
35 providers, 10 layouts, five expressions and 26 reserved or exceptional
cases. This classifies the first diagnostic only. tests/review_registers.py
OUTPUT checks all 35 scene2d register addresses, alignment, pointer types and
full-bank write footprints against the linked bank on Linux and Win64.
A wrong width fails compilation and the opposite display bank fails execution.
This contract alone closes no caller.

tests/review_field_steps.py now adds 400 cases per ABI via review_map_layers.py.
The independent EUR body uses all 49 overlay name pointers and format strings
read from the image, the original split copies, clears at indices 768–770
and signed row and column arithmetic. All four layouts, selectors 0 through
49 and spell values 0 and 4336 match the production loop and inner upload
in the same six banks. The packed descriptors use the tested bounded map
output API in both versions. Existing field_map.inc separately checks
individual cells, palette and tile payloads. Scope is valid loaded maps
and final state, not I/O failures, transient bus writes or scanout.

### Field captions

Run tests/review_captions.py ROM OUTPUT with WINCC. The two original EUR
loops share native font and card services with the extracted caption helper.
The only caller in field_status.c selects zone types 12–15, so the low byte
of the negative lookup key is 10–17 and cannot carry. Card IDs carry colour
selectors 0, 2 or 3, distinct from the native dialog sentinel. The fixture
checks both players' four count fields, selection and repeat, four layouts,
six languages and card indices 1–1459. Per ABI 43,448 paired calls (3,264
at positive scroll offsets) matched eight owner words, text state, ink,
8 KiB of tiles and 2 KiB of map, including a complete scroll period and
clear. A nonblank caption is required. This tests caption logic, not the
underlying font rasterizer against a DS frame.

### Chain mark entry points

tests/field_marks.inc now also calls the production menu wrappers. The original
022a8084 low bit and five-bit kind occupy a halfword at 0x5c4 + 2*n;
022a8190 decrements without erasing. Both share the layer 9 upload at
0xb980, palette -1, then effect 0x36. On each ABI 4,096 calls check
the entire owner at each step, both sides, 32 kinds and all 16 valid depths.
Each of 2,048 accepted operations produced a finite PCM span via the real
archive and driver. Rejected counts produced no samples or state change.
The existing observer checks sound arguments and the extracted tiles.
An initial test lacked SDAT initialization and aborted; the fixture now
attaches and detaches the real driver. Both resource suites passed, with
the known missing e0009 animation. These are valid-depth tests of the
display stack only, not a proof of maximum engine depth or DS sound fidelity.

### Mail picture limits

The EUR sender occupies bits 3–9 at byte four of the six-byte entry.
The native table binding calls CardData_SetWork and the language remains
word zero. On valid list IDs Mail_Get succeeds. Initializing senderX is
inert without a sender. Rebuilding BG0CNT with 0x43 plus bits 2–5 and
8–15 preserves every bit except bit 7, set in both implementations.
SCROLL_Y places the low nine bits at bit 16, including -36.

The original opening copy requests 32 rows regardless of allocation.
Update breaks only after height, allowing one row past the buffer.
tests/tree.c checks exact allocation, owner identity, control words,
all 1,024 map cells, row cache, tile window and control updates. For
72 available messages in six languages with player Test, 425 of 432
are short. Entries beyond the last short row select blank tile 0.
In 2,316 updates all four equal-height requests are likewise unmapped
on both ABIs. The guards prevent invalid reads. Unmapped VRAM bytes
and the unused cache tag need not match EUR. This does not predict
the discarded bytes, cover arbitrary substituted names or prove
hardware pixels for layouts that would wrap an extra row onto the map.

### Shop and credits draws

From native/ with WINCC set, run python3 tests/review_draws.py. Each
strict Linux and Win64/Wine build compared the production units to EUR.
For Ov008_DealCards the EUR displacement is 0x34 times the row plus
0x10 to the pack, with luck at 0x28. The byte view avoids a fictitious
PackShop array. All 26 rows, four rarity selectors, 64 ownership masks,
both opening modes and 256 luck bytes gave 3,407,872 matches per ABI.
The controlled stream forces duplicate retries. Checks cover RNG calls,
shared rarity, hand, full shop and opening page. Lists and ownership
are fixtures, so this does not verify the catalog or RNG provider.

Ov021_DealCards uses the pairs header (020c72f0 in duel_scripts.py)
and native pointers for the six paths at stride 32. The original picker
and shuffle ran with 5 or 1,100 distinct eligible cards, ten cursor
positions, new and existing scripts, and 256 seeds. All 10,240 rounds
per ABI matched complete game state, paths and ordered object, display
and script calls. Script services are observers. Fewer than five distinct
cards cannot complete the EUR picker. The native count guard and failed
script startup remain outside the successful domain.

### Title fade and whirl

Run python3 tests/review_title_fade.py with WINCC. The complete title
unit compiled strictly on both targets. For Ov018_FadeInTitle, EUR
bit fields at offsets 0 and 4096 and native masks agreed over all pairs
of five-bit plane selections, both music branches, 30 timer values and
a fractional final frame. All 63,488 comparisons per ABI matched the
title, both register banks, result and service trace.

Ov018_AddWhirlSprites starts at the sub list base. The EUR capacity
helper and native clamp agree through exhaustion. The reference uses
multiplication for negative fixed-point values. All 132,612 calls per
ABI matched the cursor, count, single tick and complete sprite list
for offsets -256 through 0, 129 cursors and four cell sizes. Independent
integer translation checks the production non-affine emitter. The first
fixture conflicted with SDK prototypes, resolved with private observer
names. Animation, bank lookup, display and sound are observed boundaries.
No claim about resource decoding, rendered frames or audio.

### Academy, map scripts, password and credits

Run python3 tests/review_scene_edges.py ROM from native with WINCC,
both direct archives and the solo resources. Strict complete units
and the following tests passed on Linux and Win64/Wine.

* Six script starts compared the EUR stack, flags and two portraits.
  The native loads of the chapter and reward tables are separate from
  this state. Loaded text, synthetic owned code and text allocations
  returned to the starting group-zero count after release. Academy
  shutdown adds this release after clearing VBlank, before the seven
  shared calls finish. This checks order, not active portrait playback.
* The two background paths belong to a const table. Three times of day
  agree on request bytes, file identity, load order and release.
  All 4,122 six-language mask/page combinations with two to four
  choices agree on the work record and menu arguments. Longest text
  before name substitution was 100 bytes of 132. Other counts leave
  EUR size undefined. No claim that every mask is reachable.
* The Academy update checks 200 arrival and pack cases. The single
  native button forwards its actual address. Pack number is byte 26
  of the event. The map's direct and RUN paths agree in 768 calls
  including movement, window flags and null code. Both scenes consume
  a pending pointer once instead of widening the 32-byte event.
  Preparation and script execution are observers.
* The password initializer compares all I/O, OAM, palettes and VRAM
  in six languages. Consecutive starts in one process differed at
  DISPCNT bit 8. Separate EUR and PC processes with the same sequence
  matched. The reference adopts sprite lists after init for cleanup.
  A stale work declaration is bridged through pc_bind_card_tables.
  Win64 rejected unguarded variable formats. The EUR fixture uses
  bounded formatting after checking all five literal texts for percent
  signs. Each run compares 11,838 dialogs including card names and
  sampled prices against the native maps, tiles, cursor and registers.
* Four password exits compare ordered calls at step 2. Native list
  release follows player shutdown and geometry release follows blackout.
  Six actual launches reached credits. All 24 credits dispatch cases
  match stepped state and return target with observed step handlers
  and real password resource loading. The initial resource run failed
  outside build/solo. No complete campaign or hardware replay.

### Story menus, radar and scene allocations

Run python3 tests/review_story_menu.py ROM and python3 tests/review_radar_heap.py
ROM from native with WINCC. Both targets compiled strictly and passed.

* The button origin has nine bits and the extent eight. Each sum
  fits int and converts to unsigned against the touch coordinate.
  Moving that conversion to the extent in the EUR observer gave
  12,813,312 identical button records across circle, rectangle, maximum
  fields, all touch flags, held/cleared/active and screen edges.
* The menu size is 0 through 2 for the three EUR layouts at 021b56b4.
  Its counter never exceeds four. Keeping address arithmetic in uintptr_t
  in EUR gave matching 16 KiB BG2 windows and story window records in
  1,152 calls with all heading/choice combinations, both tile offsets
  and six languages. The temporary line pointer is excluded. An initial
  font mask lacked the 12-pixel mono font. The fixture uses Academy's 0xc0.
* Background selection stays open. 46,075 paths agreed including
  blackBG at 021b68d0 without format directives. Nonblack kind 1
  fallback can index format 9 or 10 at 021b5764 with too few arguments.
  Reachability is unresolved. The fixture avoids those calls.
* The EUR Sprite field truncates mode to two bits. The two radar calls
  pass 0 and 0x2000 and neither forwards its matrix. Separate players
  on the EUR radar files matched full OAM, cell and playback fields
  for 1,312 pairs including all explicit frames and 256 ticks per
  animation. Both paths use the native emitter.
* The EUR heap visitor and group predicate were compared with native
  group release on all 4,096 assignments of six blocks to four groups.
  Groups 0 through 2 empty even for retained blocks. Group 3 preserves
  size and contents through a second pass. This checks lifetime at
  scene end, not allocator address order or concurrent users.

### Pack opening, cart reset and sprite files

From native run python3 tests/review_pack_scene.py ROM and
python3 tests/review_sprite_banks.py ROM with WINCC. Strict full
units and both paired runs passed on Linux and Win64/Wine.

* The EUR opening call starts header 020f87d8. Word one is nonzero
  and bit zero of word zero already clear. Script_Open clears its slot
  before creating objects. Starting that slot therefore gives the same
  active player and unchanged header. With a background open, 64
  paired starts and closes checked users, slot flags, object count,
  picture value and six no-card path identities.
* The stopped cart reset cannot fire callbacks. The original selects
  valid frame zero twice then enables playback. The host enables it
  after the same controller reset, then applies zero before any tick.
  22,528 paired frames across all 11 steps and 2,048 button masks
  matched sprite/point requests, timer, button mask, pulse palette,
  selected frame, cell, direction and playback state including 956
  resets. These observers do not compare final compositing.
* For 146 NCLR files the independent NitroFS reader found TTLP data
  at 24 and 512 bytes of colors at 40. EUR unpacks the offset into
  a DS pointer. SpriteFile_LoadPalette preserves the offset and
  returns the header plus its owning file. All colors and allocation
  lifetimes agree. Scope excludes WiFi, FriendMenu, CharaMake and
  failed loads.
* For 020296cc the preserved prefix is script state, the position
  copies three words and bits 0/1 enable display. Motion starts inactive
  with ID -1. 256 paired owners checked both engines, all initial
  plane masks, skip flag, NCGR and palette uploads, independent players,
  retention, both release orders and byte balance. The child must
  leave modified OBJ data alone. Scope is the four-track rarity bank.
* 02029d40 stays open. 590 valid fade lifetimes match. A test expecting
  a PALT in every small card failed. Index zero supplies one, but
  1,459 numbered entries each have one OBJD and no PALT. The fixture
  verifies this structure without dereferencing absent data. Whether
  scripts request a fade for those pictures remains unproved.

### Room controls and title lifecycle (room-title)

From native, run tests/review_room_paths.py and tests/review_title_cycle.py
with python3, the EUR image argument and WINCC. Strict full units and
fixtures passed on Linux GCC and Win64 Zig/Wine.

* Ov012_ReadInput and UpdateRoom agree over 6,272 input cases and
  732 updates. Use one-based storage for the EUR lookup (overlay 12
  starts at 021c9d60, table at 021cc108). Check the literal at
  021cc674, script state at three sites, mail delays, buttons and
  sound calls. Corrected the fixture's overlay base and enum types.
* Ov018_InitTitle, RunTitle and FinishTitle agree for 30 lifetimes
  and 15,588 frames per implementation per target. Six languages
  cover new, continue, confirm, cancel and music ending. Separate
  processes compare phase state, observed calls, registers, OAM,
  palettes and selected VRAM snapshots. Check allocator use and
  return to initial live bytes after cleanup. Proxy initializers
  use private names to avoid incompatible SDK declarations.
* Scope is the title decisions with shared PC resource helpers,
  pointer-width adaptation, an independent raw cell lookup and
  explicit reference font/list cleanup. Save, sound and callback
  boundaries are simulated. No actual save is read or erased.

### Solo card focus (focus-stream)

Run python3 tests/review_focus.py from native with WINCC and the solo
duel records. Both full units and the comparison fixture passed strict
GCC on Linux and Zig Win64 under Wine.

* 022b84c0 agrees for 555,008 positions. Cover all side, index and
  spare bits at slots 0 through 15, with all 256 window origins at
  slot 11, including negative remainders for the default coordinates.
* 022b859c and 022b540c agree over 4,702,208 scenarios. Use the real
  slot lookup with interleaved object types. The EUR repeated lookup
  is pure on this stable slot. Observe selected object, short circuit
  order, matrix arguments and every word of the 49-word submission
  against decoded EUR port writes. Include the no-submit branches.
* Drawing is scoped to valid visible kinds 0..2 with populated objects
  and nonnegative hand offsets. The visibility predicates and geometry
  sink are observers, without exercising rasterization or missing objects.

### Solo board requests and focus text (board-calls)

From native run python3 tests/review_board_calls.py with WINCC and the
solo duel records. Full units and fixtures passed strict Linux GCC and
Win64 Zig/Wine after isolating observer names from library symbols.

* 022b809c matches 98,304 requests across modes 0..31, both sides,
  overlapping cards, vacant, closed and live effects. Compare the
  full c54..d4f range after adjusting for native handles, then both
  widened effect slots separately. Observe coordinates and closes.
* 022b52e4 and 022b53c4 match 112,672 paired selections and updates,
  IDs -1..7040. Verify the EUR format fits before reference formatting,
  page key at 0x54, active and repeated selections, request bytes
  through palette, zero remaining handles, lookup and Boolean assignment.
  Text, location, queue and close calls are observed at their boundaries,
  with the real script object lookup and private EUR format.

### Solo focus display switches (focus-view)

From native run python3 tests/review_focus_view.py with WINCC. Strict
full focus units and the paired replay passed Linux GCC and Win64
Zig/Wine. The observer macro was narrowed to call the real Script_Start.

* 0229a414 and 022b5180 agree on 262,144 switches per target. The
  linked storage maps 022d0f2c + c8 and 022d0fe4 + 16 to 022d0ff4.
  Check the view word before callbacks, surrounding bytes, life HUD
  and text ordering, script reuse, shared bit 2, sort and depth flags.
* Redirect the eleven EUR register accesses to host_io. Sweep all
  halfwords of DISP3DCNT, BG2CNT and BG3CNT with live and absent
  handles. Compare all 8192 final bytes, viewport and matrix port
  included. The graphics helpers are argument and order observers.
* Scope is valid script ownership. The focus header at 020ce380 maps
  to index 80. Opening and closing are observed, with real start flags
  and player state verified. No claim for failed allocation, missing
  scripts, intermediate hardware timing or rendered output.

### Overlay 5 list and dialog family (list-dialog)

Run python3 tests/review_tree_rows.py and tests/review_dialog_window.py
from native with the EUR image argument and WINCC. Strict full units
and separate-process comparisons passed Linux GCC and Win64 Zig/Wine.

* DrawTreeList and UpdateTreeList replay 392 draws and 400 updates
  across four BG layers and six languages of mail. Compare row IDs,
  areas, cached line numbers, icon state, BG registers, page, tile bytes,
  scrolling and OAM against raw six-byte cell parts. An initial Win64
  difference was in stale coordinates of unused icons. Seed the entire
  icon array before each paired draw and compare even inactive entries.
  Stop before any EUR backwards ellipsis read outside the text. None
  occurred. Only valid scroll directions and ordinary list widths tested.
* OpenDialog matches 216 windows, both appearances, three button modes,
  three labels and six languages with resident or streamed text. Prove
  OK fits 32 bytes and contains no percent before using a literal %s
  for the reference copy. Compare dialog bytes, registers, palette,
  full VRAM and heap balance. The EUR tile pointer is host-width.

### Solo action panels and menu inputs (menu-events)

Run python3 tests/review_action_panel.py with the EUR image argument,
then python3 tests/review_menu_events.py from native with WINCC. Full
units and fixtures passed strict GCC on Linux and Zig Win64 under Wine.

* 022afcf0 matches 2,372,112 slider inputs, excluding the EUR leading
  owner word. Compare all remaining bytes, both axes, six modes, drag
  limits, presses, releases, off-bar starts, disabled and repeat ticks.
* 022ae2e0 matches the overlay 2 pointer table at 022ca4e4, format at
  022cc764 and independent NTBG tile extraction. Test 11 icons and
  target 11 across three slots, untouched OBJ bytes, palette and heap.
  022af304 matches cache state, affine matrix and ordered six-byte OAM
  entries over 186,624 panels, including compact, inactive, shrink,
  delayed and held states. Label width and cache calls are observed.
* 022a19a8 and 022a1e60 match 524,288 key and 3,145,728 stylus cases
  across eight modes. Include original list and press helper bodies
  with native field offsets, a single choice, calls to sort, refresh,
  entry selection, validation and sound, button state and busy delay.
  Hit tests, slider output and coordinates are controlled inputs.
  No transport, online or multiplayer behavior is covered.

### Solo menu opening, drawing and results (menu-render)

From native run tests/review_menu_start.py and tests/review_result_panel.py
with python3, WINCC and the EUR image argument. Run review_menu_paint.py,
review_menu_strip.py and review_reward_frames.py in the same folder
without the image argument. Strict Linux GCC/G++ and Zig Win64/Wine passed
for the full units and comparisons. Solo suppliers only.

* 0229f9a4 matches 14,854 opens across 16 modes. Compare buttons,
  ordered layout arguments, slider reset, sub BG maps, control words,
  delay and result gates. Limit phase masks to three buttons and card
  keys to 0..255. Link kind fixed to zero, layout callees observed.
* 022a2b2c and 022a2f58 match 765,952 paired frames across 11 modes
  and 17 fade values. Compare focus and button sprite order, six-byte
  attributes, map, scroll, plane and blend decisions. Shared scalar
  sprite packers and controlled button and list positions.
* 022ad7e4 matches 344,064 C++ frames across eight sorts, ordered OBJ
  submissions, pulsing colors and slider calls. The EUR six-icon array
  is sufficient because 021afc6c sets 0400 and 0800 in mutually
  exclusive cases. The latter also clears earlier upper bits. Exclude
  the impossible pair before any writes. Slider drawing is observed.
* 022b1570 and 022b26fc agree on 204 label loads and 417,792 result
  frames. All six languages, streamed and resident labels, no partner
  or any of 16 partners, three ranks. Exact OBJ and palette bytes,
  ordered digits, arrows and label coordinates. Thresholds supplied.
* 022b2048 agrees on 696,320 payout frames including 121,084 added
  continuation rows. Compare save prefix, menu fields, row IDs,
  delay, busy word and ordered award, sound and draw calls. The EUR
  absent-partner pointer is formed only for an existing partner.
  Controlled row count and amount providers, no persistent save I/O.
* 022a215c stays open. The close loops for rows 1 and 8001 supply
  arguments -3 and 32765 on EUR versus only -3 on PC. Both targets
  reproduce this difference with a call recorder. No bit write is
  executed. The first reward uses two rows in draw_row. Index 32765
  would exceed the 16-byte achievement field. A defined equivalent
  side effect for that continuation has not been demonstrated.

### Solo duel scene entry and frame loop (solo-scene)

From native run tests/review_video_puzzle.py, tests/review_board_init.py
and tests/review_duel_steps.py with python3, the EUR image argument and
WINCC. Strict full units and replays passed Linux GCC and Win64 Zig/Wine.

* Puzzle_GetFile agrees for all 50 ARM9 pointers at 020c4f20 up to
  020c4fe8. The first attempted load of puzzle01 failed. The private
  filesystem has no file for indices 0, 1, 20, 29 and 34. Check missing
  resources without requiring a load, and confirm the low halfwords of
  all 45 leaf groups in the puzzle tree match exactly the present set.
* 0229a19c agrees for 12 independent video starts per implementation.
  Compare full register storage, OAM, VRAM and palette, 1460 card marks,
  picture index, 112 object slots, player options and release balance.
  Use host table owners and geometry lifetime on the EUR path.
* 022b5590 and 022b9350 match across 65 scene keys plus fallback,
  six languages and eight variants. 3168 openings compare 69 path
  addresses relative to their owner, display bit, shared script values
  and owner bytes through EUR d10. Observe two successful script starts,
  texture arguments and release of the actual loaded resource.
* 0229a7e8 and 0229a98c match 384 starts and 15120 frame schedules.
  Compare setup copy, 45 puzzle payloads before parsing, injected
  terminator, call order and owner identities, extra-frame cap, early
  completion, timer and music boundary, and real geometry front modes.
  Verify three no-op callees against BX LR in the image. Shared PC
  handles represent the EUR storage. Provider and parser calls are
  observed, not a validation of their interiors or of transport.


### Board nodes and story dispatch

Run review_board_nodes.py and review_story_vm.py from native with the
EUR image and WINCC. Strict full units and paired GCC and Win64/Wine runs.

* 0229d258, 0229d5c0 and 0229ec04 compare all 4096 sine pairs with
  ARM9 at 020bef80, 1047552 node draws and 8388608 offsets per target.
  Cover 31 matrix pairs, 32 angles, 16 views, both faces and fades
  0 through 32. Compare ordered affine, OAM and blend decisions.
  Inject the base position and sweep signed amounts for side and slot.
* Ov000_StepScript compares 28033 call sites from 1137 BSC scripts.
  The 48 used IDs match the sparse port table. IDs 0,15,19,26,37,41
  have no calls in this corpus. Check EUR command and argument tables
  at 021b68ec and 021b6ac4. Compare stack and dispatch on 112132 pairs
  per target including wait, repeat and signed results. Handlers are
  observers. This checks dispatch only.


### Creation and two open solo UI comparisons

Run review_solo_ui.py from native with the EUR image and WINCC. Strict full
units and paired GCC and Win64/Wine runs, assertions enabled on both.

* Ov014_InitPlayer matches on 200 fresh and resumed pairs with all ten
  face and hair choices. Check the sixteen linked paths against overlay
  14 and all expansions against PATH_SIZE. Use %s for the eight fixed
  strings only after excluding format characters. Compare player storage,
  palette reset, four ordered sets, destination identities, offsets, path
  bytes and callback installation. Observe loads synchronously.
* Ov006_MoveSelectedCard remains open. 518400 pairs match for edit,
  tune and side exchange with aligned selections, including empty lists,
  capacity and three-copy limits. Independent cursors matter for related
  popup and copy drag sources (UpdateListInput). For a selected related
  card with empty deck source, EUR requests amount at index -1 while PC
  stops. Intercept before dereference. Need a caller invariant ruling out
  stale or filtered source selections in those paths.
* Ov011_UpdateMap remains open. Sweep steps 0..22, two phases, two views,
  highlight 0..5, timers 0..512 and two returns with frozen observers.
  All other calls and flags agree. Zoom matches on 281124 pairs. PC omits
  283176 area calls and 2052 island calls during unhighlighted zoom out.
  Counts include synthetic combinations. Need EUR BG3 and affine state
  through ChangeView and first highlight to prove hidden writes unobservable.
  Do not invoke the highlight helper with a negative derived index.


### Camera setup and card tracks

Run review_camera_start.py and review_card_tracks.py from native with
WINCC. Strict full units, GCC and Win64/Wine comparisons per target.

* 02023274 compares 8192 IO bytes after each of 256 initializations
  with FIFO idle. Reuse linked graphics helpers, map EUR 0208e4d0 to
  IO, retain the write-only local allocator and check zeroed EUR pool.
  Verify exact PC capacity 1..16 by allocating through first exhaustion
  and releasing before reuse. Scope is successful fresh pools.
* 0202695c compares 16797952 ordered traces. All 16-bit modes and 256
  animation masks, both flag parities with and without high bits and
  seven operand boundaries on active modes. The sole 5f caller ignores
  the constant EUR result. Compare the five distinct target operations.
* 02026d50 compares 12288 detach traces on the primary and both
  replaceable archive slots with all 256 flags, owned and borrowed,
  presence of slot and both tracks. Map 98+4*i to resources[1+i].
  Check remaining references and release of track retains separately
  from the slot. Scope is valid live owners, signed command indices
  -1,0,1. The model member is not a releasable archive.
* 02025f00 stays open for nonempty queue exhaustion as recorded above.
  02025fe4 needs equivalent heap-failure and partial model state for
  missing members. 02026b38 needs a lifetime trace when replacing a
  borrowed slot and on failed pose replacement. EUR releases an old
  slot before borrowing and detaches before opening the new pose.
  PC retains owners and validates the replacement first.


### Solo hand and attack display

Run review_attack_display.py from native with the EUR image and WINCC.
Strict complete units, GCC and Win64/Wine comparisons per target.

* Ov002_CommandCycleHandHighlight and Ov002_CommandAttackDirectly
  compare full queue, side, tick and ordered screen observations.
  9288 hand combinations include 0..128 and unsigned tick boundaries.
  655360 direct attacks compare duel and battle storage, both sides,
  all slots, 512 packed identities, every counter mask, start and
  continuation and both busy outcomes. Only widen the EUR player address.
* 022b9544 matches 3735780 frame pairs. All 54 list references at
  022cce28 have a signed terminator in the first five halfwords.
  Compare relocated PC rows to direct EUR lists, both sides, three
  strengths, absent key and frames -1..32768.
* Ov002_AddToHand matches 393216 pairs with both players, every low
  halfword, varied upper bits, empty ID, token, regular and fusion paths
  and available hand and extra slots. Compare the whole duel and return.
  Verify BL at 021c37c4 and both returns directly in overlay 2. At
  021ba214 the extra count is loaded, incremented in r0 and stored.
  Both pops leave r0 intact. Use this return for the C fallthrough.


### Solo activation and slot masks

Run review_solo_masks.py from native with WINCC. Strict full units,
GCC and Win64/Wine paired runs including the native adapters. Preserve
32-bit high bits using unsigned left shifts on the reference path.

* 02206eb0 compares 4194304 pairs with every location halfword and
  all 32 face-up combinations on both the special and ordinary branch.
  Compare turn, phase gate and exact lookup sequence at CEC and CF8.
* 02216a08 compares 393216 pairs including all five IDs and default,
  both sides and 16 mask positions, all 512 previous copy values,
  bit 2 initially clear and set, full records and ordered effects.
  Pass the actual previous record and widen the owner address.
* 0221e194 compares 270336 pairs across both sides and eleven slots,
  all 512 packed identities, matching and stale copies, zero through
  five zone pairs, both ID paths and mask bit 31. Extend the EUR
  one-element view to the five slots at offset eight in PcTrigger.
  Scope is valid zone pairs, not malformed shifts or a sixth target.


### Round banner, field entry and move effect

Run review_field_banner.py from native with the EUR image and WINCC.
Strict full units and paired GCC and Win64/Wine comparisons per target.

* 022a3b84 and 022a57b8 match on 47616 pairs. For 256 IO seeds
  follow all 114 steps through the handoff to mode two, then probe
  modes 0..11 and six indices. Compare sequence, sound arguments,
  8192 IO bytes, both shadow matrices, opening route, file name,
  tile destinations and release order. Source trigonometry uses ARM9
  020bef80. All six localized names fit the original 32-byte buffer.
  Observe banner and round callbacks at their entry boundaries.
* 022bbcb4 compares 262144 pairs, sweeping every packed source and
  destination halfword by a permutation at four steps. Compare EUR
  bytes through cff with the eight-byte pointer expansion, effect
  flags and both vectors. Check both private paths for all 8192 IDs
  and no format directive in the fixed path before using %s. Inject
  destination coordinates and observe the slot allocation request.


### Remaining field message effects

Run review_scene_effects.py from native with the EUR image and WINCC.
Strict full field_effects.c and paired GCC and Win64/Wine runs.
Compare message bytes 8..d37 with the eight-byte pointer expansion,
return, HUD visibility and ordered effect, camera, lookup and sound
observations. Supply native object handles and matched 16-slot pools.
Check both name formats against overlay 2 and the five IDs at 022ccc48.

* 022bb294, 022bc4fc and 022bca80 each match 135296 pairs over seven
  steps, timers 0..301 and 64 variants. Include both face bits, signed
  positions, terrain fallback, signed terrain index, old and new sound
  gates, all 16 effect positions, inactive and wrong-ID slots.
* 022b95cc matches 272160 pairs, seven steps, timers 0..80, ten IDs
  including all eight popup routes, both sides, three summon modes,
  popup, toon and shared-value gates. Shorten padding by four after
  widening the first handle and assert offsets c54 and d30. Inject
  the six signed camera values. Calls do not exercise audio playback.


### Field marks, cursor and attack arrow

Run review_field_marks.py from native with the EUR image and WINCC.
Strict full units and paired GCC and Win64/Wine runs. Use the private
ARM9 trigonometry table, capture affine words and six significant OAM
bytes in order, and compare the entire menu. Supply coordinates, touch
state, navigation replies and angles without invoking navigation.

* 022a9144 matches 524288 pairs on all 65536 injected angles with
  eight ticks including 127..129 and 256, cached and fresh eligibility,
  touch and slot endpoints. Widen matrix and point outputs and use
  unsigned shifts for masked X coordinates.
* 022a96a8 matches 168960 pairs over 256 angles, timers 0..32, ten
  indices and both record sources. Compare blend bytes, filtered marks,
  duplicate pile suppression and hand visibility.
* 022a9d9c matches 524288 pairs over all cursor words and eight
  variants including missing and blinking cursors, hand counts 0..10,
  both palettes and the 0..256 alpha range. Compare both colours and
  adjacent palette sentinels. Helpers supply deterministic positions.


### Remaining field button input

Run review_field_keys.py from native with the EUR image and WINCC.
Strict field_keys.c, 983040 paired GCC and Win64/Wine calls per target.
022a74e0 uses the same four signed direction tables at 022ca480..4bf.
Use the EUR 022a6fec column calculation with its unused board argument
zero. Map words 50/52/54/56 in the key block in storage order, as in
keyboard.c. Compare two sides and 15 kinds, all 2048 low key masks,
16 combinations of empty hands, controller, release, mode and busy
state. Check full board, callbacks, status, value and four save option
bytes. Supply replies for navigation helpers. No navigation body runs.


### Solo reaction, summon, flip and departure

Run review_solo_summon.py from native with WINCC. Strict full units,
GCC and Win64/Wine comparisons per target. Observe command producers
without processing queues or invoking card-specific handlers.

* 021fdc08 compares 1081344 pairs across all 64 kinds, 512 low
  values and lengths 0..32. Advance a byte pointer through the EUR
  kinds instead of forming a misaligned state. Include different high
  bits, last-position matches and misses.
* 02218068 matches 1441792 pairs on all 8192 IDs, both sides, flip
  and block gates, six stages and fallback, all 16 start decisions.
  Check ordered calls, chosen record identity and list index at +8.
* 02298a98 compares 655360 pairs across every ID, five slots on each
  side and eight gate and count combinations. Compare all six words of
  the temporary target, including the copy and mode bits.
* 021df2c4 compares 196608 pairs across both saved slots and players,
  all 512 copies, zero, ordinary and 16f8 IDs, both slot bits and
  eight token, destination and special-case decisions. Keep EUR long
  at 32 bits and compare raw departure event, dependent flags and order.


### Slot choice and target retry

Run review_slot_choices.py from native with WINCC. Strict full units,
19824640 paired comparisons on GCC and Win64/Wine.

* 02229b54 compares all 65536 reply words, result stages 80 through
  7c hex, 22 locations and both availability and confirmation outcomes.
  Use EUR offsets from the duel base for reply, player, area and index.
  Widen self and compare the two filter identities and destruction mask.
* 02240f88 covers the two direct catalog IDs and 140a via ChooseShift.
  Compare stages 0..4, every 13-bit prior card ID, both answers and
  22 locations. Check owner before selection and after return, callback
  identity, retries, target and direct text request. Supply one-token
  text and a name containing a percent sign. This isolates selection
  from the previously tested localization provider.

### Scope review after 214faa901

The 15 comparison checkpoints through 83e017543 move 53 rows from
pending to justified. 1452 justified and 87 restored give 1539 of 1627.
The remaining 88 rows are accounted for below. The first column uses
the ledger name without func_ov002_, func_ or Ov002_ where applicable.
These are proof requirements, not additional successful runs. In
particular, substituting a helper in a caller test supplies no evidence
for that helper's own behavior. Keep the diagnostics and status intact.

#### Menus, scenes and display

| Open rows | Evidence still needed |
| --- | --- |
| 022a215c | Resolve the mode 11 continuation 8001 discrepancy above. The observed index 32765 cannot justify a write into the 16-byte achievement map. |
| Ov006_MoveSelectedCard | Show that a related popup or copy drag cannot retain an empty or filtered source after the first cursor succeeds. See the negative-index observer in review_solo_move.inc. |
| Ov011_UpdateMap | Compare BG3 state on leaving area view and the first visible frame after zoom out. The paired observer found two classes of skipped calls. |
| Ov000_WriteBackgroundFilePath | Prove nonblack kind 1 cannot reach format 9 or 10 with missing arguments. The earlier 46075 safe paths exclude this fallback. |
| 021ae4bc | Bound every caller's packed record index below 256. A nine-bit trigger copy or twice an eight-bit list value plus a side does not establish that bound. |
| 0229ade0 | Reconcile the scalar command 49 route with the full-width prompt bypass and compare side effects of the whole command switch, including lifetime of message owners. |
| 022b595c | Need a frame trace through dispatch, card tracking, camera updates and cooldown with overlapping script owners. Independent child comparisons miss same-frame writes. |
| 022b9da4 | Need the full two-sided attack trace with support lists, life display and cleanup for direct, surviving and destroyed cards. Timing lists alone do not prove damage and cut-in lifetimes. |
| GraphicsLoad_Run | Compare the failure point and already-written planes for each partial tile, map and palette load, including simultaneous extended destinations. |
| LoadQueue_Run | Need shared queue traces across staged reads in mode 1, deferred consumption in mode 2, callback reentry and slot reuse. |
| 02025f00 | Prove nonempty request rejection unreachable at capacity or reconcile busy bit versus host stop. |
| 02025fe4 | Need allocation and missing-member failures through owned and borrowed model creation, including shared value 28 and retained tracks. |
| 02026b38 | Compare replacement of an occupied borrowed slot and failed pose open with the old track still live on PC. |
| 02029d40 | Determine whether any fade reaches the 1459 small-card records without PALT. The 590 valid fade runs cannot answer this. |
| 0200cf88 | Need complete material-track interpolation and register order with competing texture, palette and colour changes. The single texture setter proof covers only a child. |

#### Script command interpreters

The story command table validated in this series is distinct from the
object interpreters. Need paired instruction boundaries including
program counter, stack, timer and side effects for each provider.

| Open rows | Evidence still needed |
| --- | --- |
| ScriptObject_RunCommand | Resolve object replacement, nested calls and stack and operand guards across the shared pool, including continuation after a yield. |
| 0202359c | Camera movement and wait transitions with concurrent eye, target and offset tracks. Initialization proves neither interpolation nor the next instruction. |
| 020240bc | Light selection, channel bounds and packed colour transitions through yield and release. |
| 02024630 | Resolve resource ownership and script continuation after failed 42 and 60 loads. Successful 5f and 61 observations only cover their callees. |
| 02027180 | Compare background motion, map origins, layer offsets and deferred uploads at each command boundary. |
| 0202884c | Verify sprite operand modes against live bank and palette availability, especially fade and replacement while an upload is pending. |
| 0202a320 | Match both screen destinations and register writes across waits, fades and priority changes. |

#### Solo duel state, choices and effects

| Open rows | Evidence still needed |
| --- | --- |
| QueueSendDeckTop | Determine the EUR upper halfword of Cmd or prove it dead in both 021e30b4 and 02244fe4. Source initializes only low fields while PC clears the word. |
| ResolveCollectedPower | Prove a previous record exists when the equip flag branch dereferences it. Replay retargeting through repeated 7f and final mask destruction. |
| ResolveMagicalHats | Need matched ordering of chosen records, slot moves, target loss and deck shuffle through cancel and retry. |
| StartRopeOfLife | Bound the generated copy list to eight entries after the hand is emptied. Larger lists would leave the trigger record. |
| 021b59b0 | Need the previous zone and target slot for every query family, especially when an earlier effect has moved the target. |
| 021e2e80 | Establish insertion counts and duplicate behavior with simultaneous primary and secondary triggers. |
| 021e72a8 | The existing 561 cases stop at 32 primary entries. Exclude overlap of primary and secondary records beyond that count. |
| 021e3dac | Compare build-chain depth, response offers and owner changes through repeated local prompts with real pending entries. |
| 021e4ba8 | Compare reverse resolution, previous-owner identity and exit state on cancellation and nested effects. |
| 021f5824 | Need card-specific legal choices, tribute counts and phase changes through both manual and AI branches of the shared start callback. |
| 021f8348 | Target selection depends on an excluded filter. Number formatting alone cannot prove target removal and retry. |
| 02244554 | Need a nested dispatch trace through borrowed card ID replacement, retry and restoration to 1935 with the actual prior record. |
| 022465d4 | Match reaction preference at offset 38, available actions and prompt choice through all response steps and reentry. |
| 02253390 | Establish all callers restrict kind to 12..15 and resulting combined lists fit. The earlier capacity checks did not prove caller bounds. |
| 022555a4 | Need paired trap-monster movement and subsequent slot flags when the spell zone changes during the scan. |
| 02259420 | Bound response depth to 1..16 and establish correct owner and callback binding for each selection kind, including 8 and 10. |
| 02267fd4 | Need a complete standby sequence with pending and resumed choices and target-filter identity. |
| 02269ba0 | Bound packed prompt indices and compare repeated text, list and target requests with the actual chosen copy. |
| 0226b400 | Match target count, masks and request cursor across automatic selection, local cancellation and retry. |
| 0227ddf8 | Need paired decisions for every routed AI activation ID with actual slot stats and affected-card counts. |
| 0227f03c | Compare the ordered candidate list and first accepted target for each handler with tied candidates and owner changes. |
| 0228bcd0 | Bound secondary count to 16 for type 23 and compare candidate order, filtering and first success for board and hand. |
| 0228dbe4 | For LV IDs 1823 and 1906 with zero successors EUR derives index -1. Establish caller exclusion or the actual EUR result without an invalid C read. |
| 0228dc90 | EUR subtracts 24 from the current owner. Prove every reachable previous owner is in secondary entries 32..46, including depth-one handling. |
| 0228fa1c | Compare per-card masks and owner binding through selection and cancellation for the full filter table, including unresolved filters. |
| 02297158 | Need actual activation-handler outcomes and traversal order for field and hand candidates, beyond the existing AI table visitor. |
| 02297d68 | Need first-hit ordering across all 276 AI rows and deck, grave and position fallback when every row fails. The flip predicate is only one decision. |
| 0229cd70 | Prove all relevant copies have valid lengths and no forward-overlap dependency. EUR forward copying and host memmove are not interchangeable for overlapping ranges. |

#### Platform boundaries

| Open rows | Evidence still needed |
| --- | --- |
| Save_DeleteAll | EUR recovery and the deliberate host refusal to erase corrupt input still differ. No device erase was attempted. |
| SysWork_GetTime SysWork_SetTime | Reconcile signed and unsigned declarations across all readers and writers. The prior 65536 storage checks cannot prove prototype compatibility. |
| FS_OpenFile | Need equivalent path resolution, failure state and file position for raw opens outside the prepared file index. |
| 01ff8000 | Compare reads crossing archive-entry boundaries and zero-length behavior against EUR sector reads. |
| 02038984 | Need sector and partial-read traces with pending, wait and lock contention, including the final position and return. |
| OS_IsAlarmAvailable OS_IsThreadAvailable 020931e8 | Separate original alarm, thread and availability transitions from the single native active flag. |
| 02088d7c 02037ab8 | Establish the original context identity and lock outcomes. The host supplies a fixed address and constant success. |
| Sound_PlayEffect Sound_PlayMusic | Compare allocation, busy and replacement results for effects and music. Captured requests do not validate playback providers. |
| 020379f8 | Need capture and reverb state transitions on switching IDs and handling unsupported requests. |

#### Left outside execution

| Open rows | Reason |
| --- | --- |
| Ov017_OpenList 022a86ec 021ee81c 021f82b8 StartCocoonOfEvolution 02242570 | Prior exclusions and interrupted work. No retry. |
| Link_GetSignalStrength Link_IsConnected Link_IsHost Link_Receive Link_Send Ov006_InitStoreForTradeList | Multiplayer and trade outside scope. |
| Duel_RunScene RunCommandQueue RunReceivedCommand 021ae89c 021b1458 021b1570 021b15ec 02246a50 02269758 02269874 022699a4 0226a928 | Mixed controller, remote reply or transport paths. Solo observations cannot establish the remaining branches. No network run. |

All 25 new comparison drivers passed again from native/tests on Linux
and Win64 under Wine after installation. The direct ledger audit passed
against both archives. The table covers each open row exactly once.


### Battle candidate and action priority after 69561a807

Run review_battle_choice.py from native with the EUR image and WINCC.
Strict full units and 827944 paired decisions on each of GCC and
Win64/Wine. Verify all 276 IDs and handler addresses at 022c9ad0
against the native table and EUR symbols. No queue is executed.

* 02297158 matches 282624 candidate scans. Exercise every possible
  first accepted field or hand position and none, both orientations,
  slot flags, active and inactive predicates, copy and hand eligibility.
  Compare 24 callback bytes, argument identity, selection and action
  timing. Supply controlled predicate outcomes and also execute the
  actual 0229110c and 022912c8 rules with 0227da98 count providers.
  This verifies the caller, not every separate predicate implementation.
* 02297d68 matches 262696 decisions. Stop at every row in both
  orientations, then exhaust the table for every 13-bit ID and sixteen
  fallback scenarios. Compare deck and grave lookups through last
  slots 79 and 109, missing indices, status gates, position and flip
  decisions, packed targeting records and exact action publication.
* 0228bcd0 remains open. 282624 matched reply scans with counts 0..16.
  The secondary base at 300 and count at 480 are only 16 records
  apart. The nonzero-mode EUR insertion at 021e2e80 increments without
  a capacity check. The PC insertion and promotion limits alone cannot
  prove the EUR bound. No seventeenth record was written.


### Previous zone and first secondary owner

Run review_previous_zones.py from native with the EUR image and WINCC.
Strict complete query and selection units and paired GCC and Win64/Wine
runs. Bind the read at 021b6300 to LDRH at -22 and verify the owner
load, subtraction of 24 and halfword reads at 0228dc9c..0228dd08.
Explicitly consume the remaining 15 bits after b0 in DcNode so GCC
cannot place padding at +3 and count at +5 instead of the EUR +6.

* 021b59b0 compares 1289216 queries covering every 13-bit ID plus
  focused cases in all 47 event positions having a predecessor. Vary
  previous zone, both sides, trigger modes, target counts and wrapped
  ring. Use the EUR target reader with the native ring owner and vary
  fit and spell replies. Scope for 162b is a live preceding trigger,
  as required by its activation against a non-null opposing effect.
* 0228dc90 remains open. 122880 pairs match in positions 33..47.
  With owner 32, the EUR code reads entry 31. For each of 8192
  positive witnesses, PC previous_owner returns NULL and no target
  read occurs. Both targets reproduce the discrepancy. Need a proof
  that owner 32 cannot occur at these selection callbacks or that
  entry 31 contains no matching targets then. No excluded filter ran.


### Activation choices and copied effect

Run review_activation_choice.py from native with WINCC. Strict full
units and paired GCC and Win64/Wine tests.

* 0227ddf8 matches 4194304 choices per target across all 8192 IDs,
  with 512 decision scenarios. Compare selected side, ordered helper
  arguments, owner, attack and defense words at 20 and 24, hand
  iteration, position and slot flags, battle opponent, signed thresholds
  and list outcomes. Stats are supplied at the provider boundary.
* 02244554 matches 20480 pairs. Exercise five stages including default,
  all 256 target record indices, all 512 packed chosen copies, both
  orientations and null and live previous arguments. A nested choice
  observer checks the borrowed ID, changes the step, ID and value and
  returns both retry and completion. Compare the restored 1935 ID,
  resulting continuation and complete record. PC second=1 selects
  e->choose as EUR 02257ca8 selects callback +20. The observer tests
  the caller, not the contents of the selected callback.

### Upper bits of deck and slot events remain open

Run review_departure_bits.py from native with the EUR image and WINCC.
Strict full units and paired GCC and Win64/Wine tests. Inspect the
EUR loads and stores for [sp+16] at 021e1164..021e11c4 and [sp+4]
at 0221931c..022193c4. The former preserves bits 16..31, the latter
18..31. Downstream calls take whole words. Use explicit seeds 0,
a5a50000 and ffffffff rather than reading indeterminate C storage.

* Ov002_ResolveMagicalHats matches the defined fields and call order
  across 3648 transitions. The full words differ 256 times per target.
* Ov002_QueueSendDeckTop exercises 1536 deck requests on both sides,
  including the two fallthroughs, clamping, slot flags, activations
  and reactions. 9182 observed words differ per target.

Both counts measure sensitivity to the synthetic stack seeds, not
frequency in play. 02244fe4 stores the full payload. 021e30b4 passes
it through trigger eligibility and insertion. Need a proof that high
bits never affect downstream behavior or an actual EUR stack invariant.
No ledger credit.


### Hand selection and retries

Run review_hand_retry.py from native with WINCC. Strict full request
and filter units and 2,378,752 paired steps per target on Linux and
Win64/Wine for func_ov002_0226b400. Match return, entire duel and ordered
calls for both sides, automatic and manual selection, all byte masks,
0..80 cards, misses, first and last candidates, two cancellations,
retries, action precedence and exhaustion. Provider replies are scripted.
Represent the EUR side token as an integer, preserve unsigned cursor
comparison and check the callback relocation against the unique filter
row through the native lookup body with that row isolated.


### Scene light commands

Run review_light_steps.py from native with the EUR image and WINCC.
Strict full units and 655,484 paired updates per target on Linux and
Win64/Wine for func_020240bc. Follow both conditional edges and jumps
from six light roots in the 103-script collection. At 168 reachable
instruction sites all 124 direction and colour commands select immediate
slots 0..3, RGB components 0..31. Replay these commands individually
and sweep all 32,768 RGB555 combinations per slot with reset from EUR
tables, direction, yield, resume and double release. Compare operand
requests, timer, continuation, return and all 32 light bytes. Remap
the slot offset for widened PC, share vector normalization and script
the dispatcher boundary. This does not certify the common dispatcher.

### Trap movement destination remains open

Run review_trap_scan.py from native with WINCC. Strict full unit and
paired Linux and Win64/Wine tests for func_ov002_022555a4. Compare the
EUR destruction and move wrappers with native mask, descriptor prefix,
target, flags and subsequent queue calls. Vary both turn orders, single
and multiple traps, copied index, player mismatch, free spell zones,
occupancy, activity, icon, flag and move outcome. Each target matches
258,048 traces and differs on 36,864 synthetic same-owner destinations
12..15 with zero backing bytes. EUR reads those bytes within the duel
object and PC immediately requests destruction. The EUR FindCard body
produces all four location tags in isolated zones. 02278780 passes its
low half to command 45 for flagged trap monsters and 021d35fc uses f6
for effect 1472. This does not prove such a summon can originate in
those zones during play. Need a bound at that producer before closure.


### Ordered solo AI candidate selection

Run review_candidate_order.py from native with WINCC. Strict full
unit and paired Linux and Win64/Wine for func_ov002_0227f03c. All
13-bit IDs on both sides at counts 0,1,2,5,8,16,32,256 plus additional
fixtures for each hexadecimal constant in the EUR handler. Compare
ordered predicate and random requests and returned indices under
scripted eligibility, changed owners, ties, zone bonuses and opponent
stats. Map the EUR packed candidate and type views onto the same list
bytes and check stat offsets 20/24. Per target 192,076 terminating
comparisons plus four retry traces. For 132f and 13ed both bodies use
the same unbounded draw-until-eligible loop with no state writes. With
no eligible slot and no priority override, stop both observers after
4,096 matching calls. No completion claimed for that loop or for the
providers themselves.

### Shared trigger capacity and forward copies remain open

Run review_trigger_limits.py from native with WINCC. Strict full units
and paired Linux and Win64/Wine results per target.

* 021e2e80 local post-lookup insertion only. Compare the EUR field
  writes and duplicate test to pc_insert_trigger across simultaneous
  counts 0..48 and 0..16, duplicate policies and nine-bit truncation.
  238,041 matching states. Observe 8,527 PC_FULL results without
  performing EUR writes beyond capacity. No assertion of reachability.
* 021e72a8 receives lists produced by pc_insert_trigger. All 561
  promotions through 32 match. Observe the PC abort site via a test
  return in 664 cases at 33..48. In 495 cases the EUR shift replaces
  the just-promoted ID at entry 32. Both views use the same 48 records.
  Need the simultaneous count bound at the solo producers.
* 0229cd70 against a forward copy model of the pinned 02094688 assembly
  including halfword carry and word access order. Lengths 0..128, all
  source alignments, displacement -128..128. 100,354 matching buffers,
  32,258 differences confined to overlapping higher destinations.
  This models memory results, not instruction execution. No proof of
  non-overlap across all call sites. No excluded routes exercised.

### Local reaction steps only

Run review_local_response.py from native with WINCC. Strict full units
and 533,964 matching steps for 022465d4 on each of Linux and Win64/Wine.
Compare the EUR message assembly and mode-2 gate with pc_reaction_prompt,
pc_offer_message and the native callback table. Labels are distinct
synthetic strings. Compare calls, text, duel and queue on both sides,
preferences 0..4 at +38, kinds 0..34, automatic and manual choices,
availability filters, cancellation, reentry and responder exchange.
The EUR side token is numeric and the queue views share native storage.
Only steps 0,1,2,5,10,11,30,50 are exercised. Steps 20 and 21 are
excluded from both fixtures. Keep the whole mixed function pending.


### LV successor search

Run review_level_search.py from native with the EUR image, ARM objdump
and WINCC. Strict full native unit and 655,360 paired searches per
target under Linux and Win64/Wine for 0228dbe4, every 13-bit ID, both
players, all five monster slots and eight hand/deck fixtures.

Only 1823 and 1906 are LV monsters returning no successors. At 0228dc18
BL sets LR to 0228dc1c. Card_IsLvMonster saves {r3,lr}, leaving this
word at caller SP-4. The family lookup performs no stores. 0202f620
reserves eight bytes but stores only through its non-null output at
caller SP and above. The EUR load at 0228dc38 therefore reads 0228dc1c
when count is zero. Hand lookup saves LR at that same offset, leaving
0228dc4c for the deck lookup at 0228dc58. Pin the ARM instructions and
use a three-word backing array to model both reads without invalid C
indexing. Both searches pass the full key to Card_HasSameName. All
16,384 comparisons including name aliases fail. These extra searches
only read state, so the native zero-count return preserves the result.


### Screen effects and overlapping window updates

Run review_screen_steps.py from native with WINCC. Strict full units
and 493,568 paired updates with draws per target on Linux and Win64/Wine
for 0202a320. Map EUR object fields to widened storage, signed coordinate
shifts to multiplication, and both register banks to aligned host bytes.
Compare the original window helpers, update and draw against the native
provider, all 8192 register bytes after each update and each draw,
object state, timer, operand and motion calls. Exercise a0..aa, both
engines, all windows, every pair of six-bit plane masks, enabled and
disabled states, signed brightness, both blends, waiting and resumed
tracks. Include competing window objects with every order across four
frames. Dispatcher and motion replies are scripted, register providers
shared. This validates screen handling at those boundaries.


### Concurrent scene camera tracks

Run review_camera_steps.py from native with WINCC. Strict full units
and 376,832 paired frames per Linux and Win64/Wine target for 0202359c.
Compare EUR 20..29, layer, priority and colour helpers with the native
provider and bank reset. Map widened fields and signed coordinate
scaling. Share the archive motion engine with controlled frame, cursor
and dispatcher providers. Check simultaneous eye, target and offset
tracks, durations 1..8, inactive frames, a blocking eye move, release
and final continuation. Compare complete camera, cursor records, layer
and priority registers, ordered operands, bank calls and clear colour
over all RGB555 values. No video hardware access.


### Background script command boundaries

Run review_bg_steps.py from native with the private solo script pack
and WINCC. Strict full units and 78,832 paired steps per Linux and
Win64/Wine target for 02027180. Pin packed data and exercise the 12
and 30 numeric BG records delimited by EUR labels on all eight layers.
Use synthetic names and mapped record/path references. Check the two
aligned 6c000000 commands have 128-byte fills. Compare 70..78, path
modes 0..2, 6b..6e, offset sentinels, signed positioning, motion waits,
palette fill, delayed callback, resume and cancellation. Share the
layer and input providers, observe queue requests, motion and palette
boundaries. Compare calls, register banks and instance state except
the C padding between size and offset and after flags in PcBgInput
(two and four bytes respectively on Win64). No asset loading or
claim about queue internals.


### Sprite palette sources and fade lifetime

Run review_fade_paths.py and review_sprite_banks.py from native with
the EUR image, private solo pack and WINCC. Strict full units for
02029d40. Walk all 77 sprite roots of 103 scripts with calls, returns,
branches, jump tables, event targets and last image source. All 21
fade sites covered. The initial 200 root/site/source triples include
a dynamic replacement at stream offset 182804. It is called only
behind the 0x200 test. In list group 87, cursor sprites 0/1 can set
mask 0x08 but never 0x200. Card sprites 3..42 can set 0x200
but never 0x08, so they bypass the fade call at 182780 via the
conditional at 182768. Check the two writers and the script operations
on VALUE_FLAGS. After these restrictions 36 triples remain at the same
21 sites, all immediate record indices. The only small card is 0000,
which has PALT. No numbered card lacking a palette is passed to a fade.

Per Linux and Win64/Wine target, compare 4,608 paired fade transitions
including pending requests, replacement, immediate update and release.
The existing bank fixture also passes 146 headers and 590 lifetimes.
Check five animated palette files and eight live static transfers across
both screens. Sort uses 128 colours followed by OBJD in a 512-byte copy.
Raw owner bytes match. An initial raw-byte expectation for output was
wrong because 02029f74 repacks RGB555 even at zero amount. Use that
EUR body to compute all output bytes, retaining the raw owner check.


### Live sprite updates

Run review_sprite_steps.py from native with the EUR image and WINCC.
Strict full units and 372 paired command boundaries on each Linux and
Win64/Wine target for 0202884c. Map packed record pointers and paths to
fixture references. Use the real shared interpreter, resource banks,
queue, callbacks, palette fade and motion providers. Exercise 80..90,
4e and 6b..6e, immediate and variable operands, two display engines,
single and animated images, retained peer, replacement during pending
upload, blocked fill, callback, immediate fade cancellation and release.
Compare continuation and timer separately, registers, palette, owner
bytes, frame indices, live storage, request path and callback, instance
fields and final tile banks. Normalize allocated pointers and only
alignment padding in the two input types and around the request target.
The separate fade-path review covers the image sources in the pack.


### Common command dispatcher

Run review_dispatch_steps.py from native with the private solo pack
and WINCC. Strict full units and 15,232 paired calls per target under
Linux and Win64/Wine for ScriptObject_RunCommand. Compare state, timer,
shared values, event and return stacks, slot replacement and ordered
lifecycle calls. Use widened command references, the EUR 020214ac and
Script_CreateObjects bodies, seven reusable test owners and controlled
operand providers. Exercise nested four-level calls, return, waiting,
resume, conditional timeout, computed branches, event saturation and
both replacement forms including reuse of the executing actor.

Walk the 103 packed groups from 458 distinct entry/type pairs. Check
8,264 instruction sites, relocation targets, common operand indices
and stack transitions. Maximum live depth two. Neither replacement
form occurs in this pack. The pairs cursor enters the shared tile loop
by jump. Its writers set ON and MOVE only and the two calculations
only clear flags. Thus it skips the LEAVE arm at word 568. LEAVE is
set on the ten tile objects, which enter by call. The return at word
596 always has a continuation at word 485 or 497. No inference from
malformed commands outside the packed script domain.

### Model loading and shape queue limits remain open

Run review_shape_capacity.py and review_model_failure.py from native
with WINCC. Strict full units and paired Linux and Win64/Wine tests.
Replace native fatal guards by observable test returns only in the
isolated bodies. All counts below are per target.

* 02025f00 with the native request queue at all 144 positions and
  occupancies 0..143. 331,056 matching calls including 144 replacements
  in full rings. For 720 nonempty rejected requests EUR still sets bit
  10 while PC stops. Reachability of a full ring in play is unresolved.
* 02025fe4 through failed heap check or archive mount. 512 matching
  object states, parameters and shared value 28 with owned or borrowed
  sources. This does not cover later missing members or track setup.
* 02026b38 occupied slots 0 and 1. Observe release calls without
  freeing any live memory. On failed archive mount EUR requests release
  of the old borrowed slot and PC retains it, 256 differences. Pose
  decoding after a successful mount remains a separate question.
* 02024630 commands 42 and 60. Heap refusal clears the active bit and
  both advance. Mount failure with the active bit still set gives 128
  different continuations for 42. For 60 all 1,024 failed replacements
  advance three words on EUR and stop on PC. These are injected provider
  failures, not evidence that shipped archives fail to mount.


### Staged graphics requests

Run review_staged_queue.py from native with WINCC. Strict full units
and 460,512 paired LoadQueue_Run calls on each of Linux and Win64/Wine.
All 144 ring positions, three modes, empty reads, staged consumption
including a second mode 1, all path families, replacement, cancellation
and a callback that enqueues and stages a request before the outer
cursor advances. Include three complete laps with reused slots.
Compare return, queue, destination metadata and ordered read, upload,
free and callback traces. Represent the EUR transient destination
pointer separately so the upload consumes exactly the handle staged
earlier. Native keeps it in the request. Resource readers and hardware
uploads are observed at their call boundaries, not certified here.

### Read service and availability (six open)

Run tests/review_service.py from native with WINCC. Linux and Win64/Wine each
gave 29982 equal traces and 3682 distinct returns for 02038984. Feed each
body the same lock presence, initial line 0..262 then line zero, free lock,
sleep recorder and in-memory sectors. Compare offsets, sizes, writes, waits
and result for both position states and eight lengths through 8192. In the
locked branch a one-shot failure at zero is retried by EUR and terminates
the port with -1. The unlocked branch is injected to compare the two bodies
even though the actual host service never returns a null pointer.

Separately, use actual io_clock.c before, during and after a batch against
all 32 combinations of alarm, thread presence, 020931e8, pointer presence
and delegated lock result. Each observer differs 48 times in 96 synthetic
states, even after reducing thread and 02088d7c to presence. 02037ab8
ignores the supplied busy result. These are counterexamples to unrestricted
equivalence, not evidence that every combination occurs during game play.
No ledger promotions.

### Restore the two unsigned time signatures

The provider and map declaration now agree with the EUR definitions,
day/day.h, shop, academy, room and PDA. Update the three stale test
declarations and keep signed diagnostics and comparisons explicit.
Keep the byte access at 0x8d2, avoiding the EUR signed shift. These are
signature restorations, not identical EUR instruction claims.

Run tests/review_clock_word.py from native with WINCC. Linux and Win64/Wine
each passed 65536 initial reads and paired writes (including bit 31), with
an aligned EUR word and full surrounding buffer check, and 1048832 sums
for path values 0..4096 and every clock byte against the actual part-of-day
provider. The EUR getter shifts unsigned to model the ARM register.

Compared -O2 -g0 direct assembly before and after on both targets. The
complete provider, map_records, ov011_time_bar and ov011_script match.
ov011_phases matches on Win64. GCC changes local labels and replaces
zeroing edi before the HasPath test by moving eax after the test. On the
zero edge eax is zero, on the other edge GetPathTime overwrites edi before
the join. The same 32-bit add feeds Time_GetPartOfDay. No claim of byte
identity for that caller. story_check, resource_eur and progress_records
compile with strict warnings on both targets.

### Local chain records (two open)

Run tests/review_rope.py and tests/review_equip_chain.py from native with
WINCC. Both passed on Linux and Win64/Wine.

* Rope of Life uses the actual EUR list callback with synthetic event and
  grave stores, successful eligibility predicates, and one discard per
  resumption. Both sides, hand sizes 0..8, generated counts 0..32. The 162
  in-capacity sequences agree. In 432 sequences the ninth entry reaches
  pc_bad_target after 16 lookups. The widened reference backing records a
  write beyond the 24-byte trigger without overrunning the test buffer.
  The list predicate alone cannot establish the required bound. Simultaneous
  production of nine eligible events in a legal duel remains unproved.
* Collected Power compares both records and ordered calls through 80,
  repeated 7f retargeting and 7e destruction, both turn orders, all 1024
  acceptance masks, four combinations of equip flags, all ten previous
  locations and no predecessor, blocked, lost and live targets. 264198
  completions match. In 6138 synthetic inputs the reference reaches the
  missing dereference and the port calls pc_missing_link. Stop before the
  reference access. Use adjacent mask storage and a full-width destroy
  argument. These stops are not completed comparisons. The legal producer
  invariant connecting equip flags and a previous chain record is missing.

### Raw archive boundaries (two open)

tests/review_raw_files.py on Linux and Win64/Wine uses two contiguous
32-byte entries in memory. All 4290 subranges and lock states give 2145
matching reads (including joint failures), 1024 cross-entry successes only
in EUR, 65 zero sizes accepted only by the EUR wrapper, and 1056 in-entry
reads accepted by the port with no EUR lock. The DMA observer checks order
and bounds, not hardware timing.

For 16 opens run the original conversion, path parser and fast-open bodies
with widened scratch pointers, zeroed temporary context and a command
observer that recognizes one exact leaf and supplies its range. Simple
relative and slash-rooted names agree on successful flags and position.
The EUR parser alone handles the leading backslash and rom: variants here.
A failed command 6 leaves the EUR context populated, while the port opens
an indexed name without that command. No claim about physical media or
other archive providers. Both cases remain open.

### Silent driver control (three open)

Run tests/review_voice_slots.py and tests/review_capture_state.py from native
with WINCC. No media or playback. Linux and Win64/Wine agree.

* Compare the EUR selector, 02037414, 02037378, 02037780 and dispatch
  wrappers using synthetic kind-one records. Represent the +5c pointers by
  slot-indexed side storage and normalize returned pointers to state+1.
  73728 music requests match for occupancy, key reuse, partner creation,
  flags, rejected loads, busy replies, immediate releases, deferral, ordered
  callbacks and final slot state. 512 effects match through the load
  boundary. With initialized host records and disabled EUR flags both EUR
  wrappers reject while the port issues requests. The driver is a test
  double, not proof of actual 02036d7c allocation or hardware busy behavior.
* 020379f8 with EUR 0208aec8, callback identity tokens, an IRQ observer
  and injected capture result. 277 matching gate and history transitions,
  20 unsupported-ID probes (2 and 4), three available-handle cases where
  the first EUR start fails but the port accepts 0, 1 or 3. No equivalence
  claimed for the effect processing or the reachability of forced states.

### Material track composition (0200cf88 open)

Run tests/review_material_tracks.py with the EUR image from native and
WINCC. Linux and Win64/Wine each gave 129413 equal traces and 1659
differences confined to the final palette word. Compare both bodies at
all 32 indices with local and parent resources, last-slot cache hits, 13
color quotients, five matrix curves, texture and palette frames, polygon
ID wrap, overrides, visibility and alpha. Observe register order, matrix
words, setter inputs, palette shift and return. Model camera_identity(3)
as mode 3 and identity, omit CPU cache stores. Read the actual EUR sine
table and fixed-point shift. Compile the full native unit separately.

The texture-negative branch at 0200d814 skips the second format store
after missing the first. The EUR call at 0200d9dc takes its mode from
sp+12 at 0200d9d4. Model the unassigned local with seeds 0 and 2, never
read indeterminate host storage. With seed 2 and a nonzero palette, EUR
shifts by three where the port shifts by four. Counts are synthetic.
Need a reachable-state proof excluding such palette/format combinations
or establishing the effective stack value before closing.

### Partial transfers and recovery (two open)

Run tests/review_plane_order.py and tests/review_blank_trace.py from
native with WINCC. Both Linux and Win64/Wine passed.

* GraphicsLoad_Run uses actual dispatch and the three EUR child bodies,
  split descriptor views, observed map requests and synthetic banks.
  Compare plane presence at return or the intercepted native stop across
  ten layers, eight slots, extended and normal palettes, disabled map,
  palette and tile offsets and inhibited tiles. 2000 matching plane
  outcomes, 512 map-only stops (EUR requests map, native rejects tile -1),
  48 nonzero OBJ extended slot offsets folded into one native bank.
  Cutting one byte off the advertised backing in 2560 more probes stops
  the port before the second block, retaining any PALT already written.
  The reference always has full safe backing. No hardware alias claim.
* Save_DeleteAll runs only against in-memory event recorders. No device,
  file, backup or real erase provider is used. EUR block, friend and
  recipe helpers generate the same 59 zero-write offsets and sizes as
  the port on success. An absent save produces none. Injecting failure at
  each write shows that EUR can finish the eight block attempts before
  its error halt, whereas the port returns immediately. A separate flush
  failure and three combinations of unchecked or nonwritable state also
  diverge. Retain the native protections and both pending statuses.

### Copy choice and dialog resumption (02269ba0, 021ae4bc open)

tests/review_dialog_copy.py passes on Linux and Win64/Wine. Compare all
8192 card IDs with two sides and 16 controller, hand, field, turn, life
and result patterns. Use the linked FindCopyByCardId against actual
interleaved records, typed text substitutions, command 49 as a full-width
sink, and include both prompt bodies. Verify the selected index against
the planted copy, not only against the other result. This bounds indices
from FindCopyByCardId, not direct packed trigger/list callers.

The 262174 pairs include all 30 ordered distinct mode-9 choices. The
isolated menu confirmation block ORs each selected bit but increments the
count unconditionally. Six same-index pairs thus produce one bit and
hit the port guard. Never execute the uninitialized reference second
value. Need to exclude duplicates upstream of confirmation before closing.
No request router or remote path is invoked.

### Shared start choice (021f5824)

tests/review_shared_start.py passes on Linux and Win64/Wine. Compare the
EUR body and GX_RECORDS entry for all 14 catalog IDs (including the three
delegated by 021f81a4), both sides, manual legal replies, AI, 512 predicate
and packed-field patterns, and tribute counts zero through five for 1581.
151552 sequences per ABI check refusal or the complete 0/1/2 sequence,
choice, opponent notification, field result, cost, slot effects and
follow-up requests. Provider boundaries use the same observed outcomes
and per-side stores. The full native unit also compiles separately.

The fitting-slot argument remains the actual self pointer. EUR's unused
second register receives a distinct nonzero token for present links.
022059d8 passes this argument only to 021ff320 and 021ff3bc, both ignore it.
021f49d0 and 021f4a4c ignore it directly. The live exception is 15f1:
its catalog activation 02200908 rejects null in both builds before testing
the other card. The start dispatch uses GX_PREVIOUS. The EUR target test
reads field6 unconditionally, so null here is outside its defined domain.
Use the actual previous record and target-count check on this route.
No other ID requires a predecessor in this body.

### Local buildup and zone binding (021e3dac, 02259420 open)

Run tests/review_chain_build.py and tests/review_zone_binding.py from
native with WINCC. Linux and Win64/Wine agree.

* 2121728 lockstep build calls cover 32768 solo sequences with 1..16
  records, highlights, delayed start and choice, rejected entries and
  compaction, previous-record identity, owner changes, repeated offers
  to both sides, accepted replies and handoff to resolution. Compare
  event storage, flags, owner and ordered calls after each step. No
  remote provider is called. In an additional phase 11 fixture at depth
  15 with two active 1771 slots and forced successful eligibility both
  bodies request a seventeenth append. The observer stops that write.
  The initial count check alone does not bound the loop. Actual simultaneous
  acceptance at this depth remains unproved.
* 1187840 zone calls compare all ten modes, both sides, all in-range
  response depths, local and selection owners, occupied and empty slots,
  hand boundaries, piles, inactive states and callback outcomes. Use the
  actual list-owner swap, observed filter identities, a native pointer for
  the EUR owner word, and the EUR mode 4/5 child bodies. Ordered callback
  arguments, return masks and error transitions match. This does not
  validate every external filter binding or establish that a previous
  record is always live. Keep both rows pending.

### Reverse resolution (021e4ba8)

tests/review_chain_reverse.py passes on Linux and Win64/Wine. Compare the
EUR and native resolution loops after every step on 4096 chains (322304
steps), lengths 1..16. Vary marker, cancellation, delayed callbacks,
nested changes to the previous record, active 1534 replacement, target
counts 0..3, and side. Compare actual pending storage, native bound owner
and predecessor identity, command traces, known bits and the transition
through cleanup and exit. Exercise EUR 021de598 separately against the
typed move wrapper. Test the bit-15 store over all 256 legal record
indices with 256 patterns each.

The runner also compares the entire switch text after explicit field,
offset, alias, callback and pointer translations. 0225764c is the direct
target wrapper, effect dispatch receives r and prev, the local entry
passes the same events and chain. The last lookahead is decisive: when
current is 15, f480 is 16. EUR 022ce588 + 16*24 is 022ce708, precisely
022ce288 + 0x480. Its low halfword is 16, never 1975 hex. Observe this
with memcpy inside the event object, so the native short circuit is
equivalent. With zero count the cleanup states never consume r.
This proves the solo resolution loop on its defined trigger and card
storage, not the upstream creation of additional records or the child
resolvers themselves.

### Standby continuation (02267fd4)

tests/check_standby.py with the EUR image verified all 71 table entries
and relocations and 43 thunk bodies. tests/review_standby_walk.py with
WINCC passes on Linux and Win64/Wine, 618842 paired steps per target.
The native binding supplies the controller pair and events.pending, and
its question callback forwards text unchanged. Compare the entire phase
and the native scan with the EUR body on the original byte offsets.
Inject a pause at each possible gate, reassert pending on the first
phase 3 visit, then complete, including early skip paths. Use both turns,
all four controller pairs, 31 ID fixtures, life thresholds, counters,
active flags, both time nodes, cost formatting, manual replies, AI,
cancellation and reselection. Compare the duel after each call, pending,
return, ordered provider arguments and complete question. Check that the
actual target table and request initializer round-trip kind 7 to 02267f40
for tribute and 02267f90 for counter selection. The EUR side uses typed
pointers for question and target arguments. Child predicates and queue
consumers are test boundaries.

### AI slot routing (0228fa1c open)

tests/review_slot_routing.py passed on Linux and Win64/Wine. Compare all
8192 card keys, both players and 64 owner/eligibility patterns using an
instrumented synthetic predicate, both 02257750 mask walkers, EUR shuffle
and fallback, and the previous-record scoring bodies. Other rankers are
deterministic observers. 1048552 traces match including random state.
24 change the selected side for keys 1768, 1928, 192a and 1a9a at the
first secondary record. With both sides eligible and a matching target
in entry 31, EUR scores that target while the port falls back to the
other player. This demonstrates propagation of the existing 0228dc90
difference under the fixture mask, not legality for each real card.
No external fit table is dispatched.

### Pile list capacity and action 1 (02253390 open)

tests/review_pile_selection.py with the EUR image and WINCC passed on
Linux and Win64/Wine. Verify all 65536 lookup keys (only ffff selects
this provider), the last ROM row, the four count literals and the ARM
default branch. For all 8192 action masks, EUR 022ae744 offers action 1
iff bit 1 is set. 022591e4 provides it for nonempty eligible piles.
The solo 021b12bc action-1 branch forwards selectedArea as kind and
selectedArea minus 11 as phase, with -1 as card. The analogous local
022465d4 branch also forwards the area. 0226cf50 supplies 13 directly.

668 fresh openings and 171008 paired accumulated calls with prior counts
0..255 compare both arrays and the restored count. The shared AddToCardList
saturates the count at 255 while writing slot 255, so accumulation alone
cannot overrun the 256 entries. The reference local is initialized only
after restricting the fixture to the four assigned cases. Outside that
domain 022533a8 jumps to 02253418 and 0225341c consumes incoming r7.
No invalid original list is executed. Remaining gap: exclude every
indirect or retained selection with bit 1 outside areas 12..15, including
callbacks outside the tested pile path. No expansion of filter scope.

### Screen dispatch and message ownership (screen-routes)

From native run `python3 tests/review_screen_routes.py` with WINCC. Linux and Win64
under Wine each matched 258,048 EUR/PC steps across commands 0..62, including
defaults, case 61 falling into 8, ordered child arguments, entry edits, HUD,
board and shared writes. Numeric sound calls are observers. The marks owner
starts at board +0x5a0 (EUR State prefix), timer words at GUI +0x3c/+0x40.
All 65,536 position words round-trip through message_card. Command 49 passes
a 32-bit word to the same menu owner (owner.cpp). The 021ae638 and 021ae6a4
routes pass dialog IDs 0xf7 and 0x140. Heading distinguishes IDs through
65535 from strings. The actual show_prompt helper delivered the original
pointer in both text modes with the same option and owner.
The persistent 022d1b7c owner in board_storage.c receives copied positions.
A separate 221,184 paired requests through pc_board_request compare the
message region from mode through both widened effect handles and exact close
events, twice without reset per input, including null, sentinel and live slots.
The reference projects the unchanged EUR offsets up to the widened handles.
This justifies 0229ade0 at the dispatch boundary. Subsequent animation frames
are reviewed independently.

### Battle cut-in (attack-steps)

Run `python3 tests/review_attack_steps.py ../../../orig/baserom_eur.nds` from native
with WINCC. 022b9da4 matched 4,096 complete encounters and 815,104 frame pairs
on each of Linux and Win64/Wine. Compare the ordered child trace, script handles,
both displayed names, life visibility and loss, selected effects, strength and
numeric sound requests, damage flags, step/timer, card tracking and cleanup.
Both player orders, perspectives, rotations, direct and contested battles,
delayed view readiness, inactive reply fallback, zero to ten supports with
ties and saturation, thresholds 1299/1300 and 2499/2500, independent destruction
and damage masks are included. The test reads the 18 EUR records and terminated
timings, checks all 13-bit IDs against the actual format and uses the existing
script-open contract (review_headers.py rechecked, roots 81 and 82, available
slots). On successful open Script_Start necessarily sees a populated slot.
The observers exercise the caller, including script ownership transitions,
without playing audio or rendering. No claim for an invalid ninth script slot
or for the outer board update.

### Outer board update (board-frames)

From native, `python3 tests/review_board_frames.py ../../../orig/baserom_eur.nds`
with WINCC. 022b595c matched 688,128 paired frames on Linux and Win64/Wine.
All 28 states, 17 cursor areas, both perspectives and three successive frames
per setup. Compare through both tracking pointers, the field including hands,
shared variables and ordered script writes, closes, effects, stats and fade
requests. The actual field and hand accessors cover the secondary bank
(sub 256), both pile orders and 66,240 refreshed entries per target, with
card creation and visibility observed at the child boundary. The inactive
scan can end early in PC because the remaining type 0..4, sub 256 lookups
only compute addresses. EUR and PC consume the same camera eye and low two
ready bits with busy predicate, and the same ROM neighbours and path formats.
All child dispatch IDs are observed, including same-frame mode reset, step
advance and timer writes before tracking and camera selection. Live, closed,
sentinel and absent effects coexist with the two scene scripts. State 2 has
its own complete child trace in attack-steps. This checks the caller for
valid selections and available objects, not rendering or malformed indices.
Host GCC undefined-behaviour trap builds also passed this test, attack-steps
and screen-routes.

### Background palette reachability (background-change)

From native run tests/review_background_change.py and tests/review_story_menu.py
with python3, WINCC and ../../../orig/baserom_eur.nds. Linux and Win64/Wine
each passed 786,432 paired state transitions and 46,075 path comparisons.
The four EUR call relocations and BL targets and both archive import lists
restrict kind 1 to UpdateBackground → LoadBackgroundPalette →
WriteBackgroundPalettePath. Only CHANGE_WHITE requests it, at time 1.
The ten background-address loads refer to the object start. Its overlay 11
reader takes nextPicture. The Story alias is the same storage. BSS and
ClearBackground initialize change to NONE. ChangeBackground sets only next
fields and SetBackground writes variant/picture/day, preserving the low
nibble. UpdateBackground is the sole assignment site and either retains
change, ends the transition with NONE or assigns DARK. Neither branch
can enter WHITE. Checked both reachable states, all 256 times, 16 effect
values, next-field equality combinations and wipe families, with a forced
WHITE positive control intercepted before formatting. The two frame sources
differ only in register mapping. The only path-source change is copying a
verified directive-free black path. This resolves Ov000_WriteBackgroundFilePath
for in-game calls without invoking the undersupplied format 9/10 fallback.

### Island return and BG3 (map-return)

With WINCC, run python3 tests/review_map_return.py ../../../orig/baserom_eur.nds
from native. Both Linux and Win64/Wine repeat the full UpdateMap observer
(281124 equal zoom requests, 283176 area omissions, 2052 zoom-out omissions,
all other events equal). The new paired sequence covers 273,000 frames:
195,000 hidden and 78,000 visible. Both phases, five areas, spots 0..12,
pending highlights, window stalls and signed scroll. Actual LeaveArea,
UpdateViewChange, ChangeView, UpdateGoal, choice and fade logic drive the
order. Unrelated children are observers. The production affine writer is
compared with independent fixed-point words at every visible frame.
review_grid_sources.py and both direct review-grid binaries additionally
passed 11,264 matrix cases per target with the production matrix provider.

StartMap opens through ChangeView. Area view uses text mode, clears BG3,
and FadeHighlight shows BG0 there. Island entry clears highlight and hides
both layers. Input requires a ready step, no script and no pending highlight.
GOAL_WAIT_FOR_ISLAND waits for STEP_SCRIPT or STEP_READY. During the return
the two phase switches dispatch the transition, not the normal choice.
At the first choice below 256, viewTimer goes to zero before UpdateChoice
and FinishViewChange. The same UpdateMap frame writes identity plus current
scroll before final screen publication. No overlay 11 affine read consumes
the earlier words. Unknown off-array pivots are treated as arbitrary hidden
words, never indexed. The pivot cancels at identity. This justifies the
skipped writes by layer visibility, without asserting equal hidden registers.

### Filtered copy drag (open)

Run python3 tests/review_copy_drag.py ../../../orig/baserom_eur.nds from
native with WINCC. Linux and Win64/Wine each produced 128 matching unfiltered
controls and 128 negative-index requests on EUR alone. The fixture uses 32
actual spells, deck and side destinations in edit and tune, one copy in
each of trunk and destination. The production frame filter (traps only),
RebuildList, SelectIndex and UpdateListView leave zero visible trunk cards.
GetCardAmount still sees the underlying copy. The actual hit test accepts
(40,175) as TOUCH_COPY and (100,80) as TOUCH_LIST. UpdateListInput's
corresponding assignments set dragFrom and request.b to trunk. With a valid
destination cursor, the second GetSelectedIndex now returns -1. EUR calls
GetShownAmount on the displayed list with that index, whereas PC returns
before the call. The observer stops before the invalid read. Movement itself
is a recorded call. This establishes the discrepancy for constructed stores
through real hit tests, not whether every page navigation preserves that
store. Ov006_MoveSelectedCard remains pending.

### Missing model and track entries (open)

From native run python3 tests/review_missing_member.py with WINCC. Linux and
Win64/Wine agree on 512 owned/borrowed controls at entry to the model decoder.
A one-entry NARC exercises the real PC directory provider. The reference
lookup mirrors 0207dca8 (zero on failed open) and the EUR ARC:/%s format at
020c68f0. Stop at decoder entry, never parse placeholder bytes. On 512
missing-model paths both clear the old tracks and agree on the object and
shared value 28, but EUR already published both global parameters and passes
null to 0200b384, whose allocated-result path reads the source. PC returns
before either global write. On 2,560 missing-animation paths (all five names)
PC preflights and returns before model decode. EUR requests model decode
first. This is a demonstrated ordering difference for constructed inputs.
02025fe4 remains pending without a presence invariant for live names, including
borrowed archives. The failed-mount comparisons remain separate.

### Reward close after line wrapping (open)

From native run python3 tests/review_reward_close.py with WINCC. Linux and
Win64/Wine each compare 59,904 fresh row cases across IDs 1..117, widths
0..255 and both text completion responses. Use the actual wrapping decisions
and append statements, then both active mode 11 close branches on shadow
registers. Both release handles in order, clear the same state and produce
identical display and blend bytes for all 256 initial byte values. 20,930
single-row cases match. 38,974 have one additional EUR achievement request.
Kind 1 forces a continuation even at width zero with complete text. The
first append produces 1 then 0x8001, and the unsigned second argument after
subtracting four is 32765. Neither setter is executed. These counts describe
the response grid, not natural text frequencies. There is no equivalent
in-range achievement index for those extra calls. 022a215c stays pending.

### EUR material and animation combinations (material-domain)

Run python3 tests/review_material_domain.py ../../../orig/baserom_eur.nds from
native with WINCC. Resolves 0200cf88 for the game's drawable materials.
Read all 1,035 model descriptors in the three standard tables and eight
MODEL tables in script_data.c. Independently inspect every YIMD and colour
YIMA member in the 1,026 present unique archives. Of 1,886 materials, 125
lack texture. Every one also lacks palette, and no archive containing such
a material has an active colour texture track. The native directory reader
on Linux and Win64/Wine independently checks 1,032 loaded rows (131 plain
materials including reuse). Even borrowing resolves model and colour track
against the same resources[0]. A parent supplies texture and palette arrays,
not the child's material indices. Cache replacements require nonnegative
indices. With neither index and no active frame replacement paladdr is zero,
so both shifts of the unspecified EUR format produce zero.

Replayed the synthetic 1,659 differences as a negative control. Both targets
then matched 131,072 paired traces under the archive invariant, retaining
both format seeds. Three absent card00/01/02 containers and two missing
animation names in e0009_back were confirmed on both targets. No absent
resource is assumed to decode. Creation and script continuation on failure
(02025fe4, 02024630) remain separate open questions.

### EUR guard and pose replacements (track-rows)

Run python3 tests/review_track_rows.py ../../../orig/baserom_eur.nds from
native with WINCC. Optional remaining arguments select private PC packs.
Checked GXS2 through GXS6 on Linux and Win64 under Wine with a temporary
copy of each archive containing the freshly compiled script_data.o.

For 02026b38 the 458-root walk isolates 18 track commands in three model
scripts. Each creates its own plane with 42 and none borrows with 43.
The occupied borrowed-slot difference in model_failure therefore has no
caller here. Compare all 629 decoded file, model, pose and texture fields
to ARM9. Before repair the PC name at guard 9, pose 0 stopped after the
dot. Card 5553 uses this guard (frame 389, flags 2). The label at 020f0c09
splits the final three characters and terminator off the relocation to
020f0bf6. Restore that suffix in the checked zero padding only after the
existing layout and CRC checks. No change to private packs or accepted CRCs.

Per layout and target compare 4,936 paired swaps over all 614 view rows,
including primary restores, guard variants, cleared and occupied poses,
and both float conditions. Bits 4 and 8 only select single-node models.
The reference snapshots member headers and observes reset calls. PC uses
the real decoders. Compare returns, flags, occupied slots, track and group
counts, reset order and final heap balance. All selected members open and
fit, including the forced float load after clearing the pose. This resolves
the replacement guard for these EUR inputs. Archive failure continuation
in 02024630 and initial model creation remain separate open questions.

### Group 12, child 0, immediate model 21 (02025fe4 and 02024630 open)

From native run python3 tests/review_scene_member.py ../../../orig/baserom_eur.nds
with WINCC and the private solo pack. Both Linux and Win64/Wine resolve
42000015 after f200000a at the start of this model script. The operand
selects row 21 at 020dcfc0 without a variable or a borrowed archive.
This connects the earlier missing-member probes to a specific script.

Use the real archive on both sides. EUR reaches the model decoder,
observed at entry. The YIMD member separately passes duel_model_open.
Both named pose and material members are absent while the texture exists.
The linked PC initializer returns zero with the active bit set and no
target. Its command driver, observing the fatal branch as -1, stops
without advancing. EUR calls the pose decoder after model setup, and
0200b59c reads source offset 18h on allocation success. A zero result
from 0207dca8 therefore precludes a defined C continuation on that path.
No invalid read was attempted. Script presence does not establish a
live invocation or the DS result of that lookup. A live EUR trace or
a proof excluding this root is required. Neither case is promoted.

### Owned and borrowed scene inputs (scene-domain)

Run python3 tests/review_scene_domain.py ../../../orig/baserom_eur.nds from
native with WINCC. Resolves 02025fe4 for the EUR scripts under the existing
valid object and context pool contract. Retain the group 12 negative control
and earlier failed-mount, heap and synthetic directory cases.

Compare all seven name columns in 1,035 rows against ARM9. Use the original
initialization prefix and its ordered d/a/b/c/e member and flag choices.
On each of Linux and Win64/Wine 1,031 successful native initializations match
on return, shared 28, flags, animation mask, cursor, position, scale, axes
and published parameters. Check target and deferred disposal. All three
absent containers match the early file-fit failure (Memory_Init.c returns
zero on failed open). For borrowed archives resolve script kind-3 ordinals.
All eight distinct source rows match including the child flag and retained
owner. In 26 and 63 only nonzero children of variant 5 borrow row 46 from
child zero in the same variant. In 28 the first copy loads row 64. The
remaining owners load the same immediate row as the child. Parent-only
references with low half ffff still own the archive.

The incomplete row 21 at 020dcfc0 has just one immediate caller in group 12.
It is effect 10 (effect_headers.collect and the two initial scripts). The
sole EUR table reference is 022bdd3c. Reviewed the 29 calls to 022bdb88
against both implementations. None of the 21 constant IDs is 10. Variable
selectors in bb074, bb4b8, bbe88 and bccec choose 48/49, 54/58, 15/63 and
24/61. b95cc uses 65/29/16/59/62 or 64 and 66..72. Both attack selectors
use 20 or the 18 EUR table values 30..47. No script replacement in the
458-root walk. The isolated failing group is outside these game calls.

Other selectors into this table use shared 24 set immediately to ten plus
a clamped 1..6 or to 61/62, or local 14. Local constants exclude 21.
Computed offsets add an ordinal 0..4 to 49/56/127/132, a bit to 138,
or a masked byte to 100. No other selected name is absent. The native
preflight therefore cannot reject a live missing member on these inputs.
This is a provider and initialization comparison. It does not resolve
the whole command interpreter or infer DS continuation on invalid inputs.

### Recipe pool reuse and shape rejection (02025f00 remains open)

Run python3 tests/review_recipe_queue.py in native with WINCC. Extract the
125 tile offsets and palette submission from the private solo scripts.
Use the real 168-entry sprite pool, the 126 recipe parts, both single
image submitters, release, shared request queue and reset. Substitute
nonempty picture paths without reading files. Recreate each starting
state independently before the EUR or PC shape submission.

Both Linux and Win64/Wine have 126 pending after the first population
and still 126 after release. Reserve the 36 popup objects to shift pool
reuse and submit the same recipe destinations again without a drain.
The ring reaches 143. EUR then returns one with bit 10 set, whereas PC
hits the observed rejection without setting it. Inserting 02023188, as
Ov006_UpdateRecipeCards does when a recipe exists, leaves 126 before
the shape and both succeed with 127. This is a controlled schedule,
not an observed menu transition. It rules out a bound based on distinct
tile offsets or live sprite count alone. Closure requires a bound on
the actual release, reset and drain order across menu transitions.

### First chain link and score propagation (owner-boundary)

Supersedes the previous-record mismatch at 0228dc90. The verified ARM
subtraction of 24 bytes at 0228dca4 selects entry 31 for owner 32.
Both entries are inside the same 48-element array. Restore this one
lookup in the scoring callback. Keep the separate Serial Spell hand
filter restricted to a genuine preceding chain link. No pointer is
constructed from a serialized address. Unrelated owners still return
no match. This changes PC behavior for the demonstrated counterexample.

From native with WINCC run review_previous_zones.py with the EUR image
and review_owner_boundary.py and review_slot_routing.py without arguments
(all under tests). Linux and Win64/Wine independently give 8,192 first
link matches and 122,880 later matches with identical target reads.
The 1,289,216 query controls still pass. Replacing slot_selection.o in
temporary copies of both archives gives 262,144 additional checks using
the real owner binding and target reader. Cover all byte counts, both
players, all sixteen packed slot values and wrap from ring index 127.

Repeat the original routing corpus including the 24 changed decisions,
then pack slot numbers at bit one as consumed by the target accessor.
Use the actual 0228de58 level scorer on both sides, including the nested
previous-record lookup. The resulting 2,097,152 decisions agree per
target. 0228fa1c remains open for external filter coverage. These
fixtures exercise a controlled eligibility predicate only.

### Single-trigger promotion over the full primary array (promotion-range)

021e72a8 previously rejected counts above 32 even though the primary
producer and EUR array both hold 48 records. Bound the guard to the actual
array extent. The output count starts at zero and the only promotion
writes entry 32 before shifting individual records left. Even when the
source is entry 32 itself, the two 24-byte ranges are identical or disjoint.
The later shift may replace that output. Preserve this order exactly.

Run tests/review_trigger_limits.py with WINCC from native. Use the actual
EUR six-ID predicate and primary insertion routine. Compare the entire
event block, return and slot contents for every count 0..48, every first
match and no match. Linux and Win64/Wine agree in all 7,350 cases including
2,970 overwritten outputs. Observe the guard in a separate test copy
for five excessive counts, including UINT32_MAX, before any mutation.
The normal comparisons use the unmodified guard. Linux also passed GCC
undefined-behavior trap checks for this fixture and the previous owner
and routing fixtures. The 17th secondary insertion remains out of range
and is not part of this restoration.

### Forward transfer semantics (copy-order)

0229cd70 is a shared byte-copy provider. Test it on memory buffers only.
The EUR wrapper swaps its first two arguments and jumps to 02094688.
Run tests/review_copy_order.py with the EUR image and WINCC from native.
Verify all six wrapper words and assemble the pinned ARM source to compare
all 304 bytes against ARM9. An independent halfword model preserves the
outer bytes in merged stores. Compare entire guarded buffers, including
unchanged neighbors, over 85,148 alignment, length and displacement
combinations up to 4096 bytes per target. No ARM execution is claimed.

Disjoint ranges, equal pointers and lower destinations have the same final
bytes as memmove. For a higher overlapping destination the aligned word
path requires a gap divisible by four, and the halfword path requires at
least two bytes. Forward byte iteration reproduces both. With opposite
parities the extra prefetched byte only changes the result at gap one.
There the odd destination prologue runs first if needed and the remaining
copy preserves the source as it stood after the prologue. Keep zero-size
and negative-size handling. Do not read outside the supplied ranges.

tests/review_trigger_limits.py now links the current provider directly.
On Linux and Win64/Wine the previous 32,258 mismatches disappear. All
132,612 small buffers and all 7,350 promotion outcomes agree. Neither
fixture dispatches transport or other excluded callers.

### Sixth Sense request recipient (sixth-recipient)

02269ba0. The mode-9 duplicate mask remains possible at confirmation.
The missing condition was the identity of the recipient, not uniqueness
at the menu. The EUR and native effect tables map 1739 to Sixth Sense.
Checked 23 calls to 0226b094 and 11 to 0226b0b0, the two selector-18
shims. Other constants and resolver IDs differ. The generic scan at
02267a44 is called with 1367 and 16d5. Sixth Sense forwards the result
to the opposite side via 0226b0b0.

Run tests/review_dialog_copy.py from native with WINCC. On Linux and
Win64/Wine exercise the actual shared resolver through phases 80 and 7f,
the halfword shim with a local capture, and both request state machines.
The 144 solo pairs cover both side assignments, human and AI origin and
all ordered choices. When a human chooses, the AI recipient returns zero
immediately even on the 12 repeated choices. Independently check all
65,536 halfword masks per side on this early return. When the AI chooses,
the human receives 60h, giving exactly 5 and 6 in the two substitutions.

The existing 262,174 request comparisons remain green. Keep all six
one-bit human formatting stops as negative controls. They require a
different producer/recipient combination from a human versus AI duel.
No transport or external request router is invoked. This resolves the
solo formatter guard, not record-index provenance in 021ae4bc.

### Copy indices from deck creation through the prompt (021ae4bc open)

Run tests/review_copy_indices.py from native with the EUR image and
WINCC. Compare original and linked native deck setup on both sides for
every 0..80 main and 0..30 extra count, 5,022 states per target. The
largest initial index is 110. Also run the linked line reader and parser
over the 45 EUR puzzle tree leaves. Peak initial count is 23, before
the scripted field placements that use the ordinary index allocator.

For each setup and both puzzle players run the actual next-index allocator
256 times, checking the reset to lastIndex + 2. Carry each packed identity
through pc_insert_trigger and compare the EUR and PC prompt bodies using
typed text observers. Linux and Win64/Wine agree on 1,308,672 copies with
maximum record key 255. No network request or live prompt is sent.

This proves the card allocator bound, not that every trigger is built from
an allocated card. The same insertion operation accepts all 256 synthetic
keys from 256 through 511 without altering them. Direct consumers such as
022183b8 use the nine-bit value without a second lookup. These controls
stop before indexing any record. Retain the guard until provenance of all
direct inputs is established.

### Trap origin and secondary chain capacity (both open)

Run from native with WINCC, using the EUR image as the argument to
tests/review_knight_depth.py. Linux and Win64/Wine results per target:

* tests/review_trap_origin.py follows all five 0222831c trap IDs through
  the shared 0227ac64 setup and both versions of 02278780 phases 0..2.
  Observe setup, solo choices and both commands with eligibility and
  free zone supplied. Each version rejects 101600 stale keys. In 50800
  stable cases command 45 retains the spell slot. Moving the copy between
  phases 1 and 2 in 50800 controls makes the command carry the new pile
  tag 12..15. The initial identity check cannot establish stability until
  the second lookup. These relocations are injected. Keep 022555a4 open.
  tests/review_trap_scan.py still gives 258048 matches and 36864 differences.
* tests/review_knight_depth.py compares phase 11 of 021e3dac through the
  boundary before phase 12. Both scans use the linked eligibility path
  through 021fd81c with EUR card properties, and pc_insert_trigger with
  the actual secondary capacity. Compare all event bytes, return and
  append counts over 6400 pairs covering depths 1..16, both turn orders,
  two 1771 positions, disabled flags and active 13f2. In 50 depth-15
  cases both copies qualify and the second append returns PC_FULL.
  The observer stops there. No seventeenth record is written. This
  removes forced acceptance from the earlier example. The preceding
  chain is synthetic, so reachability in play and the general bounds
  for 021e2e80 and 02259420 remain open.

Initial harness runs lacked card tables. The direct build needs
CardData_SetWork and CardData_Load after opening the image. No production
change or ledger credit.

### Shape submission on a full ring (shape-capacity)

Restore 02025f00's unconditional busy bit after the submission attempt.
02022b74 rejects an empty name or a new destination in a full ring
without writing any entry. A matching destination still replaces its
entry. Keep the 32-byte name check and the queue capacity check. No
forced completion, extra request or synthetic callback in production.

From native with WINCC run python3 -B tests/review_shape_capacity.py,
python3 -B tests/review_recipe_queue.py and python3 -B tests/review_staged_queue.py.
Linux and Win64/Wine each pass 331776 shape pairs using separate EUR
and PC submission bodies over all positions and occupancies, including
720 nonempty refusals and 144 full replacements. Check all entries
and invoke accepted callbacks. The staged queue adds 460512 paired calls.

The 126-piece recipe replay with and without reset now agrees at 126
and 143 pending. Both versions return one and set bit 10. Native 6e
waits even after queue reset. An explicit new submission after reset
and its observed completion release the wait. No claim that normal play
fills the ring or automatically retries. Linking the updated unit beside
the old Win64 archive initially duplicated symbols. Use private archive
copies with freshly compiled members for both targets.

### File_Read availability predicates (read-services)

The EUR thread initializer at 02091e2c stores the integer one at
021a63cc. File_Read tests it for zero. Keep the integer caller ABI
despite the pointer spelling in OS_IsThreadAvailable.c. The tick and
alarm initializers independently set halfwords at 021a66c0 and 021a66d0.
Main_Init calls OS_Init (including OS_InitThread), OS_InitTick and
OS_InitAlarm before FS_Init. In the native reader initialize these
three fields on successful mount before the first file read. Starting,
suspending or completing transfer accounting no longer toggles availability.
An unmetered wait does not charge the next batch.

From native with WINCC, compile card.c, io_clock.c and File_Read.c
strictly into the host and Win64 archives. Run python3 -B tests/review_service.py,
python3 -B tests/review_read_services.py ../../../orig/baserom_eur.nds
and python3 -B tests/review_raw_files.py. Linux and Win64/Wine agree.

* Check ARM getters, stores, caller targets and order against the image.
  Compare 96 injected triples, all 65536 values per halfword, and 49152
  File_Read wait decisions including both parts of split reads.
* On a fresh process check startup, failed mount and successful EUR mount.
  Compare 2560 reads of CARD_Prop.bin to the raw image across five stages
  including submit and finish. The two measured batches each read 1280
  sectors. The alternate prepared-card mount was compiled only.
* Retain 3682 retry differences, 48 lock and 48 capture-context differences
  and all previous raw-file negative controls. These three predicates do
  not validate scheduling, capture ownership or sector error recovery.

### Capture status in the direct reader (capture-active)

02088d7c loads the active word at 021a524c. NNSi_SndCaptureInit and
NNSi_SndCaptureStop store zero. NNSi_SndCaptureStart stores one after
the channel setup. The return is tested for zero, never dereferenced.
For GX_DIRECT query the native capture or reverb owner as an integer.
An attached but idle driver does not reserve the channel. Effect ID
zero does. The older generated reader outside GX_DIRECT is unchanged.

Run tests/review_service.py, tests/review_read_services.py (EUR image),
tests/review_capture_state.py, tests/review_raw_files.py and
tests/review_copy_indices.py (EUR image) from native with WINCC after
rebuilding io_clock and effect_audio. Linux and Win64/Wine agree.

* Check ARM loads and stores, then 96 capture states with a minimal
  empty archive. Compare both sector branches using actual native
  capture transitions. Previously 48 presence checks differed.
* 7680 byte-checked EUR reads before, during and after capture. The
  three measured batches make 1032, 1280 and 1032 transfer calls.
  The 45 puzzle pairs and 1308672 generated copies still pass.
* Check channel occupancy across 300 silent driver probes including
  injected reverb. Keep 020379f8 open for unsupported IDs and unavailable
  starts. Keep 02037ab8 and 02038984 open for lock and retry semantics.
  No playback or hardware timing claim.

### Raw ROM spans (raw-spans)

01ff8000 addresses the immutable card by position plus offset. Use the
whole mounted image within its 128 MiB bounds. Prepared packs preflight
the entire span before copying adjacent entries, so a missing interval
cannot leave partial output. Keep negative lengths and invalid addresses
out of the copy. A zero-byte request still takes and releases an ID.

02090b54 initializes the two OS_GetLockID words to ffffffff and ffff0000.
Mirror their MSB-first allocation and OS_ReleaseLockID in the synchronous
card provider. Hold the ID across the sector cost and transfer. The host
has no DMA cache or second CPU. This is a local ID pool, with no claim
about hardware timing or use of IDs by other DS services.

Rebuild card.c on Linux and Win64 and run python3 -B tests/review_raw_files.py
and python3 -B tests/review_read_services.py ../../../orig/baserom_eur.nds
from native with WINCC. Both targets pass 4290 paired reads including
1024 cross-entry successes, 65 empty successes and 2145 refusals when
all 48 IDs are held. Check individual ID reuse and a one-byte gap.
Compare a guarded 1026-byte window at both ends of all 5176 FAT ranges
with a separate file read, 10352 matches per target. The 7680 File_Read
comparisons still pass. This does not resolve 02038984 retry behavior.

### Retry a temporarily refused sector during capture (sector-retry)

02038984 restarts the outer capture loop after a failed transfer.
Keep the optional sleep, recheck readiness and retry at the same offset.
01ff8000 can now distinguish missing backing from unavailable lock IDs
through card_has_span. A permanent hole or an invalid host buffer still
returns an error. Without capture a failed read returns the completed
length. Use remaining lengths to avoid overflowing the end test.

Rebuild card.c and io_clock.c on both targets. Run tests/review_service.py,
tests/review_raw_files.py, tests/review_read_services.py and
tests/review_copy_indices.py from native with WINCC and the EUR image for
the last two. Linux and Win64/Wine agree.

* All 33664 original trace pairs now match, including the 3682 former
  retry differences. Inject one to three refusals at each of sixteen
  offsets for both paths and every initial scanline. All 25248 capture
  sequences resume. Compare 2104 more sequences with one to four busy
  replies before a transfer and subsequent retries. Match sleeps,
  transfer order, offsets, bytes and result. The busy input is supplied
  to both versions. The actual 02037ab8 provider still differs in 48
  separate probes and stays open.
* Check a missing second sector and real image end guards. The 4290 raw
  pairs, 10352 file boundaries, 7680 File_Read comparisons, 5022 deck
  setups and 45 puzzle pairs still pass. No timing or scheduler claim.

### FS_OpenFile on the mounted solo ROM (rom-open)

FSi_SendCommand uses mask 0x1fc, so both path lookup (4) and FAT
open (6) finish synchronously. FSi_FindPath selects the archive and
func_02096c08 walks components from the root on this mount. Resolve
against the validated FNT, retaining the FAT ID rather than the order
of traversal. Represent the sole archive by token 1. Mirror 020967bc,
02096794 and FSi_ReleaseCommand in the handle, including the argument
area. Failed lookup leaves caller memory intact. Move # substitution
to the explicit localized opener for game text and mail.

With strict direct builds on Linux and Win64/Wine run review-file_ranges,
review-mail-rows and python3 -B tests/review_raw_files.py from native.
Also rerun review_read_services.py and review_copy_indices.py with the
EUR image. Per platform the results are as follows.

* Independently enumerate 5152 file IDs and ranges. Check the original
  paths and nine variants each, including missing directories before
  parent traversal, mixed case, separators and unknown archive names.
  Zero discrepancies in 618240 seek checks, initialization, flags or close.
* Compare 16 opens using the EUR path and fast-open bodies with command
  doubles, including an out-of-table ID. All 4290 raw reads agree.
* Compare three templates against explicit names in six languages,
  reject two invalid language values and retain all 732 mail rows.
  The two read regressions pass with 10352 boundaries and 5022 setups.

This evidence covers the mounted EUR image. The optional prepared
pack has synthetic ordinal IDs. No scheduler timing equivalence is inferred.

### GraphicsLoad_Run map-only transfers (still open)

Run tests/review_plane_order.py with WINCC after rebuilding graphics.c,
then review-banks and tests/review_staged_queue.py. Linux and Win64/Wine
agree. Bind the real GraphicsLoad_WriteMap to the two-cell copy recorder
with pointer-width addresses and unsigned left shifts. The BGDT type
byte selects the division mode, while the separate format byte at +10
controls wide records. Offset -1 skips the tile copy but still enters
unsigned division. Palette -1 skips PALT but contributes the signed
bank shift. Compare complete halfwords after the final narrowing.

* All 65536 possible cells match for each combination of two depths
  and enabled/disabled tile and palette offsets, 524288 per platform.
  Inhibited tile bytes are intact. The original matrix now has 2512
  matching outcomes including the 512 former stops. Retain the 2560
  truncated-input guards, 6662 bank checks and 460512 queue calls.
* Keep the row open. The 48 extended OBJ cases still target nonzero
  8192-byte offsets beyond the visible OBJ bank on EUR. No assumption
  that an out-of-bank transfer aliases slot zero is justified.

### Rope of Life battle events (still open)

Run python3 -B tests/review_rope.py with WINCC. Keep the 162 paired
sequences and 432 capacity stops. In a separate fixture use the linked
battle sender, reaction batches, list dispatch for 14a7, grave lookup
and copy list. Observe unrelated effects and allow every monster
and eligibility check. Model each hand departure as removing one card
and emitting 1d, the active branch of Ov002_QueueHandCardDeparture.

Step 2 of Ov002_ResolveBattleDestruction brackets two possible
Ov002_SendBattleDestroyedMonster calls with 021e2b3c and 021e2c5c.
Exercise both calls, both owners, all slot pairs, both eligibility
bits per event, fresh and nested groups, blocked and unblocked starts
and hand counts 0..8. A fresh unlocked group clears the previous count
at entry. A blocked start preserves the battle events. A nested start
can append discards but those do not match type 16 hex. Linux and
Win64/Wine agree on 28800 sequences and a peak of two matching copies
in this single-battle fixture. This does not exclude prior battle events
in an already active outer group across battle steps. Keep the eight-copy
guard and the unproven status.

### GraphicsLoad_Run ordered transfers (graphics-blocks)

Walk from headerSize for count blocks, skip unknown tags, and dispatch
PALT, BGDT and OBJD independently. This removes a second palette write
in BGDT and bounds tile reads by the current record. The map format at
+10 selects two-byte sums or four-byte tile/attribute pairs. Preserve
the host sprite view for interior pointers. The cache flush is implicit
with synchronous native memory. A non-OBJ layer receives the metadata
but no OBJ tiles.

In the direct adapter, use the actual slot displacement instead of
overwriting the first 8 KiB. GX_BeginLoadOBJExtPltt selects 06890000
or 06894000 and GXS_LoadOBJExtPltt uses 068a0000. Retain the upper half
of F/G/I separately. Only expose neighboring G/H when mapped for LCDC.
The last two sub slots are beyond I. Tests compare requested offsets
and native storage effects within the bank model, without claiming
cycle timing or general DS bus behavior.

From native with strict direct archives and WINCC, run python3 -B
tests/review_plane_order.py ../../../orig/baserom_eur.nds, review-banks,
review-backgrounds and tests/review_staged_queue.py. Linux and Win64/Wine
agree per target.

* EUR dispatcher and child bodies with address-width copy observers
  versus the direct loader on both engines for all 1666 solo graphics
  files. Compare palettes, maps and tiles including untouched bytes,
  and sprite counts. 747 maps including two wide, 916 sprites, three
  palette-only files. Full-sheet fixed rectangles use 32 or 64 cells
  per axis as required. No online resources in the fixture.
* 2560 matching plane outcomes including the 48 previously folded
  offsets. Check 12288 OBJ destinations with F/G/I, adjacent banks on
  and off, eight encoded slots and all aligned 32-byte spans. Check
  simultaneous BG and OBJ palettes on both screens in both orders
  with a 16-byte count override. Retain 524288 cell comparisons.
* Keep all 2560 shortened-buffer stops. In 2364 additional prefix
  probes with reordered and repeated blocks, compare the state at
  the native guard with the safely backed complete EUR prefix. Never
  run an out-of-range reference read.
* 6662 bank checks, 1412 map origins, 2056 fills and 460512 queue
  calls pass. Also run the plane fixture with GCC undefined behavior
  and strict bounds traps on Linux. No address sanitizer result.

### 020379f8 capture start and callback selection (capture-start)

Keep the signed halfword at 020fe480 distinct from the full-width
callback mode at 021023c0. The setter precedes NNS_SndCaptureStartEffect,
so a failed start can still clear the 192-byte history and select a mode.
An attached archive supplies the manager handle. Use the actual allocation
of two planar buffers totaling 0x3000 bytes as the native start boundary.
Existing channels switch without reallocating. Detach releases the buffers.
A nonnegative reverb state still excludes a start. The window thread owns
the mixer, without emulating IRQ masking or the hardware decay register.

From native build effect_audio.c strictly for each direct archive. Run
tests/review_capture_state.py, tests/review_service.py,
tests/review_read_services.py with the EUR image, and tests/review_raw_files.py
using python3 -B and WINCC. Linux and Win64/Wine agree.

* Compare the EUR setter and caller with allocation success and failure.
  All 300 transitions agree including 20 formerly unsupported modes and
  three former false successes. Compare 13 consecutive calls including
  retries, signed truncation, default callback and unchanged modes.
* Compare 960 deterministic synthetic stereo buffers against the three
  original callback bodies and bypass. Check samples and retained state
  across lengths 2..3072, including both sides of 24. Mode 2 feeds back
  raw sums except for the clipped final group. Mode 1 retains clipped
  differences only at the callback boundary. Check a single native frame
  followed by 3073 silent frames. Linux bounds and undefined behavior
  traps pass. Compile effect_audio_test.c on both targets without running
  its soundtrack integration.
* Keep all 33664 sector traces, 7680 image reads and 4290 raw reads.
  The independent 48 busy-provider differences still belong to 02037ab8.

### 02037ab8 delegates the stream wake and busy result (original)

Compile the unmodified EUR thunk in direct io_clock.c. It forwards the
wake argument and returns the provider result. The legacy non-direct
clock is outside this review. In the native provider, validated resident
PCM8 streams borrow 512-sample rows instead of copying the same planes.
0203bdec initializes the lead to three. 0203b8fc uses an eight-slot ring
and stops filling at seven. 0203af58 sets the end bit. Service each wake
after taking the pressure snapshot, so the next poll observes progress.
There is no background SDAT archive transaction on the window thread.

Strictly rebuild io_clock.c and pc/effect_audio.c. Run review_service.py,
review_read_services.py with the EUR image, review_capture_state.py and
review_raw_files.py from native with python3 -B and WINCC. Linux and
Win64/Wine agree.

* The same observer now sits below the two thunks. Compare 96 delegate
  results, 33664 sector sequences, 25248 failure sequences and 2104
  delays. This includes the former 48 differences.
* Separately call the linked thunk with the actual stream provider.
  Compare 02037a70, 02037ac4, 0203c3dc and 0203b830 with synchronous
  archive completion, validated headers and the four native stream
  owners. Test all combinations of lead 0..7, stopped and exhausted,
  with and without wake. 15198 busy and 4802 ready. Compare every
  frame of eight synthetic impulse streams across ring wrap and end.
  The service probes also pass GCC undefined behavior and bounds traps.
* Force contention at 32728 Hz and check the next 1536 bytes against
  the raw image with both wait settings. Retain all 7680 ordinary reads,
  10352 boundaries, 4290 raw reads and 300 capture transitions.

This validates the thunk and observable polling in the resident driver.
It does not establish ARM thread scheduling or async archive timing.

### Manager enable bits (Sound_PlayEffect and Sound_PlayMusic, still open)

Mirror the successful 02034d58 initialization and the disabled state.
Check the outer gates before resolving an ID and the 02037780 gate
after resetting the request status. Test before open, after a failed
open and after close. With WINCC set, review_voice_slots.py matches
all 65536 manager masks for both wrappers, 73728 music requests and
512 effect requests with a silent driver on Linux and Win64/Wine.
review_voices.c retains 3670016 status and 10752 pitch comparisons.
Capture, service, stream and raw read checks pass on both targets.
Driver allocation and replacement still need independent evidence.

### Automatic kind-3 effect allocation (Sound_PlayEffect still open)

All 156 EUR effect records have priority 64, zero variant and group
bytes and limits 1..3. The old resident allocator took the first free
entry in 4..27. Use the last free entry in 4..19, the oldest matching
entry at the limit and the oldest effect on overflow. Keep request
bits separate from voice state. Mark starts pending until the first
mix and apply pending pitch and gain there.

* From native with WINCC, review_voice_slots.py compares the real pool
  against 0203694c, 020366b0, 020353cc and 02036c6c. Adapt table
  addresses and field names, trap the unused zero-ID branch. Across
  100000 synthetic automatic requests with intervening releases and
  starts, 19980 vacant, 54706 reused, 24634 priority refusals and 680
  pending refusals agree on Linux and Win64/Wine. Check busy exclusion,
  deferred pitch and gain, one-frame fade and release. GCC undefined
  behavior and bounds traps pass too.
* Link tests/review_effect_requests.c with the direct archive on each
  target and run from build/solo with the EUR image path. 101 simple
  records accept, release and reuse slot 19. Filling and overflowing
  the pool gives 85 expected replacements. No archive samples mixed.
  Capture, service and raw read suites also pass on both targets.

This covers the resident automatic subset. Repeat delays, explicit
slots, unsupported sequences, resource exhaustion and deferred music
remain outside this comparison. The first mix approximates the EUR
update tick. Neither wrapper is promoted.

### Trap monster destinations (trap-destinations, 022555a4)

The previous 36864 differences came from treating every tag above
11 as occupied. Preserve the EUR 20-byte stride for the FindCard
locations 0..15 and the 0x1000 miss. Starting at 12 the low 13 bits
come from hand words 0, 5, 10, 15 and 20. The subsequent bit-20
update is four words further on. Read it again after movement and use
the original WriteSlotFlag alias and queue semantics. No indexing
past slots[11]. Retain a guard for malformed tags above 16, outside
the board, saved monster slots, piles, hand, miss and free spell zone
results. A missing effect returns -1 and fails the owner comparison.

Run from native with WINCC, on Linux and Win64/Wine:

* python3 -B tests/review_trap_origin.py still produces 50800 stable,
  50800 relocated and 101600 stale cases on both sides. The scan now
  agrees for the relocated locations regardless of reachability.
* python3 -B tests/review_trap_scan.py ../../../orig/baserom_eur.nds
  compares 1253376 scans, no differences. Vary occupancy including
  nonzero high bits, move result, a flag change during the move,
  both owners and turn orders. Compare ordered calls, descriptor
  fields, full duel after flag writes and queued command words.
  The second fixture links both scanners to the direct movement
  engine, actual effect chain lookup and EUR card tables. Compare
  result, duel, events and queue for 19200 cases with all five trap
  IDs, 16800 nonempty queues and 2400 destination flag commands.
  The generated host fixtures also pass GCC undefined behavior and
  bounds traps. The linked archive itself uses normal release flags.
* bash tests/review_departures.sh ../../../orig/baserom_eur.nds still
  passes, including 3072 slot flags and 34560 slot departures.

### Copy prompt halfword and command 49 (prompt-halfword, 021ae4bc)

The EUR instructions at 021ae4c4 use 022d0250 + 4*index, load a
halfword and keep its low 13 bits. Command 49 receives the original
index. Preserve the full nine-bit domain. For 256..511 the address
falls in pair or value of nodes 0..127. Use those typed members and
check the resulting ID before the 3040-entry external name mapping.
Keep the ordinary records path. This removes the need to assume that
all inserted keys came from the initial allocator.

From native with WINCC run tests/review_copy_indices.py with the EUR
image. Verify the instructions, literal and 22 direct calls against
overlay 2. Eleven callers extract a nine-bit trigger field and four
extract a nine-bit selection field. Five use FindCopyByCardId. One
combines an eight-bit list index and side. The remaining 02241fec
reads player effect 1415, supplied in both battle destruction branches
as twice the opposing card index plus side.

Linux and Win64/Wine each retain 1308672 allocator comparisons. For
each high key, compare all name inputs 0..7039 with the raw EUR byte
offset and the original key at the text sink, 1802240 matches. Verify
514 guard stops separately. Never index the original C records array
past 255. The high keys are synthetic, with no claim that a normal
deck allocates them. No equivalence claimed for missing name resources
or malformed keys outside nine bits.

Compare 528000 prompts using loaded EUR name and dialog tables for
five languages, all 15 formats and all supported IDs. Independent
first-token substitution matches the emitted bytes and every result
fits the 256-byte buffer. The instrumented host fixture passes GCC
undefined behavior and bounds traps. Retain review_dialog_copy.py
and review_screen_routes.py on both targets, including the 262174
request comparisons and 258048 screen dispatch pairs.

### Kind-3 script command loop (card-loop, 02024630)

Restore the EUR continuation for command 60. A decoded request consumes
three words even if the replacement returns zero. Keep the invalid
relocation guard. The provider retains ownership of its archive slots.

From native with WINCC run review_card_steps.py, review_scene_domain.py,
review_track_rows.py and review_scene_member.py under tests with the EUR
image, then review_model_failure.py and review_recipe_queue.py without
arguments. Rebuild card_update, card_model, card_shape, script_providers
and script_data in both direct archives. Results on Linux and Win64/Wine:

* 155520 matching single steps and 512 matching sequences. Extract the
  entire EUR switch, timer and six motion updates, adapting record layout
  and pointers. Compare the PC wrapper and loop with ordered observations
  for common commands, operand reads, providers and motion. Compare the
  card, pool, context and shared dirty word. All 2409 card-specific sites
  in the 458-root walk are represented with controlled operands, including
  waits and failed loads. Add 4c and 5c, direct texture mode and both
  transfer comparisons. The generated host tests pass GCC undefined
  behavior and bounds traps.
* Separately run the linked 69/42/f0 sequence in group 101 twice through
  the stop. Use the real relocations of all 18 track commands in groups
  1, 82 and 94. Stop after each command, check its cursor, timer, archive,
  selected tracks and heap balance after disposal. The one-node plane
  and guard are a matching pair from the EUR views. Guard 9 has no
  float variant. The wider track-rows test covers all 614 views with
  4936 swaps, including guard 9.
* The 1024 failed replacement mount cases now advance identically.
  The 256 synthetic borrowed release differences are unchanged. All
  three scripts with 60 use owned planes, as checked by track-rows.
  For 42/43 retain the scene-domain test of 1031 loaded models, eight
  child sources and three absent containers. File-fit refusal clears
  active and advances. The 128 forced failures of mounting an already
  loaded model still stop on PC. Every applicable shipped container
  mounts. The excluded group-12 row 21 still stops at the missing
  animation guard. Its sole immediate use is outside the actual effect
  selectors established in scene-domain. No guard was removed for
  missing model members or a null model target.

This comparison uses the same EUR script, resource and valid pool domain
as scene-domain and track-rows. It does not claim matching behavior on
corrupt archives or a complete visual replay of all scripts.

### Retained list selection (pile-register)

For the sole ffff table entry at 022cb964, the missing switch arm in
02253390 has a defined machine result. The branch at 022533a8 goes to
02253418 with r7 unchanged. OpenCardList sets r7 to player at 021af9d8.
Both clears, ListCards and its binary search preserve it. The other
dispatch, CountListableCards, sets r7 to player at 022536f4. The loop
therefore adds no card for side zero and exactly index zero for side one.
This also covers retained action 1 outside the four piles without assuming
that all selection producers recompute the action mask. For game areas
0..15 the sentinel opens with phase area-11 (or fixed deck), below
the phase 6 threshold for further AI dispatch.

Run tests/review_pile_selection.py from native with the EUR image and
WINCC. It verifies the relocation sites and ARM path, runs the local
opening body with screen submission recorded, and compares 724 fresh and
185344 accumulated cases per target. The original C reference runs only
for assigned counts. For other areas the ARM model checks all list and
tag bytes including the last saturated write and the saved count. Values
16..31 are extra packed-field probes for manual opening and count only.
Linux, Win64 under Wine and the UBSan host harness agree.

### Filtered copy and related cursors (filtered-copy)

The second cursor can return -1 while the displayed one is valid.
Ov006_GetShownAmount at 021b6dac takes the displayed list base using
the source picture flag and loads byte 2 after adding four times the
index. For -1 that byte belongs to the last entry of the preceding
array in CardStore. Read the corresponding named member directly,
without forming an out-of-range pointer. Preserve the first cursor
check and the move even when the stale source view has zero rows.

From native run tests/review_copy_drag.py with WINCC and the EUR image.
The test checks the ARM function, models its byte load within CardStore,
compares all 256 amounts for the ten list and picture combinations,
and checks 512 stale related-page cursor adjustments including scrolling
when the byte is one. The 128 filtered drags and 128 controls use real
movement and compare the entire store and page in edit and tune modes.
Linux, Win64/Wine and the instrumented Linux fixture agree. The solo
move section of tests/review_solo_ui.py also passes 518400 pairs and
the independent empty-source case on both targets. No trade exercised.

### Rope of Life across repeated batches (open)

Pass the local EUR image to tests/review_rope.py from native with WINCC
to add 3456 repeated-batch cases per target. Use actual card properties,
monster and 021c33e4 eligibility, grave lookup, battle sender, reaction
storage and list callback. Populate the grave with 32 different eligible
cards for each side. Group 1..32 events in pairs, varying an outer group
(absent, closed before start or still open), blocking and 0..8 discards.
The event fields and group lifetime are constructed, effects recorded,
and hand removal modeled as before.

Linux, Win64/Wine and the instrumented Linux fixture agree. Without an
outer group at most two survive. Closing the outer group before an
unblocked start clears the list. A blocked start can retain the complete
group. In an open outer group an unblocked discard replaces slot 32
at saturation. Check every ordered card and 2160 completed starts.
Stop 1296 oversized cases before the copy loop. The real filters admit
up to 32 entries, so a filter bound cannot justify the eight-entry
record. A ninth entry needs at least five destruction passes in this
model. Whether an outer group can span those passes in play is unresolved.

### AI reply duplicate scan (0228bcd0 open)

The signed BLE at 0228bd08 skips the scan for a nonpositive count.
The conditional return at 0228bd30 precedes the increment and the
signed BLT. Defer the capacity guard to the first unavailable record
so an earlier matching side and ID still rejects the candidate.

Run tests/review_battle_choice.py from native with WINCC and the EUR
image. Verify the ARM loop, both bases and read all 655 input IDs
from the five tables. Force type 23 for this branch test, vary side,
first matching position 0..15 with earlier near misses, six positive
oversized counts and three negative bit patterns. Compare 188640
additional traces and the original 827944 battle decisions per target.
Observe the native guard before entry 17 in 1310 no-match cases,
without running a reference read beyond the array. Linux, Wine Win64
and the UBSan Linux harness agree. The producer bound for oversized
positive counts without an early match is still missing.

### Menu close and wrapped reward rows (reward-lines)

Restore every call at 022a2268 including continuation IDs. The unsigned
load, subtraction and setter at 022b0444 produce word indices 1023..1027
for kinds 1..117 with bit 15 set. From 021064a8 these address five words
starting at 021074a4. Sound_Start gives 02106a58 to 02034d58, which
assigns base+600 to 0219d06c. The second worker in 0203abe0 uses this
pointer plus 600 as stack top. Model just the addressed guest words as
separate scratch storage. Preserve the word OR for any initial pattern,
including repeated writes. No continuation touches the save or a native
thread stack. This establishes the menu's writes, without simulating
concurrent DS worker stack contents. Retain the guard on other unsupported
indices. The earlier bonus evidence for ordinary saved flags still holds.

From native with WINCC run review_reward_close.py with the EUR image,
review_reward_frames.py and review-bonus. Linux and Win64/Wine agree.
Verify the machine instructions, all 59904 fresh reward closes including
38974 continuations, both handle releases and display bytes. The full
menu fixture compares 347136 steps (modes -80..32), including confirmation,
rank removal, cursor changes, fades, busy and touch handling, button
priority, dialog result and ordered calls. Adapt the two pointer views
and MMIO in the reference. Both close and menu fixtures also pass host
UBSan. The 696320 payout frames include 121084 continuation additions.
The linked setter matches 59904 scratch writes against the original with
1028 backed words. Another 1024 linked menu closes compare the complete
save and scratch range after mixed primary and wrapped rows.

### Zone lookup order and primary tail (02259420 open)

Run tests/review_zone_binding.py with WINCC and the EUR image. The
instructions at 02259628 compute 022ce588 + 24*(depth-1), so depth
zero selects entry 31 in the shared array. Bind that record. For pile
queries, absent hand cards and the other player's hand, 02259124 never
uses the address. Defer the depth check to requests that forward it.
The ARM hand and signed slot gates at 022596ec and 02259718 also precede
indirect calls. Skip native filter resolution for rejected positions and
unsupported modes, including when no owner is installed.

Linux, Win64/Wine and the instrumented Linux harness match 1270408
zone queries, including depth zero, stale filter tokens and unused
predecessors. For unused out-of-range depths supply a valid unused
reference pointer. Check 77 permitted kind/reference mappings against
symbols, relocated EUR literals and linked native function pointers.
Exercise both manual initializers on the 30 included slot callbacks.
3332 linked checks use 02216530 and 02244b08 with borrowed owners,
hand bounds, occupied slots and a previous choice. No held predicate
is called. A required predecessor above depth 16 remains unproved.

### AI owner reload and two live filters (0228fa1c open)

Run tests/review_slot_routing.py from native with WINCC and the EUR image.
0228fa28 passes the original owner to the mask walker. For 1a98,
0229036c reloads the owner before testing the halfword at +12. The
previous native local incorrectly retained the earlier pointer on that
path. A paired test failed before the fix. Rebind during each of the
22 predicate visits in turn, retaining the initial argument of the
walker, and vary old and new cancellation flags, side, depth and both
halves of the mask. All 11264 decisions now agree along with 2097152
existing routing pairs. Rebinding here is injected, not a claim about
a particular predicate changing the owner during play.

For Ground Collapse (1432) and Seismic Shockwave (1aa9) compare EUR
callback bodies and the EUR mask walker with the linked type-10 AI
path. Exercise both players, 1024 availability patterns, occupied and
flagged slots, and zero to two prior choices. Check opponent-first
fallback, PRNG advancement, selection fields and unchanged selection on
empty masks. All 12288 checks including 458 empty masks pass on Linux,
Win64/Wine and the instrumented Linux fixture. Other predicates are not
covered by this integrated test. Keep the row pending.

### Solo departure consumers (02218fa8, 021e105c)

Extend review_departure_bits.py through the linked reaction queue.
Enumerate the 14 upper bits for tags 8/9/11 and the upper halfword for
tag 28. With distinct synthetic text labels, 458752 EUR/native prompts
agree. Shadow of Eyes and D.D. Trap Hole give the expected slot decisions
for 196608 pairs across sides, face states and tags.

Check the eleven deck IDs against the EUR effect table. Only 13e3 has
an activation predicate in that column. It fails on the empty field and
passes with a target. Of 1572864 local attempts, 1441792 promote. Check
the entire original payload in both records before normalizing those
two fields to compare the remaining event state. Linux, Win64/Wine and
the UBSan Linux harness agree. Both producers remain pending because
the differing bits survive promotion and later uses remain unproved.

### Primary duplicate before capacity refusal (021e2e80, local only)

When the recorded count exceeds 48, EUR can still return on a duplicate
18ec before accessing the first invalid entry. Bound the local scan by
both capacity and count, then refuse any out-of-range append. In
review_trigger_limits.py vary five oversized counts, all 48 positions
and keys 2 through 511. All 122400 duplicate returns leave the event
block unchanged. The 244800 misses (different ID or key plus 512) are
native guard checks only. Never run EUR beyond the valid prefix.

Linux, Win64/Wine and the instrumented Linux fixture also pass the
238041 insertion, 7350 promotion and 132612 copy comparisons. Rerun
review_departure_bits.py on both rebuilt archives. No change in results.
This does not establish reachable list depths or validate overflowing
appends. Keep the row pending.

### Collected Power placement and cleanup (148d)

With the EUR image argument, review_equip_chain.py also runs a linked
solo fixture. Activate 1318 directly from hand via 022583b4 or set it
first and activate via 02258168. Check the queued placement, flip or
player flag, the promoted record and the real eligibility predicates.
Both routes yield an active equip with bit 1 set and a matching record.
At resolution step 6 with depths 2 through 16, compare the full previous
record for matching and different slots. Only a matching link receives
the target. For the base case, first exercise step 100 on the equip
above it. Command 39 clears bit 1 and advances the serial. Resolution
then queues 42, links the slots with kind 10 and exits after retry.

All 3100 combinations pass on Linux, Win64/Wine and the instrumented
Linux fixture. The paired test still reports 264198 completions and
6138 stops. The fixture selects command phases after presentation waits,
supplies the chain ordering and resets reactions before a later flip.
It does not prove that every possible producer of bits 1 and 2 preserves
a predecessor until cleanup. Keep the row pending.

### Explicit resident effect slots (Sound_PlayEffect open)

Follow 0203694c for requested slots 0..15. Limit one selects entry
4 + slot directly. With larger limits count eligible occupants sharing
the slot, keeping a matching ID as replacement candidate. Automatic
requests only count matching automatic voices. Keep the priority and
pending-start checks after selection.

* review_voice_slots.py now runs 200000 silent requests. Linux,
  Win64/Wine and the Linux UBSan harness agree on 39785 vacant and
  71445 reused entries, 78902 priority refusals and 1314 pending
  refusals. Of the successes, 5540 use pinned and 28769 use shared
  explicit slots. In 8554 other cases EUR would dereference a null
  candidate at the limit. Stop the reference there and separately
  check that native refusal leaves the pool unchanged.
* review_effect_requests.c against both rebuilt archives checks all
  16 slots for 101 supported records, with release between calls.
  1216 pinned and 400 shared requests pass along with the 85 automatic
  replacements. No archive samples were mixed. Capture, service and
  synthetic stream checks pass on both platforms.

Six supported records have nonzero repeat delay. Release between
requests does not test their live timing. Unsupported sequences,
resource exhaustion and the unmatched full-slot case remain open.

### Resident effect repeat delays (Sound_PlayEffect open)

Count blanks in a wrapping halfword while the manager is enabled.
gSharedState is at 021040ac, offset 308 from 02103da4. Its sound
callback at +c runs before the display callback at +4. Follow
Main_RunLoop by consuming the ticks before LoadQueue_Run(1). A repeat
tests the selected live entry's signed delay against the raw elapsed
count. The foreground update subtracts 1..4 from each nonzero delay
and resets the count. Replacing a different key starts a fresh delay.

* review_voice_slots.py extracts the timer arithmetic from 020351e8,
  02035954 and 02036d7c. Compare all signed byte values, 16 delay
  settings, elapsed counts 0..32 and a full halfword sweep at delay
  30. All 200704 decisions and updates plus 65536 blank increments
  agree on Linux, Win64/Wine and the instrumented Linux fixture.
* review_effect_requests.c fills the allowed voices for each of the
  six delayed resident records. Confirm refusal until the exact tick
  both across consecutive blanks and through pc_finish_tick. Observe
  the count inside the display callback. No archive samples mixed.
  Both targets pass, including the blank, voice, capture and service
  regressions.

This covers the resident delay step with the normal foreground update.
The scanline-dependent skip in 02035954, unsupported sequences, resource
exhaustion and the null candidate at a full slot remain unproved.

### Rope of Life through battle and reaction dispatch (open)

Run review_rope.py with the EUR image. Check both ARM calls to
021ded8c, the step 10 and 11 table entries and all four relocated
calls to Ov002_RunBattleStep. The damage request returns when step 8
advances to 9. Exercise the other three routes at 02265d24 state 22,
02299b5c state 2 and 022663cc state 6. Supply six consecutive pairs
of saved participants at step 10. Run destruction, check the exact two
event words and execute command 32 after the presentation wait.

On each of the first five passes resume both negative answers at
reaction step 2 through 021e73a4. Step 50 clears the count after the
second answer even with an outer batch open. Check dispatcher idle,
advance to step 11 and run its first substep. On the sixth pass select
14a7 at step 11. Check the flip, promotion, blocked reactions, start
callback and actual hand departures (commands 3f and 36). Verify the
ordered copy keys after 1..8, 20, 40 or 60 discards. With two negative
chain answers the count clears before resolution. Separately inject a
rejected link at chain step 6 and verify command 39 and re-offer before
declining the remaining reactions.

Linux, Win64/Wine and the instrumented Linux fixture pass 39600 starts
and 237600 destruction passes with at most two copies. This narrows the
earlier 32-copy construction. An outer batch alone cannot preserve the
events across these response exits. The test supplies battle inputs and
choices, skips presentation and does not prove that other activations
or interruptions always clear the count before battle resumes. Keep
the eight-copy guard and the pending verdict.

### Rope of Life from damage calculation

Start the three local routes at step 7 with two face-up 0xfa7 copies.
Save the attack choices, run command 16 (hex), decline both reactions
and check equal attack and both destruction flags. Execute both 21
snapshot/removal commands after presentation, check the exact copy keys
and empty slots, then reach step 10 through damage and after-damage.
The 39600 starts now cover 237600 passes from live field slots.

An additional 9900 passes seed 0..32 older destruction events with and
without an outer group. The tag 13 (decimal) prompt clears the batch
after two declines, leaving only two fresh events at destruction.
In 300 isolated command 1f resumes, both stale destruction flags clear
and step 10 emits nothing. In 900 attacker substitutions at substates
0, 2 and 3, execution reaches step 11 without a new event.

Linux, Win64/Wine and the instrumented Linux fixture pass. Presentation,
the producer of 1f and arbitrary intervening card activations are not
covered here. Keep the pending verdict.

### Step 9 resume from 1370

Start at step 6 substate 3 with the revealed defender. Check tag 20
(decimal), primary identity and promotion. Enter single-link resolution
directly and run through step 6 of the resolver. With one free spell
zone, verify 3d, 42, 36 and 1f (hex) in order, the moved card and the
kind 10 link on the attacker. With all five occupied, verify 31 and
1f and the defender in its owner's grave. Execute the resume and check
that step 10 emits no battle destruction even in the full-zone case.

Linux, Win64/Wine and the instrumented Linux fixture pass 1500 moves
and 300 destructions. The fixture skips presentation, intervening chain
offers and post-effect cleanup. This covers both outcomes of the 1f
producer but leaves the general Rope of Life bound open.

### Rope of Life after rejected grave actions

The implication "finished local choice clears the reactions or starts
a chain" fails for constructed grave states. With a tag above 5,
02259b4c keeps 1aac and 1b2c. Verify both EUR table rows at 022c819c.
For mode 2 tag 0 the 193 sorted EUR entries at 022be1ac have no 1aac
row. The 1b2c activation uses 0220e3c8 and needs an attack event.
Test both sides, with and without that event, both choices and a 15ff
restriction on neither, the earlier or the last copy (48 controls).
Blocking the last copy removes both from the list. Blocking only the
earlier one leaves both listed. Selecting the restricted copy through
02258500 state 2 sets the response result but creates no primary entry.
The dispatcher goes idle with the previous event words intact.

Use that exit at the damage prompt and again after destruction, keeping
the real queue between six step 7 starts. Without nesting, step 8 clears
the earlier events. With an outer group, the six pairs accumulate.
Check slot activation eligibility, promotion with the initial tag 13,
three discards and all twelve ordered keys at start substate 2. Stop
before dispatching the copy loop. Linux, Win64/Wine and the instrumented
Linux fixture agree on 600 sequences including 300 oversized lists.

The fixture supplies the group, two 1aac copies, the 15ff restriction,
individual choices and fresh combatants. It does not show these can
coexist across six attacks in a legal duel. A general bound now needs
an independent restriction on group lifetime or reachable inputs.
Keep the guard and pending verdict.

### EUR card domain and response reentry (Rope of Life)

The previous twelve-copy construction depends on a noncatalog card.
Check CARD_IntID against every CARD_Prop record in the local EUR image.
The 3040 lookups give 1459 distinct nonzero cards and the zero sentinel.
Both 1aac and 1b2c map to zero. Neither occurs among the 6037 entries
in the three sections of all 143 supplied YDC files. Card_HasSameName
does not alias any catalog ID to either of them. In 02259b4c a single
tag above 5 blocks all other summon rows and the 1a04 branch. Exercise
all 32 positions of tag 16 hex in the queue, both players and all four
piles. None of the 373504 kind-4 action masks offers action 3. Keep the
noncatalog inputs as negative controls.

Check the EUR start/list dispatch rows, sender tag and local tick gate
in review_rope.py. A busy 021e73a4 prevents ordinary phase dispatch.
Step 50 clears the count on final decline. A terminal step 0 sets over.
The ordinary completed field and hand choices go through 021e311c,
including its fallback, into primary insertion. Check 87540 mode-zero
inserts with no earlier primary and 768 local response transitions.
With the original field selection intact, a forced final rejection
reenters step 30 and inserts again. This is separate from the earlier
fixture that manually returned to the decline prompt.

Also vary a hand target injected before a forced chain step 6 rejection.
When selectionDone remains set, the next response waits for placement
then inserts 1318 in 50 cases. In 50 controls use 022592b8(4) to clear
selectionDone before rejection. Step 30 then exits on the first call
to 022583b4. After command 50 the equip has bit 1 and passes the
Collected Power predicates, yet the response dispatcher is idle with
one destruction event and no predecessor. No missing link is accessed.
This directly steps the dispatcher, bypassing selection scheduling.
It does not establish that a live callback can yield that combination
of target, cleared selection and rejection through the full tick.

Linux, Win64/Wine and the Linux instrumented fixture agree, including
59400 starts over 356400 battle passes with a maximum of two ordinary
targets. Keep the guard and both pending verdicts until reentry with
changed selections is accounted for.

### Local hand prompts during chain construction (Rope of Life)

Check the seven direct 022592ec callers in the EUR start region and
the absence of direct calls in the choice region. Read the start
column of all four EUR tables and match the 17 card/mode pairs to
the linked fixture. Neither region directly calls 022592b8.

For each side enter step 3 at the hand request with a saved hand
spell and a pending battle destruction. Skip prompt rendering, mark
the menu active and check the busy return from 021b1254. Cancellation
through 02259834 returns the start to its request state. Reopening and
injecting the hand answer through 02259774 lets the start complete.
With no additional candidates, step 6 sees both acceptance bits set
in all 34 cases. The answer deliberately bypasses card eligibility.
This rules out an immediate rejection in these continuations, leaving
indirect selections and subsequent target changes outside this test.

Linux, Win64/Wine and the instrumented Linux fixture agree. Keep the
capacity and predecessor verdicts pending.

### Deck departure payload at resolution (021e105c)

Verify the resolver, start and choice addresses for the eleven mode-2
cards in the EUR table. The previous description of 13e3 needs a
correction. 021e8a18 is the fit column. All eleven activation columns
are null. Only 13e3 has a choice handler.

For each side vary all 65536 high halfwords of a kind-28 trigger
with a copy in the grave. Probe highlight, 021fdc08 and start. For
13e3 add a matching reaction with zero upper bits and resume after a
positive answer. Capture prompt IDs without rendering. Test resolution
independently, even on rejected starts, supplying a field target for
13e3. Compare the return sequence from 80 hex to zero, queued commands,
duel and events to the zero-high run after checking and normalizing
the single trigger payload. Include Penguin Knight's 7f and 7e steps,
the empty-list branch for 17c5 and the repeated Dandylion step.

Linux, Win64/Wine and the instrumented Linux fixture agree for 1572864
probes in review_departure_bits.py. The steps run without executing
intermediate commands. These fixtures do not cover all responses to
the reaction payload or other links reading the previous record.
Keep 021e105c pending.

### AI reply count at the point of use (reply-depth)

Accept the signed scan and early duplicate restoration in 21196683e
for 0228bcd0. The remaining guard is after 16 entries. Bound the
count at the local selector call, separately from the maximum number
of insertions attempted during chain construction.

* review_battle_choice.py checks EUR relocations and BL instructions
  from 0228c1d0, 0228c330 and 02297d08 back to the two solo dispatch
  routes. These table loops make no secondary insertions. The only
  chain offers are 021e4a98 and 021e4af4. The signed comparison at
  021e480c branches to resolution at 16. A nonzero number of automatic
  1771 additions returns to step 1 at 021e4a4c before either offer.
  Entry into 12 therefore has fewer than 16 records. Waiting, decline
  and cancellation do not append. Field and hand replies use 021e3354
  only at completion, clear selectionDone and leave the offer with
  result one. Both completion sites then restart step 1. No append
  carries into a retry or the second offer. The ordinary selection
  calls in 021b12bc and 022465d4 pass zero for secondary insertion.
* 021e73a4 prioritizes building and resolving over ordinary reactions.
  Rejection exits directly only on decrement to zero at 021e464c.
  Handoff sets resolving. Reverse step 101 repeats until decrement
  to zero at 021e6ea4 before cleanup releases the dispatcher. The
  separate summon path via 021e7418 can offer a reaction first, but
  022768ec skips to phase 8 above one. The local reaction itself
  does not add secondary entries while retrying. Thus no local
  positive count above 16 reaches this scan on a defined execution.
  This argument does not assume that chain construction can never
  request a seventeenth write. That producer remains unproven.

In review_reply_gates.inc force availability and run the actual table
loops and candidate body on an empty board with EUR card properties.
Observe 71148 calls, 45492 of type 23. Their depth masks are 0003 for
reactions and fffe for chain offers. Check both players, both dispatchers,
final rejection, all reverse decrements, three summon tags and field,
monster and two-tick spell replies on both offers. The fixture injects
saved answers and resumes at decrement boundaries. Add 98250 paired
null-context scans for the five input tables to the existing signed,
duplicate, board and hand comparisons. Linux, Win64/Wine and the Linux
instrumented harness agree.

Rerun review_chain_build.py, review_chain_reverse.py and
review_knight_depth.py on both targets. The 2121728 build steps,
322304 reverse steps and 6400 Knight pairs agree. Preserve the 50
over-capacity stops. No credit for the insertion routine, the enclosing
builder, a corrupted event block or a peer controller.

### Manual selection depth and filter dispatch (zone-depth)

Accept the owner and lookup order restoration in 415500c94 for
02259420. Check every local 022592b8 caller and its immediate mode
against EUR. Only 021e3b88 requests mode 5, at response step 10.
Apply the offer bound established for reply-depth. The depth at +484
starts at zero and advances once for each accepted link. Rejection
removes the current link and decrements the count without advancing
depth. When depth is smaller than count the branch at 021e46e4
continues processing. Consequently depth equals count at the offer,
from 1 through 15. No secondary append occurs during the open menu.
The busy return from 021b1254 lasts until the selection kind clears.

Run review_zone_binding.py with WINCC and the EUR image. In the linked
fixture start with 1..16 entries, accepting all or rejecting one at
each position at step 6. Observe availability and display boundaries
and supply manual choices. Both sides open, cancel and retry, then
decline. Whole-chain rejection and a full accepted chain bypass the
menu. Across 600 offers and 1200 openings, the two predicate observers
receive exactly the last accepted record in 30000 field and hand
queries even with an unrelated list owner installed.

Also observe the context sent to pc_zone_actions with the actual
resolvers for all 77 permitted bindings. Check both players, modes
8 and 10 with 17 owners and the signed slot boundary, and modes 7
and 9 with the hand boundary. The 25608 contexts complement the
3332 linked owner checks and 1270408 paired zone calls. Linux,
Win64/Wine and the instrumented Linux fixture agree. This verdict
covers dispatch and argument binding. It gives no credit to filter
bodies, held cases, insertion overflow or peer handling.

### Deck departure replies through a second counter (021e105c open)

Check the eleven producer IDs against CARD_IntID and CARD_Prop in
review_departure_bits.py. Only 106d, 1653, 12a2, 1309, 13e3 and 19fe
are in the EUR catalog. Check the mode-zero rows for 1849 and 12ff.
Execute the deck command and promote a single record, then resume at
the response boundary. Replicate each of the 65536 high halfwords
in the reaction and both copies of the event before offering 1849.

The five effect monsters pass. 1309 fails the monster check. Exercise
the actual field predicate, insertion, flip, one-card cost request,
hand movement and optional 12ff response. Observe display requests,
provide the hand answer and resume the move after its display step.
Resolve the top card directly with the life cost still queued in the
counter case. Check the negation bits and the subsequent 021fd928
refusal. Every secondary record inherits the complete word through
021e3354. Compare the screen calls, command queue, duel and events
after checking and normalizing the individual copies.

Linux, Win64/Wine and the instrumented Linux fixture agree for 1310720
accepted cases and 131072 refusals. Other replies and mixed reaction
queues remain outside this check. Keep the producer pending.

### Mixed Magical Hats reactions (02218fa8 open)

Run review_departure_bits.py with WINCC and the EUR image. Check three
trap rows against the overlay. Resume 1362 at step 120 with each saved
position and each prior active/face pair. Check the two or three events
and the deck shuffle. Vary bits 18..31 together across the batch. Both
140f and 192e skip an initial 11 and bind the first 8 or 9. Supply that
target after the fit check. For 192e supply a second eligible monster
on the trap owner's field. Resolve with further reactions blocked.
Compare both target counts, ordered command numbers with side bits,
and all duel, event and command bytes after checking and normalizing
the variable payloads. An initial setup lacked the second monster and
failed eligibility. A first command check omitted the side bit.

Linux and Win64/Wine agree on 786432 cases. Linux also passes with
undefined-behavior traps in the harness (shared UBSan runtime absent).
These are injected post-shuffle positions and supplied choices. The
word survives in the secondary record. No verdict on other listeners,
interactive selection or the EUR stack value.

### Battle copies in automatic chain insertion (021e3dac open)

Extend review_knight_depth.py to include both saved participants, either
one alone or neither. Check the assembly labels at Battle +196 and +216
on each target. Direct C address comparison failed under Win64 despite
the matching archive offsets. Load both addresses through volatile
pointers before comparison. Fix a signedness warning in the slot check.

For each side expect field before saved copy, even when both refer to
the same copy. For distinct saved cards use opposite ownership and a
different slot. Check the side, position, copy and ordinal of every
attempt before the bounded observer. Both scans keep requesting entries
after the first refusal. No out-of-range record is written.

Linux, Win64/Wine and the instrumented Linux fixture agree on 83200
pairs including 3250 synthetic sequences exceeding capacity. Rerun
review_chain_build.py and review_chain_reverse.py on both targets.
2121728 build and 322304 reverse steps agree. The fixtures do not
establish which combinations of saved participants, active slots and
prior depth can occur in play. Keep both builder and insertion pending.

### Save_DeleteAll on a checked solo device (backup)

Keep the device adaptation. The earlier recovery note conflated a
call to Save_DeleteAll with erasing the blocks. On failed read EUR
Save_Read stores -1 before calling. Save_Exists then returns false.
The EUR fallback resets RAM and returns success without a media
write. PC refuses the failed load upstream. Do not introduce fallback
or writes to damaged or read-only input.

Run review_blank_trace.py from native with WINCC and the EUR image.
Compare the original erase helpers and the complete native game_save
unit on separate in-memory states. Use the linked reset on both sides
and share the generated local guest bytes after checking size, game
and CRC. Check the original recipe set/clear sequence with unsigned
bit operations. Its 100 edits cancel on the blank bitmap. The EUR
02008c10 helper is empty. For all 256 masks of populated blocks,
compare slot, all 6924 player bytes and all 262144 device bytes,
then check absence on rescan. Verify the EUR failed-read tail and
255 refusals of all-damaged masks. A valid read-only mount retains
both images. No real backup is opened.

The PC title stops at either failed reset. Verify both call sites
and compare the written prefix and untouched suffix at all 59 write
failures and the flush failure. The first seven failures leave fewer
attempted writes than the EUR block loop before its halt. Keeping
the first-error stop avoids further writes after a device fault.
Flush and exclusive creation are host requirements. This verdict
covers the solo reset and these intentional device boundaries, not
identical fault traces, guest generation or CARD timing.

Linux and Win64/Wine agree, including the original recorder checks.
Linux undefined-behavior traps also pass. Separately rerun
review_title_cycle.py with the EUR image. Both targets match 30
lifetimes and 15588 frames with simulated save calls.

### AI slot dispatch after filtering (slot-owner)

Credit the 1a98 owner reload restored in 8f7cadc7f for 0228fa1c.
The earlier open question about arbitrary filters can be answered at
the callback boundary. Both solo entry points pass the same filter
directly when the controller equals one. No table lookup intervenes.
02257750 snapshots its argument and reads each bit-2 guard immediately
before the call in side then slot order. Equal callback effects therefore
preserve the next guard, argument and accumulated mask by induction.
The selection words are assigned after the walk. Only 1a98 directly
reads the owner again and does so at the same point in both bodies.

Check the entire router against EUR after mapping those reads and
the typed views in review_slot_routing.py. Players are 0 or 1. The
five-entry cursors start at +30 with flags at +40 and stride 14 hex.
Bits 22 and 23 summed as booleans test the same condition as their
union. Card_GetLevel returns four bits. The 140b player token is a
number in the host list ABI. The remaining cases, calls, ranker
arguments, tests and fallthroughs match, independently of filter and
ranker results. Require a live owner on the original dereferences.

Run with WINCC and the EUR image. Under both controllers enumerate all
4194304 callback masks through the EUR and native walkers and the
linked fallback for 1432. Alternate type 8 and 10, change owner during
the scan, overwrite both selection words and return signed nonzero
answers. Check order, chosen copy, slot, RNG and empty results. Linux,
Win64/Wine and the Linux instrumented fixture agree on 8388608 decisions,
2097152 routing pairs, 11264 owner changes and 12288 live filter cases.
The initial new helper was unused until called from the fixture.
review_owner_boundary.py adds 262144 checks per target. This verifies
the selector for matching callback behavior. No filter implementation
receives credit and held filters were not invoked.

### Solo chain construction through the insertion call (chain-build)

Accept the local 021e3dac adapter. As for reverse-chain, separate the
builder from its callees. Compare the entire switch in review_chain_build.py
after mapping the fields, owner writes, flags, callbacks and three duel
offsets. Each compaction copies a distinct adjacent 24-byte record.
Check the entry bindings in links/local.c. Compare state, ordered calls,
owner, flags and return on both targets.

* A promotion activates the builder only with 1..16 entries. The
  preceding rejection exit has depth zero and the last reverse step 2
  sets depth to zero before the final decrement. Step 0 resets both
  cursors after waiting. Check 1344 wait states and the short circuits.
  At step 6 the consumed prefix grows by one or the suffix shrinks by
  one. In either case depth cannot exceed count. At depth 16 the
  one-past pointer is never dereferenced. Enumerate all rejection subsets
  at either callback for lengths 1..16. Check stable compaction and both
  exits in 262140 sequences, 15531699 paired steps. The original 2121728
  steps still agree.
* Steps 11..14 restart at 1 on additions. The local area 12..15 masks
  in 022591e4 cannot select action 3. The exceptional primary hand
  placement has speed one and 021fc818 requires at least two with a
  previous link. Resume at the supplied selection for 1200 linked
  completions on both offers including the two-call placement. Each
  advances count once and retains depth through the next highlight.
  No claim about eligibility of the injected answers.
* Force all 4096 subsets of field and saved candidates across both
  orders and 16 counts. All 131072 comparisons agree, including the
  exact first excessive call in 40962 cases. Stop there in both
  fixtures. This resolves whether the builder itself requests a
  different insertion. It does not show that excessive calls are
  unreachable or that insertion handles them equivalently. Retain
  021e2e80 as pending.

Run review_chain_build.py, review_knight_depth.py (EUR image),
review_chain_reverse.py and review_zone_binding.py (EUR image) with
WINCC. Linux and Win64/Wine agree including 83200 Knight pairs,
322304 reverse steps, 600 offers and 1200 menus. Linux instrumented
builder and Knight fixtures pass. An initial missing Card_IsMonster
declaration was corrected.

### Interleaved primary and secondary insertion (021e2e80 open)

Run tests/review_reactions.sh from native with WINCC. Fill through
both reaction producers in both orders, with every pair of final
lengths from 0..48 and 0..16. Compare the whole event object after
each insertion. In the shared range the later producer wins. Replay
18ec with the surviving key, including at a full primary count.
Both targets agree for 106624 appends, 5984 shared positions and
79968 duplicate returns. These are synthetic lists with empty
reaction queues.

Exercise the lookup before insertion with indices zero and one,
both preferred owners and all 128 positions. Include a later match
on that side, a match only on the opposite side, no match and zero
ID. Check the packed fields, payload and full-list returns. Linux and
Win64/Wine agree on 8192 pairs as well as the existing 12672 reaction
pairs and 32768 insertions. Rerun review_trigger_limits.py on both.
238041 local pairs and 8527 capacity refusals are unchanged.

The original insertion TU retains its known signed comparison warning.
Instrumenting the EUR producers trapped on the signed high-bit shift.
The instrumented observer with unchanged reference objects passes.
A separate Linux instrumented test with unsigned side and indexbits
shifts and unsigned index comparison in temporary EUR copies also
passes. No production edits. These tests resolve the overlapping
in-range and fallback cases. They cannot establish an upper bound
on all live producers. Do not retry an append beyond the array.

### Solo scheduler across a cancelled hand selection

Run review_rope.py and review_equip_chain.py with the EUR image and
WINCC. Replace the direct effect probe in the rejected-link control
with 021b0930. Hold a kind-four prompt active for three frames. The
chain stays at step six until cancellation or a fresh answer. In 50
cancellations the phase callback sees idle with a retained event and
no primary. In 50 fresh answers the hand spell becomes a primary.
This still injects both the prompt and rejection.

Independently match all 39 EUR rows starting at 021f4a00, including
mode and choice address. Enter step two with tag 22 for both sides
and either the exact cost or one extra card. Cancel and reopen each
kind-nine menu before choosing hand index zero. Check the queued
move and run its copy step. With no field candidates the hand answer
survives through the first choice tick. Take the first list item for
1638 and 187a. For 161c inject a type reply on an empty field and
acknowledge the counter command before the second request. All 156
reach step six with both acceptance bits set. The test isolates
presentation and uses synthetic hands, including repeated copies.
It does not check activation legality.

Linux, instrumented Linux fixtures and Win64/Wine agree. Initial
probes assumed an extra slot command from a different board and
encountered uninitialized presentation resources. Keep presentation
stubs in the separate cost executable. Equipment comparisons repeat
264198 equal cases, 6138 missing-predecessor stops and 3100 placements
and resolutions per target. Other request families still need review.
Neither the capacity nor the predecessor verdict changes.

### Hand eligibility and tribute retries at local chain step four

Extend review_rope.py and the separate cost fixture. Match the EUR
start and choice columns for the four 021f8530 and three 021f8490
rows. Check the additional slot effect and spell restriction for
the first group, grave eligibility for the second and the actual
0226b2b8 result for every offered hand index zero. All 184 hand
cases still reach both acceptance bits, including the original 156.

Check the seven 021f5180 and three 021f6754 rows against the image.
On both sides start with a saved hand choice and one or two monsters,
rotating through the five slots. Request nine refuses the hand.
Cancel at each requested position, including after the first tribute.
Check mask reset, prohibition of repeated picks, and the final field
selection. The first probe expected one command per tribute. Each
actually queues a 46 and 36 pair. A further tick waits for the queue.
Acknowledge those commands without moving the monsters, then check
request completion and step six. All 100 cases retain the hand card
and select the last field slot. Linux, the instrumented Linux cost
fixture and Win64/Wine agree.

These comparisons cover request handling in isolation. They do not
establish legality of every start, slot movement or later reentry.
Keep both verdicts pending.

### Mixed departures at the AI response boundary (021e105c and 02218fa8)

Run review_departure_bits.py with WINCC and the EUR image. Verify
the two fit addresses in the mode-zero table and eight AI table rows
by index and callback address. Check the ARM extracts at 021eaef0,
021efbf0, 02287834 and 02287980. The fits compare bit 9 and bits
10..13. The shared AI test uses bit 9 XOR bit 16. The Chain Destruction
AI also tests the opposing side and monster slot.

In a full synthetic queue, place tag 28 opposite tag 8 with tags 9
and 11 elsewhere. Sweep all 65536 high halfwords of the deck word,
using the low 14 bits of each seed above bit 17 of the slot word.
The two positions are fixed within a sweep and vary across all 32
positions across the fixture. Include a missing tag 8, inactive slot,
missing deck copy, attack thresholds 1000 and 2000, and a control
with bit 16 set. Supply slot attack independently. Invoke all eight
AI callbacks directly with no predecessor. Only for 12cd and 16e0
also run 0228bcd0 from a face-down field card. Verify activation,
selection, player, action and ID. No other trap fit is invoked.

The Linux and Win64/Wine runs and the instrumented Linux observer
agree on 2097152 queues, 8650752 positive callback returns, 786432
positive disappearance fits and 917504 actual selections. Corrected
the observer's missing event declaration and signed ID comparison.
The slot and deck seeds are correlated. This establishes the tested
readers' decisions, not a complete account of trigger propagation or
an invariant on the original stack. Both producers stay pending.

### Fiend Comedian into automatic Knight replies (021e2e80 open)

A local counterexample to the proposed bound starts from a supplied
mid-duel board. No trigger count or previous link is supplied. Run
review_knight_depth.py with the EUR image and WINCC. Check the EUR
activation, start, resolution and AI rows for the relevant effects
and the 98-record deck limit table. Account for 40 main-deck cards
on each side and check their individual limits. An exploratory board
had excess Dandylion copies. The retained test uses one per player.

Each side has a set 151d. The human has seven cards in the grave
and the AI one. Verify the initial field choice and the AI's reply,
run the builder, decline the next offer and follow reverse resolution.
Use seed four, the real two coin requests and command handlers, a
supplied human call of one, dummy decline text and no screen output.
Both tosses miss. The AI sends seven cards and the human then sends
eight. The first seven on each side are three 1309, three 12a2 and
one 19fe. Check all 14 primary identities, promotion, acceptance and
depth through step 11. No forced Knight eligibility.

On each turn side, compare the EUR and PC step-11 bodies on that
state. Two active Knights fill the list. With a second Knight on the
human field the third call asks for position 17. Check the packed
arguments and stop before that insertion in both scans. Linux and
Win64/Wine agree, as does the instrumented Linux fixture. Rerun
review_trigger_limits.py on both targets, including 238041 matching
local insertions and 8527 refusals.

This reproduces the excessive request from an initialized board,
not a replay from a shuffled opening deck. The PC insertion refuses
at capacity and the wrapper aborts. EUR has no corresponding check.
Keep the guard and leave insertion unproven. Do not execute a write
past the list.

### Deck departure words through reverse resolution

Run review_knight_depth.py with the EUR image. In review_deck_lifetime.inc
compare the PC QueueSendDeckTop against the EUR C body with its untouched
halfword supplied explicitly and the side shift unsigned. Use the same
native scheduler and command handlers for both. Check duel, queue, flags
and the entire event object before each drain and at the end of the chain.
Verify the high halves in kind-28 reactions and triggers, including stale
records, then remove only those halves in the comparison copy.

* Carry the two-Knight fixture through all 16 links. Check 11000 life
  per side, grave counts 14 and 7, decks 26 and 33. Compare 266 snapshots
  for each of 131136 runs. Sweep equal halves on one turn side and
  complementary halves on the other, plus independent single bits.
* Start a separate small board at Needle Worm resolution. Check the
  five promoted cards on both sides and in both orders, with every
  high halfword (262144 runs). The AI targets Needle Worm with 13e3.
  Forward, 1653 and 13e3 occupy slots 2 and 7 and four cards remain
  in deck. In reverse Penguin Knight returns the grave first, leaving
  both slots empty and six in deck. Check 81 and 75 snapshots respectively.
  Check the six primary card rows across these fixtures in EUR data.

Linux, the instrumented Linux fixture and Win64/Wine agree. This checks
the effects of supplied bits on those chains, without establishing EUR
stack contents, every pair of residues or every field response. Keep
QueueSendDeckTop open.

### Collected Power after a graveyard equip

The follow-up in review_knight_depth.py uses zero deck residue on both
runs. After the five-link chain, finish the outstanding reactions and
supply a set 148d on the human side. Compare the activation predicate
and field gate for both orders. The reverse order denies activation.
Forward, use the field action and supply a local target in step 5.
Keep the original 11d8 target or transfer to 1653. Check both ends of
the equip relation after resolution.

Compare both turn sides with the PC and EUR Collected Power bodies
behind the same dispatcher, widening the EUR destroy argument to carry
the pointer. Check the base link, absent predecessor and settled equip
flags on each callback. Keeping the target returns 127, 126, 0.
Changing it adds a second 127. Compare the same state snapshots through
cleanup. All six paired scenarios agree on Linux, instrumented Linux
fixture and Win64/Wine. This covers a settled equip placed from the
grave. It does not rule out a pending equip with no predecessor.
Leave ResolveCollectedPower open.

### Magical Hats from target check through deck shuffle

Run review_hats_flow.py with the EUR image and WINCC. Check the original
trap row and card indices. Compare the EUR C resolver with an explicit
14-bit residue against the PC dispatch, sharing the native list, summon
scheduler and command handlers. Start with one target in battle phase.
Use the AI list or the six ordered pairs from a reordered three-entry
human menu. Extract the menu toggle and confirmation bodies, omitting
drawing and closing. Remove a first pick after the second, check rank
compaction and retry with the final pick. This is deselection within
the menu, not cancellation of the whole effect.

Check both placed indices before the slot shuffle, all three effects,
the resulting slot identities, command 54 and both seed halves, the
remaining deck and the ordered 8/9/11 payloads. Compare duel, selection,
trigger, queue, events and the used list records at each resolver and
placement step. Check upper bits before clearing only those bits in a
comparison copy. No changes to the live reaction values.

Across both sides and five target slots, sweep all 16384 residues for
each choice mode from face-up attack. Use three residues for each
additional case. Remove or replace the target, reduce the deck to one
card, leave one eligible card in five, block the effect, or vary the
four prior positions with and without 135d. Check 110 and 100 before
shuffle on the short list. The seed check needs an unsigned shift of
the signed duel field.

Linux, instrumented Linux fixture and Win64/Wine agree on 1149610
pairs. The resolver still hands different full words to the reaction
queue. Keep the verdict open pending downstream coverage.

### Automatic replies after Magical Hats

Extend review_hats_flow.py through the local 021b0930 scheduler.
Check both EUR trap rows, choice addresses and AI reply rows. Set
140f or 192e on the opposite field. Supply three ordinary monsters
to the 192e player to meet the AI threshold. Vary prior position on
both sides. Rotate target slot, list choice and shuffle seed between
the sixteen setups. Use synthetic dialog labels and no screen output.

Check that an initial 11 is skipped and the first 8 or 9 supplies the
entire primary and promoted value. The AI selects its own targets.
Check the first target against the live field record independently of
the triggering event. Require the second target on the trap owner's
side for 192e. Follow resolution until both lists, the chain and the
response dispatcher finish. The trap reaches the grave. For 192e each
side loses one card to removal. For 140f one monster turns face up.

Compare the command and state snapshots after each tick and cleanup,
including stale trigger records. A position change can already emit
11 before Hats step 120. Compare unchanged words directly, and verify
the actual high bits on all Hats events and their trigger copies before
normalizing a scratch copy. Sweep 16384 residues per setup.

Linux, instrumented Linux fixture and Win64/Wine agree on 262144
paired replies and the earlier 1149610 resolutions. This closes the
choice and cleanup gap for these two AI replies. It does not establish
a stack invariant or independence of every other listener. Leave
ResolveMagicalHats pending.

### Five solo cases at b919ac157

This pass keeps the five rows pending. It changes two resolver interfaces
and restores the local field writes in the insertion helper. The original
EUR sources and review inventory are unchanged.

* QueueSendDeckTop and ResolveMagicalHats. Keep zero initialization and
  memcpy. Reading an uninitialized local through a u32 pointer cannot
  reproduce a particular ARM stack word on x64. Keep the unsigned side
  shift in the deck producer. Hats now uses the actual PcTrigger pointer
  declarations for target presence and position changes. In the first
  pair of review_departure_bits.py, the three supplied seeds produce
  3648 Hats transitions. Exactly 256 Hats words and 9182 deck words
  differ by the seeded bits alone (18..31 and 16..31 respectively).
  This is measured before masking. The two consumers retain the full
  payload and no general stack or listener invariant has been proved.
* ResolveCollectedPower. Use PcTrigger and the shared declarations for
  target presence and destruction. The mask is u32. Use bit 2 at offset
  4 and halfwords at 8, 10 and 12. Keep the original short view only in
  the test. review_equip_chain.py with the EUR image matches 264198
  completions and 3100 placements. The 6138 missing-link stops intercept
  the reference before dereference. The caller at 021e4ba8 supplies
  NULL at depth one. An invariant excluding pending equips there is
  still missing.
* StartRopeOfLife. Keep the integer hand argument and eight halfwords
  after byte 8 of a 24-byte record. ListCardsForRopeOfLife scans the
  reaction count without an eight-result cap. The earlier twelve-key
  construction requires noncatalog IDs. Neither it nor the observed
  maximum of two in ordinary battles proves the live bound.
* 021e2e80. Restore increment, clear and individual EUR field writes
  through PcTrigger. Keep the duplicate check before the capacity guard.
  review_reactions.sh matches 106624 appends, 5984 aliases, 79968
  duplicate returns, 8192 lookups, 12672 reaction pairs and 32768
  in-range insertions. The prior request for position 17 still prevents
  a general capacity claim. No overflow was attempted.

Both targets give the same counts. The unchanged EUR insertion reference
retains a signed comparison warning. Production builds and pc.mk tests
pass on Linux and Win64 under Wine. The Linux title runner and Win64
--play each match their b919ac157 trace and fresh save for 600 neutral
frames. No campaign or native Windows run.

### Solo effect contracts after 2148a5c58

Three portability justifications for defined game fields follow.

* QueueSendDeckTop (deck-event). Tag 28 carries a nine-bit copy, player,
  flag, relative side and four-bit destination. QueueMoveCopyDeckToGrave
  uses the same layout, tag and eleven trigger IDs. Both EUR writers
  leave the high half unnamed except for rest. PC initializes it to zero
  as in the single-copy path. 021e30b4 forwards the value through
  021fd81c and 021fd270. The mode-two rows have no activation callback
  and only 13e3 has a fit check. The tag-28 prompt is constant c8.
  The existing 1572864 resolution probes and linked mill comparisons
  support this encoding. The 9182 observed differences are exactly the
  injected high half, including at the insertion boundary.
* ResolveMagicalHats (hats-event). Keep the 18 explicitly set bits.
  Unlike the ordinary summon packet, Hats specifies no distinct count.
  Its two 0227ac64 requests use state 3 with count and distinct zero.
  This agrees with bits 18..19 zero in 02279b84. The 1864 amount
  reader 022414ec is gated by 02209e50 on kind 6, outside 8/9/11.
  QueueChangePosition and QueueFlipCard also leave 14 spare bits.
  Prompts use bits 9 and 16 or a constant. Shadow of Eyes tests through
  bit 15 and the D.D. Trap Hole fit uses bit 16. The existing 3648
  transitions, 256 seeded word differences and 262144 paired replies
  support zero as a valid encoding. Neither justification assumes that
  02244fe4, 021e311c or promotion discard high bits.
* ResolveCollectedPower (equip-predecessor). 021e4ba8 explicitly passes
  NULL at depth one through 02257cfc. A pending equip may only change
  the matching previous link. No such link means no write. Continue the
  scan, including ordinary retarget retries and incompatible slot masks.
  review_equip_chain.py retains the
  264198 direct comparisons and 3100 placements. In 6138 additional
  controls the EUR test intercepts the invalid read. Compare PC NULL
  with EUR slot zero, outside 5..9, and independently check the mask
  and absence of retargeting. These are separate contract checks.

Linux and Win64/Wine passed the equip corpus, pc.mk tests and release
builds. Linux title-run and Wine --play matched the b919ac157 traces
and new saves over 600 frames.

Two capacity questions remain open.

* StartRopeOfLife. ResolveBattleDestruction emits at most two tag-22
  records via SendBattleDestroyedMonster. 021e2b3c resets only on the
  outer edge. 021e2bd4 preserves the list. A completed chain clears
  it, but step 30 in 022465d4 can return without clearing. The
  activation checks for a nonempty list and free space, not its size.
  ListCardsForRopeOfLife scans all retained events. The resolver can
  skip stale grave keys, so free zones cannot bound the number read.
  An eight-key bound remains unproved. Entry nine starts at offset 24.
* 021e2e80. At 021e3dac step 11 the count check precedes the whole
  Knight scan. CanActivateSkullDescoveryKnight checks absence of 13f2,
  not remaining capacity. 18ec duplicate suppression applies only to
  the primary list. The existing fourteen plus three request reaches
  offset 0x480, the secondary count itself. Neither dropping an effect
  nor overwriting that count is supported by a game rule. Keep the
  guard.

### Solo insertion contract (trigger-capacity, reviewed at 4896cce5c)

Justify 021e2e80 as a safety adaptation on defined local operations.
This verdict concerns one insertion, including a defined early return.
Whether all solo duels stay within storage remains an open gameplay
question. No claim of graceful recovery or a rule limiting replies.

* trigger_insert.c preserves the lookup for index 0 or 1 before the
  zero-ID return. For local calls, primary mode scans the live prefix
  in ascending order. The EUR nine-bit extraction of the stored key
  is bits 6..14, compared to the unmasked incoming index. Only 18ec
  rejects a matching ID and key. duel_trigger.c performs that check
  before the capacity check, even at 48. Secondary mode never scans.
* For old count n, the destination is exactly 24*n for n in 0..47
  or 0x300 + 24*n for n in 0..15, relative to LegacyEvents. Both
  end at exclusive offset 0x480. Each increments only its own count,
  clears the record and writes ID, side, slot, kind, low two of three
  mode bits, flag14, low nine copy bits and value. The declared
  halfwords cover the record with no unused byte between fields.
  Thus equal starting tables yield equal tables after one defined
  operation, and by induction after any defined sequence. Within
  each list appends keep the previous order. Physical slots 32..47
  are shared, so the latest writer wins exactly as in EUR. This
  does not promise independent persistence of overlapping lists.
* A required append to a full list has no destination record.
  EUR specifies no valid continuation for that store. PC_FULL leaves
  the table unchanged and the production wrapper diagnoses and aborts.
  This is a deliberate stop, not successful resolution of the prefix
  or permission to drop a reply. The pre-scan check in 021e3dac step
  11 does not reserve space for all candidates. Retain that risk.
* Existing Linux and Win64/Wine comparisons recorded above after
  2148a5c58 cover 106624 appends, 5984 overlaps, 79968 duplicate
  returns, 8192 lookups and 32768 in-range insertions. Static review
  only in this pass. No new runtime or boundary experiment.

### Rope of Life suspension review (still pending)

* ResolveBattleDamage states 0 and 2 close their respective groups
  before yielding. ResolveBattleDestruction returns busy or advances
  states 0 and 1 before opening. State 2 opens once, has at most two
  SendBattleDestroyedMonster calls, closes and advances before yielding.
  FinishAttack state 0 closes before any state 1 branch. An unlocked
  outermost opening clears old events. A retained count at response
  step 30 alone cannot carry an old batch through that opening.
* In chain.c step 0 sets blocked after the waits. Step 1 clears
  first_result (+0x5b4). StartRopeOfLife state 0 advances once,
  state 1 repeats the hand cost without reopening and closes on empty
  hand before state 2 lists keys. While blocked both group operations
  and event emission are inert. The callback yields to construction,
  not to another ordinary battle. Rejection of the last link unblocks
  and can rearm responses without adding a group. Acceptance clears
  the count and unblocks on transition to resolution.
* resolve_chain.c step 6 stays current for nonzero results. Rope
  resolution can fail before opening at 0x80. Otherwise 0x7f advances
  even over stale keys, then exhaustion or no space leads to 0x7e
  and a single close. Request 0226b400 retries from 3 to 1 or 4 to 2,
  bypassing the opener and closing at 2. 0226b73c closes at 2 after
  the state 1 loop. 0226b8f8 pairs both calls under the same mode
  condition if mode stays fixed. 02273d74 retries from 3 to 4, not
  through its state 0 opener, then closes at final success in 3.
* These paths balance on normal resumption. A global invariant would
  also require stable guards and proof against abandonment of every
  enclosing suspended group before resuming battle. No such leak
  established. Eight follows from (24 - 8) / 2, not an activation
  rule. 021ff400 tests for available space and a nonempty list.
  ListCardsForRopeOfLife scans all retained events. The later zone
  check cannot limit the keys stored. Also, the PC resolver includes
  the EUR Self.ids[1] declaration directly via GX_CONTEXT_FLAG.
  While the backing record has eight physical slots, the declaration
  alone does not establish portable C indexing for keys two to eight.
  The earlier widened start fixture does not verify that consumer.
  Retain the guard and pending verdict. No gameplay changes.

### Rope of Life key representation (rope-keys)

Justify StartRopeOfLife on the defined 24-byte game record. The PC
consumer now shares the same representation instead of indexing the
EUR one-element declaration. This resolves the consumer issue above.

* Byte 7 (target_base) stores the count. At byte 8 the remaining
  16 bytes hold eight halfwords, including the final four bytes
  normally named value. rope.h checks the physical layout. Both
  callbacks check the count before copying the live prefix between
  the record bytes and an actual array of eight u16 keys. Unused
  bytes stay intact. The pure count getter and list address getter
  need only one call per list and per card respectively. The index
  in bits 22..29 and player in bit 13 form 2*index+player, exactly
  the comparison in FindInGrave. Preserve order and repeated keys.
* Start still opens once, retries the hand cost and closes before
  listing. The blocked chain makes both group calls inert together.
  The resolver keeps the 021ff3bc eligibility check before opening,
  checks cursor and space before lookup, advances over stale or
  ineligible keys and closes at 0x7e. No change to summoning rules.
* The guard reports and stops before copying an unrepresentable
  list. Previously start stopped at the first unavailable key after
  writing the prefix. Neither case defines a playable continuation.
  Eight is a storage bound. No claim that every possible suspended
  group or duel respects it, and no truncation or extra capacity.

From native with WINCC run python3 -B tests/review_rope.py --defined-only.
Linux and Win64/Wine each matched all 162 EUR start records for both
sides, hand sizes and key counts 0..8. The reference uses independent
EUR fields with storage for its keys. The same records passed through
the PC resolver with observed grave lookups, summon requests, cursor
and group transitions. Eligibility and available space are controlled
in this check. The separate battle fixture matched 28800 batches
per target with a peak of two and preserved starting depth. No
over-capacity case run. Both builds passed. Linux title-run and Wine
--play matched b919ac157 traces and fresh saves over 600 neutral frames.
