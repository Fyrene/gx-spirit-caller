# Keep the main game's address-bearing records in their own translation units.
enc_views = duel-paths duel-scene link-kind card-life card-views deck-table Deck_GetFile Deck_GetName Deck_GetLevel Deck_Load deck-random GameText_Get GameText_Load GameText_Free
enc_main = data_020be754 data_02102aa0 Script_InitShared data_020c6878 Card_ClearNewMarks Object3d_InitFade data_02186b00 data_020c6a4c data_020c6b58 Deck_FindByName Deck_LevelToStars Duelist_GetStars Link_GetKind Duel_SetDeck Deck_GetCount Duelist_AddToRecord Duelist_CountDuel Duelist_GetPerson Duelist_GetDuelsToday Duelist_IsSpirit SysWork_SetDuelResult Card_GetOwnedCount Card_GetDeckLimit Card_GetFrame Card_IsFusion Card_GetKind Card_GetLevel Card_GetAttribute Card_IsMonster Card_IsToken Card_HasSameName gCardTableLength GetSystemWork Save_IsGameCleared
enc_gen = $(addprefix build/,$(addsuffix .c,$(enc_views))) build/duel-main.S
$(enc_gen) &: duel_probe.py ../src/main/data/data_020be71c.s duel_graphics.py duel_scripts.py ../config/eur/arm9/relocs.txt duel_card_tables.py duel_readers.py duel_decks.py duel_main_storage.py duel_scene.py duel_data.py $(wildcard ../src/main/*.c) ../config/eur/arm9/symbols.txt $(ROM)
	python3 -B duel_probe.py "$(ROM)"
enc_defs = -DgTextPalette=data_020b4728 -DGetSystemWork=duel_system -Ddata_02104f1c=duel_overlay_pending -DTask_PostLocked=duel_alloc -DTask_InvokeLocked=duel_free -DTask_Invoke=duel_free -DFile_Load=duel_file_load -DFile_Read=func_02038ad4 -DDC_FlushRange=duel_flush -Dfunc_020a9950=duel_seed
vpath data_020e1854.c ../src/main/data
vpath data_02102aa0.c ../src/main/data
vpath data_02186b00.c ../src/main/data
vpath data_020c6a4c.c ../src/main/data
vpath data_020c6b58.c ../src/main/data
boot_views = duel-light-pool duel-card-pool graphics-a37c4 graphics-aacc0 graphics-ae7b4 graphics-9f57c duel-init duel-vblank duel-start duel-object duel-textures duel-player duel-readers duel-fade
$(addprefix build/,$(addsuffix .c,$(boot_views))) build/duel_storage.S &: duel_script_pool.py duel_graphics.py $(wildcard ../src/overlay002/func_ov002_022a*.c) ../src/overlay002/func_ov002_0229f57c.c duel_boot.py duel_steps.py duel_storage.py build/duel-main.S build/comparison/eur.tsv $(wildcard ../src/overlay002/func_ov002_0229a*.c) $(ROM)
	python3 -B duel_steps.py "$(ROM)"
	python3 -B duel_storage.py
	python3 -B duel_boot.py
vpath data_ov002_022cbab4.c ../src/overlay002
define encounter
enc_$(1) = $$(addprefix build/$(1)/encounter/,$$(addsuffix .o,$$(enc_views) $$(boot_views) duel_storage $$(enc_main) duel-main duel_script_data duel-light-data duel-commands data_020e1854 duel_heap duel_entry duel_records duel-scalars data_ov002_022cbab4))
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
