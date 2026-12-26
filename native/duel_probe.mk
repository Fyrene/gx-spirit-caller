include g3.mk
common = mi34.c runtime_div.c ../src/main/SpriteList_HideAll.c tests/duel_fx.c matrix22.c matrix33.c oam.c duel_records.c build/duel_records.S ../src/overlay002/func_ov002_0229d258.c $(addprefix ../src/main/,Duel_GetDeck.c Duel_SetDeck.c Array_RemoveDuplicates.c func_02037c54.c func_02037ca0.c MTX_ScaleApply22.legacy.c MTX_Inverse43.legacy.c MTX_Concat43.legacy.c func_02024368.c)
sdk = -I../include -I../libs/nitro/include -I../libs/runtime/include
flags = -fno-strict-aliasing -O1
checked = -fsanitize=undefined -fno-sanitize-recover=all -fPIE
win = $(ZIG) cc -target x86_64-windows-gnu
.PHONY: fixture fx fx-win
fixture: build/screen-abi/func_ov002_0229ade0.c cameras build/g3_storage.S build/gfd.c
	mkdir -p build
	python3 -B host_scene.py --headers-only
	python3 -B duel_probe.py "$(ROM)"
	python3 -B duel_steps.py "$(ROM)"
	python3 -B duel_piles.py
	python3 -B duel_storage.py
	python3 -B duel_pools.py
	python3 -B script_assets.py
	python3 -B duel_fits.py "$(ROM)"
	python3 -B duel_width.py
fx: fixture build/commands-x86_64-linux-gnu.obj
	$(ZIG) cc $(flags) $(checked) $(sdk) -c host_fx.c -o build/host_fx.o
	$(ZIG) cc $(flags) $(checked) -pie -Isdk34 -I. -I../include -I../libs/nitro/include $(common) build/commands-x86_64-linux-gnu.obj build/host_fx.o -o build/duel-fx
	./build/duel-fx
fx-win: fixture build/commands-x86_64-windows-gnu.obj
	$(win) $(flags) $(sdk) -c host_fx.c -o build/host_fx.obj
	$(win) $(flags) -Isdk34 -I. -I../include -I../libs/nitro/include $(common) build/commands-x86_64-windows-gnu.obj build/host_fx.obj -o build/duel-fx.exe
	wine build/duel-fx.exe
.PHONY: inventory
.PHONY: shared-inventory layouts
layouts:
	mkdir -p build
	python3 -B layout_shared.py "$(ZIG)"
build/affine.inc: affine_build.py ../libs/nitro/G2x_SetBGyAffine_.legacy.c
	python3 -B affine_build.py
# After navigation, count the native model providers in the same closure.
# Keep the SDK include order local to units with hardware declarations.
.PHONY: model-inventory
model-inventory: model_sdk = $(foreach view,object-nodes object-draw duel-textures,--sdk-support build/$(view).c)
model-inventory: model_views = $(addprefix build/,$(addsuffix .c,gx-camera gx-lights duel-camera duel-fade duel-object object-instance object-update object-f13c object-f2ac object-f4b4 object-f684)) object_gx.c
model-inventory: shared-inventory
shared-inventory: build/affine.inc fixture layouts build/screen-abi/func_ov002_0229ade0.c
	python3 -Bu duel_audit.py -j 6 --out $(query_out) --variant build/screen-abi --variant build/slot-abi $(query_variant) --include sdk34 --zig "$(ZIG)" --closure --sdk-support host_fx.c $(model_sdk) --support $(model_views) $(if $(query_variant),affine.c duel_script_data.c build/duel-light-data.S build/duel-commands.S build/duel-paths.c ../src/main/gTextPalette.c build/duel_background.c build/duel_genre.c build/selection-dispatch.c build/duel-steps.c card_lookup.c card_assets.c card_readers.c tests/card_storage.c build/GameText_Get.c build/duel-main.S build/deck-random.c $(addprefix build/script-,$(addsuffix .c,model pose material archive))) $(pools) build/command_hook.c fit_handler.c $(if $(model_views),$(filter-out build/camera_scene.c,$(camera)),$(camera)) matrix22.c matrix33.c oam.c build/duel_records.S duel_records.c $(if $(model_views),model_memory.c,mi34.c) runtime_div.c build/duel_storage.S

