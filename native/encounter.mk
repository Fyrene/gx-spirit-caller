include shuffle_units.mk
vpath data_ov002_%.c ../src/overlay002
vpath ov002_%.c ../src/overlay002
vpath func_ov002_0229cd4c.legacy.c ../libs/nitro
# Keep the main game's address-bearing records in their own translation units.
enc_views = duel-paths duel-scene link-kind card-life card-views deck-table Deck_GetFile Deck_GetName Deck_GetLevel Deck_Load deck-random GameText_Get GameText_Load GameText_Free
vpath gGxDmaChannel.c ../src/main/data
vpath data_020c6aa0.c ../src/main/data
vpath func_ov002_%.c ../src/overlay002
vpath Ov002_%.c ../src/overlay002
vpath data_ov002_022ca790.c ../src/overlay002
enc_main = object_gx $(addprefix func_0200,af08 af24 afc8 b06c b0c8 b124 b140 b15c b178 bef4 bf4c bfa4 bfcc) func_02022540 func_02022580 func_02022608 Vector_Interpolate func_02022af4 Rand_Next ScriptObject_Compare ScriptObject_ReadOperand func_ov002_0229e194 func_ov002_0229d32c func_ov002_0229e844 queue-position queue-pair queue-hand queue-id Card_IsPlacedByEffectOnly Card_SetMark func_0202bb40 Ov002_CopyCardWord Ov002_SetPlayerFlag func_ov002_021ba38c func_ov002_021ba4ec $(addprefix func_ov002_022,9d890 9da1c 9da60 9da84 9db44 9ed30 9eedc a60f4 a6324 a6500 a6860 a6cc4) queue-copy $(addprefix func_ov002_022,9e14c 9d2c8 9e814 a6d1c a3918 bd940) matrix22 MTX_ScaleApply22.legacy func_0201174c func_020196d8 func_ov002_02299d34 data_ov002_022cc154 gDepthBufferW GraphicsFile_FindBlock GraphicsFile_GetSpriteTiles data_ov002_022ca790 func_ov002_0229e128 $(shuf_src) func_ov002_0229cd4c.legacy command_hook func_ov002_0229ec04 data_020c6aa0 Layer_GetPlaneBit Layer_IsOnSubEngine func_0202cc8c func_ov002_022b52c4 ScriptObject_SetValue func_ov002_022b2fbc duel_gx_io gGxDmaChannel func_020110c4 func_02011178 data_020be754 data_02102aa0 Texture_Load Script_GetSharedValue Script_SetSharedValue func_0201ab80 data_020c6878 Card_ClearNewMarks Object3d_InitFade data_02186b00 data_020c6a4c data_020c6b58 Deck_FindByName Deck_LevelToStars Duelist_GetStars Link_GetKind Duel_SetDeck Deck_GetCount Duelist_AddToRecord Duelist_CountDuel Duelist_GetPerson Duelist_GetDuelsToday Duelist_IsSpirit SysWork_SetDuelResult Card_GetOwnedCount Card_GetDeckLimit Card_GetFrame Card_IsFusion Card_GetKind Card_GetLevel Card_GetAttribute Card_IsMonster Card_IsToken Card_HasSameName gCardTableLength GetSystemWork Save_IsGameCleared
enc_gen = $(addprefix build/,$(addsuffix .c,$(enc_views))) build/duel-main.S
$(enc_gen) &: duel_probe.py ../src/main/data/data_020be71c.s duel_graphics.py effect_headers.py ../src/overlay002/data/data_ov002_022cd090.s ../config/eur/arm9/overlays/ov002/relocs.txt duel_scripts.py ../config/eur/arm9/relocs.txt duel_card_tables.py duel_readers.py duel_decks.py duel_main_storage.py duel_scene.py duel_data.py $(wildcard ../src/main/*.c) ../config/eur/arm9/symbols.txt $(ROM)
	python3 -B duel_probe.py "$(ROM)"
enc_defs = -DSound_PlayEffect=func_02037208 -DgSinCosTable=data_020bef80 -DSysWork_GetStoryEvent=func_02018b94 -DSound_PlayMusic=func_020373cc -DDC_StoreRange=duel_flush -DgTextPalette=data_020b4728 -DGetSystemWork=duel_system -Ddata_02104f1c=duel_overlay_pending -DTask_PostLocked=duel_alloc -DTask_InvokeLocked=duel_free -DTask_Invoke=duel_free -DFile_Load=duel_file_load -DFile_Read=func_02038ad4 -DDC_FlushRange=duel_flush -Dfunc_020a9950=duel_seed
vpath data_02102aa0.c ../src/main/data
vpath data_02186b00.c ../src/main/data
vpath data_020c6a4c.c ../src/main/data
vpath data_020c6b58.c ../src/main/data
enc_main += $(addprefix func_ov002_,021b04c8 021b02f0 021b3c10 021b3c5c 022a1870 02265bd8) Card_GetIcon Ov002_CountInHand Ov002_CountMonsters Ov002_CountActiveCardsOf Ov002_FindFaceUpSpellOrTrap Ov002_GetSlotCardId Ov002_GetSlotEffectValue Ov002_IsCardProhibited Ov002_QueueSetPlayerFlag
include turn_effects.mk
include draw_selection.mk
boot_views = $(addprefix select-,opponent keypad column touch signed focus clear animation page Ov002_CanActivateLastWill Ov002_CountFreeMonsterZonesFor Ov002_CountListableCards Ov002_ListCards activation func_ov002_02203580 func_ov002_022598ec func_ov002_02259914 func_ov002_02259990 func_ov002_022599e8 func_ov002_0226db7c func_ov002_0226e6e0 func_ov002_0226f4dc graphics index lists offers zones)  $(addprefix turn-,02262994 Ov002_DiscardHandCard prompt phase-tile phase-end input hud Ov002_ComputeSlotLevel Ov002_GetSlotAttributeWithPriority 022555a4 021ded54 Ov002_DestroySlot Ov002_DestroySlots Ov002_MoveSlotsByEffect Ov002_FilterMovableSlots 021b025c 021b0388 Ov002_SlotHasEffect 021b4054 busy action 021b0bdc 021b0df8 Ov002_DestroyHandCard 02255e54 02255f6c mask link query 0226a928 selection effects dispatch) phase-open phase-update phase-tick duel-core object-nodes object-update object-f13c object-f2ac object-f4b4 object-f684 object-instance object-draw script-color script-pose script-texture script-material script-model script-archive script-camera script-motion script-command script-read script-math effect-slots effect-value field-a3b84 field-a4250 field-toggle field-enter field-mode field-start field-display field-aa7b8 field-aab4c $(addprefix hud-,enable 31a4 32c8 3434 3448 35d8 303c 5180) graphics-0229d820 graphics-022affe4 graphics-0229e4e8 graphics-022a5d28 duel-card-text duel-card-visible duel-thumbnail duel-upload-mini duel-init-next duel-display duel-mini duel-shared duel-view-pool duel-extra-pool $(addprefix gx-,camera lights G3X_GetMtxStackLevelPJ G3X_GetMtxStackLevelPV func_0208e700 func_0208e890 G3X_ClearFifo G3X_Init G3X_InitTable G3X_SetFog NNS_G3dInit func_0208e4d0 func_0202a998 func_02023d88 func_02023eb8 func_02023f28 func_02023f4c) duel-camera duel-light-pool duel-card-pool graphics-a37c4 graphics-aacc0 graphics-ae7b4 graphics-9f57c duel-init duel-vblank duel-start duel-object duel-textures duel-player duel-readers duel-fade
$(addprefix build/,$(addsuffix .c,$(boot_views))) build/duel_storage.S build/duel-menu.cpp &: draw_selection.py draw_selection.mk $(selection_sources) ../src/overlay002/data_ov002_022cbe10.c duel_display.py ../libs/nitro/func_ov002_022aacbc.legacy.c $(addprefix ../src/overlay002/,$(addsuffix .c,func_ov002_02262994 Ov002_DiscardHandCard func_ov002_021ae400 func_ov002_022b005c Ov002_ComputeSlotLevel Ov002_GetSlotAttributeWithPriority func_ov002_022555a4 func_ov002_021ded54 Ov002_DestroySlot Ov002_DestroySlots Ov002_MoveSlotsByEffect Ov002_FilterMovableSlots func_ov002_021d1250 func_ov002_021ca6f8 func_ov002_022b394c)) turn_views.py hand_width.py ../src/overlay002/Ov002_DestroyHandCard.c ../src/overlay002/Ov002_GetSpellImmunityMask.c build/queue-busy.c $(addprefix ../src/overlay002/func_ov002_,$(addsuffix .c,021b025c 021b0388 021b4054 021ae7a8 021b1254 021b141c 021b0bdc 021b0df8 02255e54 02255f6c 021b1570 021b59b0 021fd270 0226a928 02279b84 021e73a4 021b0930 021b08a8)) ../src/overlay002/Ov002_SlotHasEffect.c ../src/overlay002/func_ov002_021b0a30.c ../src/overlay002/ov002_021aeaf8.c ../src/overlay002/func_ov002_022b595c.c object_scene.py ../src/main/Object3d_Draw.c $(addprefix ../src/main/func_020,$(addsuffix .c,0cb50 0c874 0bd90 11100)) script_draw.py build/camera_scene.c ../src/main/Script_DrawAll.c ../src/main/func_02021c28.c ../src/main/func_020285bc.c ../src/main/func_020242d4.c ../src/main/func_0208e700.legacy.c ../src/main/func_0208e890.legacy.c $(wildcard ../src/main/G3X_GetMtxStackLevel*.legacy.c) object_pose.py object_command.py ../src/main/Script_GetCurrent.c $(addprefix ../src/main/func_020,$(addsuffix .c,25678 25880 265e4 0c428 0c558 0c594 25fe4 264f0 2695c 26ed8 26f28 0ef60 0efe0 0c078 0c284 0c65c 0c6ac 0c6fc 0c74c 0bca8 0bce4 0bd20)) object_update.py object_native.py object_instance.inc ../src/main/func_0200cf88.sp1p2.c script_texture.py script_texture.inc script_assets.py script_animation.py script_animation.inc script_model.py script_model.inc script_archive.py script_archive.inc ../src/main/func_0207dd20.legacy_sp3.c script_update.py script_card.py script_request.py script_motion.py script_layout.py $(addprefix ../src/main/,ScriptObject_RunCommand.c ScriptObject_GetValue.c ScriptObject_Calculate.c func_020215ec.c) effect_slots.py $(addprefix ../src/overlay002/,func_ov002_022bdb18.c func_ov002_022bdb88.c ov002_022bdd44.c func_ov002_022bbcb4.c) ../src/main/func_02022260.c ../src/main/Script_FindObject.c ../src/main/Script_SetCloseCallback.c affine_abi.py $(addprefix ../src/overlay002/func_ov002_022,$(addsuffix .c,a57b8 a392c a3f44 b809c a3b84 a4250 b3020)) duel_field.py ../src/overlay002/func_ov002_022aa7b8.c ../src/overlay002/func_ov002_022aab4c.c duel_hud.py $(wildcard ../src/overlay002/func_ov002_022b3*.c) ../src/overlay002/func_ov002_022b5180.c ../src/overlay002/func_ov002_022ad5d8.cpp ../src/overlay002/func_ov002_0229d820.c ../src/overlay002/func_ov002_0229e4e8.c duel_step_one.py ../src/overlay002/func_ov002_0229d01c.c ../src/overlay002/func_ov002_0229d09c.c duel_script_display.py ../src/overlay002/func_ov002_022b5590.c ../src/overlay002/func_ov002_022b9350.c duel_gx.py duel_camera.py ../src/main/data/data_0218fd10.c duel_script_pool.py duel_graphics.py $(wildcard ../src/overlay002/func_ov002_022a*.c) ../src/overlay002/func_ov002_0229f57c.c duel_boot.py duel_steps.py duel_storage.py build/duel-main.S build/comparison/eur.tsv $(wildcard ../src/overlay002/func_ov002_0229a*.c) $(ROM)
	python3 -B duel_steps.py "$(ROM)"
	python3 -B duel_storage.py
	python3 -B duel_boot.py
	python3 -B draw_selection.py "$(ROM)"
vpath data_ov002_022cbab4.c ../src/overlay002
define encounter
enc_$(1) = build/queue-$(1).obj build/shuffle-$(1).obj $$(addprefix build/$(1)/encounter/,$$(addsuffix .o,$$(enc_views) $$(boot_views) duel_storage $$(enc_main) duel-main duel-menu func_020111e4 func_020115e0 func_020115a8.legacy func_02011620 func_02011688 func_020116ec MTX_Concat43.legacy G3i_OrthoW_ VEC_CrossProduct.legacy VEC_DotProduct.legacy G3i_LookAt_ G3i_PerspectiveW_ func_02023214 duel_script_data duel-light-data duel-commands duel_heap duel_entry duel_records duel-scalars data_ov002_022cbab4))
build/$(1)/encounter/queue-pair.o: build/queue-pair.cpp
	@mkdir -p $$(@D)
	$$(ZIG) cc -target $(1) -O2 -fPIC -fno-exceptions -fno-rtti -nostdinc++ -c $$< -o $$@
build/$(1)/encounter/duel-menu.o: build/duel-menu.cpp
	@mkdir -p $$(@D)
	$$(ZIG) cc -target $(1) -O2 -fPIC -fno-exceptions -fno-rtti -nostdinc++ -c $$< -o $$@
build/$(1)/encounter/duel_script_data.o: build/duel-main.S ../src/main/data/data_020e0e70.c ../src/main/data/data_020e5c60.c
build/$(1)/encounter/duel-light-data.o: build/duel-main.S
	@mkdir -p $$(@D)
	$$(ZIG) cc -target $(1) -c build/duel-light-data.S -o $$@
build/$(1)/encounter/duel-commands.o: build/duel-main.S
	@mkdir -p $$(@D)
	$$(ZIG) cc -target $(1) -c build/duel-commands.S -o $$@
build/$(1)/encounter/duel-scalars.o: build/duel-main.S
	@mkdir -p $$(@D)
	$$(ZIG) cc -target $(1) -c build/duel_records.S -o $$@
build/$(1)/encounter/duel_records.o: build/duel-main.S
build/$(1)/encounter/duel_storage.o: build/duel_storage.S
	@mkdir -p $$(@D)
	$$(ZIG) cc -target $(1) -c $$< -o $$@
build/$(1)/encounter/duel-main.o: build/duel-main.S
	@mkdir -p $$(@D)
	$$(ZIG) cc -target $(1) -c $$< -o $$@
build/$(1)/encounter/func_ov002_0229ec04.o: build/pile-abi/func_ov002_0229ec04.c duel_card_tables.h encounter.mk
	@mkdir -p $$(@D)
	$$(ZIG) cc -target $(1) -O2 -fPIC -fno-strict-aliasing -Isdk34 -I../libs/nitro/include -I. $$(sdk) $$(enc_defs) -c $$< -o $$@
build/$(1)/encounter/pc/%.o: pc/%.c pc/duel.h pc/input.h ../include/game/ov002_duel.h
	@mkdir -p $$(@D)
	$$(ZIG) cc -target $(1) -O2 -I../include -c $$< -o $$@
build/$(1)/encounter/%.o: build/%.c duel_card_tables.h encounter.mk
	@mkdir -p $$(@D)
	$$(ZIG) cc -target $(1) -O2 -fPIC -fno-strict-aliasing -Isdk34 -I../libs/nitro/include -I. $$(sdk) $$(enc_defs) -c $$< -o $$@
build/$(1)/encounter/%.o: %.c duel_card_tables.h encounter.mk
	@mkdir -p $$(@D)
	$$(ZIG) cc -target $(1) -O2 -fPIC -fno-strict-aliasing -Isdk34 -I../libs/nitro/include -I. $$(sdk) $$(enc_defs) -c $$< -o $$@
endef
$(eval $(call encounter,x86_64-linux-gnu))
$(eval $(call encounter,x86_64-windows-gnu))

# Use libc's declarations for strcmp and the size_t-length string routines.
build/Deck_FindByName.c: ../src/main/Deck_FindByName.c encounter.mk
	@grep -qx '#include <runtime/string_compare.h>' $<
	sed 's|^#include <runtime/string_compare.h>$$|#include <string.h>|' $< >$@
