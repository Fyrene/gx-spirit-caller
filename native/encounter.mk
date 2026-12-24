# Keep the main game's address-bearing records in their own translation units.
enc_views = duel-scene link-kind card-life card-views deck-table Deck_GetFile Deck_GetName Deck_GetLevel Deck_Load deck-random GameText_Get GameText_Load GameText_Free
enc_main = Deck_FindByName Deck_LevelToStars Duelist_GetStars Link_GetKind Duel_SetDeck Deck_GetCount Duelist_AddToRecord Duelist_CountDuel Duelist_GetPerson Duelist_GetDuelsToday Duelist_IsSpirit SysWork_SetDuelResult Card_GetOwnedCount Card_GetDeckLimit Card_GetFrame Card_IsFusion Card_GetKind Card_GetLevel Card_GetAttribute Card_IsMonster Card_IsToken Card_HasSameName gCardTableLength GetSystemWork Save_IsGameCleared
enc_gen = $(addprefix build/,$(addsuffix .c,$(enc_views))) build/duel-main.S
$(enc_gen) &: duel_probe.py duel_card_tables.py duel_readers.py duel_decks.py duel_main_storage.py duel_scene.py duel_data.py $(wildcard ../src/main/*.c) ../config/eur/arm9/symbols.txt $(ROM)
	python3 -B duel_probe.py "$(ROM)"
enc_defs = -DGetSystemWork=duel_system -Ddata_02104f1c=duel_overlay_pending -DTask_PostLocked=duel_alloc -DTask_InvokeLocked=duel_free -DTask_Invoke=duel_free -DFile_Load=duel_file_load -DFile_Read=func_02038ad4 -DDC_FlushRange=duel_flush -Dfunc_020a9950=duel_seed
define encounter
enc_$(1) = $$(addprefix build/$(1)/encounter/,$$(addsuffix .o,$$(enc_views) $$(enc_main) duel-main duel_heap duel_entry))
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