inventory: fixture
	python3 -Bu duel_audit.py --out build/duel34 --zig "$(ZIG)" --closure --sdk-support host_fx.c --support matrix22.c matrix33.c oam.c build/duel_records.S duel_records.c
common += tests/duel_storage.c tests/storage_view.c build/duel_storage.S $(addprefix ../src/overlay002/,$(addsuffix .c,func_ov002_021ae7b8 func_ov002_0229cd5c Ov002_CountInGrave Ov002_CopyCardWord Ov002_PutOnTopOfDeck))
common += fit_handler.c build/selection-pair.c build/width-abi/Ov002_EffectFitsSlot.c build/width-abi/func_ov002_0225764c.c $(addprefix build/slot-abi/,Ov002_CountFittingSlotsOf.c Ov002_FitsSlotDesertSunlight.c Ov002_FitsSlotMindHaxorz.c Ov002_FitsSlotBlastHeldByATribute.c)

camera = build/matrix_commands.c matrix_copy.c camera_ports.c build/camera_scene.c build/G3i_OrthoW_.c build/G3i_PerspectiveW_.c build/G3i_LookAt_.c
common += $(camera) tests/camera.c ../src/main/data/data_02186b00.c ../src/main/func_02011098.c ../src/main/func_02023214.c ../src/main/MTX_TransApply44.legacy.c $(addprefix ../src/main/,func_02010eb8.c func_02011178.c VEC_CrossProduct.legacy.c VEC_DotProduct.legacy.c func_0208bfa8.legacy.c)
.PHONY: cameras
cameras: $(camera)
include camera_units.mk
common += tests/gfd.c build/gfd.c $(g3_init) tests/g3_init.c $(g3_calls)

include shuffle_units.mk
screen_units = build/screen-inline.c build/busy-inline.c $(addprefix $(screen_src)/,Ov002_CommandStartDuel.c Ov002_CommandShowAttackSelection.c func_ov002_022a3918.c)
build/commands-%.obj: $(screen_units) $(screen_src)/ov002_core.h probe_dce.py duel_probe.mk
	@set -e; for src in $(screen_units); do \
		$(ZIG) cc -target $* -O2 -g0 -fno-strict-aliasing -S -emit-llvm $$src -o build/$*-$$(basename $$src).ll; done
	python3 -B probe_dce.py build/$*-screen-inline.c.ll $@ Ov002_CommandStartDuel Ov002_CommandShowAttackSelection $(foreach u,$(filter-out build/screen-inline.c,$(screen_units)),--link=build/$*-$(notdir $(u)).ll)

common += tests/duel_cards.c pc/reaction_text.c pc/reaction.c ../src/overlay002/Ov002_IsEquipCardAt.c $(addprefix ../src/main/Card_,$(addsuffix .c,GetKind GetLevel GetAttribute GetIcon GetType IsMonster IsToken GetAttack))

# Complete closure of 021ec094 in the EUR command inventory. The flag
# pointer in GetSpellImmunityMask is widened in the private build directory.
slot_family = Ov002_CountActiveCards Ov002_CountActiveCardsOf Ov002_GetSlotCardId Ov002_GetSlotEffectValue Ov002_GetSlotType Ov002_GetSlotTypeExceptSerial Ov002_GetTrapImmunityMask Ov002_IsCardActiveAt Ov002_IsCardProhibited Ov002_IsFieldSpell Ov002_SlotHasEffectValue func_ov002_021b3240 func_ov002_021b34f4 func_ov002_021b3618 func_ov002_021b3c10 func_ov002_021b9000 func_ov002_021c1ef0 func_ov002_021ec094
common += $(addprefix ../src/overlay002/,$(addsuffix .c,$(slot_family))) build/slot-abi/Ov002_GetSpellImmunityMask.c build/slot-abi/Ov002_AiRepliesWithCollectedPower.c ../src/main/Card_HasSameName.c ../src/main/Card_IsEffectMonster.c

pools = duel_heap.c duel_oam.c $(addprefix build/duel-pools/SpriteList_,Create.c Free.c Init.c Send.c) $(addprefix ../src/main/SpriteList_,Clear.c LinkEntry.c Add.c)
common += $(pools) tests/duel_pools.c
pools += $(addprefix build/duel-pools/func_0200,bca8.c bce4.c bd20.c bd58.c bb5c.c) build/script-color.c build/script-texture.c

common += build/slot-abi/func_ov002_02215344.c build/slot-abi/func_ov002_02221a38.c build/command_hook.c
slot_family += func_ov002_021d5a08 func_ov002_021c1e44 Ov002_IsUnaffectedByTrap Ov002_IsUnaffectedBySpell Ov002_QueueCommand

# Runtime tests use original query and selection code on both sides.
slot_family += Ov002_CountListableCards Ov002_ListCards func_ov002_02253638 Ov002_AddToCardList Ov002_GetChosenListCard Ov002_ListCardsForBigEye func_ov002_022483ac func_ov002_021aff4c
slot_family += func_ov002_021ff3bc Ov002_CountFreeMonsterZones Ov002_CanSpecialSummon Ov002_CanSpecialSummonExceptSource Ov002_IsZoneFreeIncludingBattle Ov002_CountFieldCardsIncludingBattle Ov002_IsZoneUsable Ov002_IsTrapMonster Ov002_SlotHasEffect func_ov002_021b4098 func_ov002_021b3cb0
slot_family += Ov002_FindCard Ov002_GetCardWord
common += build/width-abi/Ov002_GetCardWordByCopy.c tests/duel_query.c build/width-abi/func_ov002_021ff46c.c build/width-abi/func_ov002_021afb64.c build/width-abi/Ov002_CountFreeMonsterZonesFor.c

slot_family += func_ov002_021b0b0c func_ov002_021b0b54
common += card_assets.c card_lookup.c $(addprefix build/width-abi/,$(addsuffix .c,func_ov002_021b0bdc func_ov002_0229cfa0 func_ov002_0229cd88 func_ov002_0229cdb8 Ov002_FormatText func_ov002_0229cf10 func_ov002_0229cde8))

query_out ?= build/shared34
query_variant ?= --variant build/width-abi --variant build/pile-abi
.PHONY: width-baseline
width-baseline: query_out = build/pre-width
width-baseline: query_variant =
width-baseline: shared-inventory

slot_family += Ov002_CountInHand func_ov002_0226daec func_ov002_02270ca8 Ov002_SlotMatchesCardId func_ov002_021c23ac Ov002_GetRemoveInsteadMask
common += build/width-abi/func_ov002_0226db7c.c build/duel_background.c
.PHONY: width-report
width-report:
	$(MAKE) -f duel_probe.mk width-baseline
	$(MAKE) -f duel_probe.mk shared-inventory
	python3 -B duel_causes.py

common += ../src/main/IsValue12D3Or147E.c build/duel_genre.c build/width-abi/func_ov002_021b87f8.c ../src/overlay002/Ov002_CanActivateRoyalOppression.c

slot_family += Ov002_CountSlotsWhere func_ov002_02257888

slot_family += Ov002_GetTargetSlot
common += build/width-abi/Ov002_IsTargetStillThere.c
common += tests/duel_decks.c ../src/main/Deck_GetCount.c $(addprefix build/,$(addsuffix .c,deck-table Deck_GetFile Deck_GetName Deck_GetLevel Deck_Load GameText_Get GameText_Load GameText_Free))

common += build/duel-main.S build/deck-random.c tests/duel_random.c
common += $(addprefix ../src/main/,$(addsuffix .c,Card_GetOwnedCount Card_GetDeckLimit Card_GetFrame Card_IsFusion Save_IsGameCleared GetSystemWork gCardTableLength func_020a991c data/data_02102aa0))
common += build/duel-scene.c build/link-kind.c tests/duel_scene.c
common += $(addprefix ../src/main/,$(addsuffix .c,Link_GetKind func_020aaddc Duelist_AddToRecord Duelist_CountDuel Duelist_GetDuelsToday Duelist_GetPerson Duelist_IsSpirit SysWork_SetDuelResult))
common += card_readers.c tests/card_storage.c ../src/main/data/data_020c6a4c.c ../src/main/data/data_020c6b58.c
