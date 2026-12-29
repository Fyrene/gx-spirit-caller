include pc.mk
.PHONY: creation-objects
creation-objects: $(call creation_objects,$(keyboard_units) $(creation_units))
.PHONY: title-test
title-test: $(OUT)/host/title-test $(OUT)/win64/title-test.exe
	$(OUT)/host/title-test
	$(WINE) $(OUT)/win64/title-test.exe
$(OUT)/host/title-test: tests/title_palette.c $(OUT)/host/libgxpc.a
	$(CC) -iquote ../include $(CPPFLAGS) $(CFLAGS) $^ -lm -o $@
$(OUT)/win64/title-test.exe: tests/title_palette.c $(OUT)/win64/libgxpc.a
	$(WINCC) -iquote ../include $(CPPFLAGS) $(CFLAGS) $^ -lm -o $@

.PHONY: title-run
title-run: $(OUT)/host/title-run $(OUT)/win64/title-run.exe
$(OUT)/host/title-run: tests/title_run.c pc/effect_output_linux.c tests/shop_trace.c tests/mail_trace.c tests/closet_trace.c tests/deck_trace.c tests/password_trace.c $(OUT)/host/libgxpc.a
	$(CC) $(CPPFLAGS) $(CFLAGS) $^ -DGX_ALSA -ldl -lm -o $@
$(OUT)/win64/title-run.exe: tests/title_run.c tests/visual_hash.c tests/shop_trace.c tests/mail_trace.c tests/closet_trace.c tests/deck_trace.c tests/password_trace.c $(OUT)/win64/libgxpc.a
	$(WINCC) -DGX_LCD_HASH $(CPPFLAGS) $(CFLAGS) $^ -lm -o $@

# Input exploration only. Never a game or regression target.
$(OUT)/host/plan-inputs: tests/title_run.c tests/shop_trace.c tests/mail_trace.c tests/closet_trace.c tests/deck_trace.c tests/password_trace.c $(OUT)/host/libgxpc.a
	$(CC) $(CPPFLAGS) $(CFLAGS) -DPLAN_INPUTS $^ -lm -o $@

# Separate test binaries. These never participate in the game or title-run.
campaign_tests := tests/title_run.c tests/shop_trace.c tests/mail_trace.c tests/closet_trace.c tests/deck_trace.c tests/password_trace.c
$(OUT)/host/plan-campaign: $(campaign_tests) $(OUT)/host/libgxpc.a
	$(CC) $(CPPFLAGS) $(CFLAGS) -DCAMPAIGN_FIXTURE -DPLAN_INPUTS $^ -lm -o $@
$(OUT)/host/campaign-test: $(campaign_tests) $(OUT)/host/libgxpc.a
	$(CC) $(CPPFLAGS) $(CFLAGS) -DCAMPAIGN_FIXTURE $^ -lm -o $@
$(OUT)/win64/campaign-test.exe: $(campaign_tests) $(OUT)/win64/libgxpc.a
	$(WINCC) $(CPPFLAGS) $(CFLAGS) -DCAMPAIGN_FIXTURE $^ -lm -o $@

.PHONY: creation-test
creation-test: $(OUT)/host/creation-test $(OUT)/win64/creation-test.exe
$(OUT)/host/creation-test: tests/creation_direct.c $(OUT)/host/libgxpc.a
	$(CC) $(CPPFLAGS) $(CFLAGS) $^ -lm -o $@
$(OUT)/win64/creation-test.exe: tests/creation_direct.c $(OUT)/win64/libgxpc.a
	$(WINCC) $(CPPFLAGS) $(CFLAGS) $^ -lm -o $@

.PHONY: day-test
day-test: $(OUT)/host/day-test $(OUT)/win64/day-test.exe
	$(OUT)/host/day-test
	$(WINE) $(OUT)/win64/day-test.exe
$(OUT)/host/day-test: tests/day.c $(OUT)/host/libgxpc.a
	$(CC) $(CPPFLAGS) $(CFLAGS) $^ -lm -o $@
$(OUT)/win64/day-test.exe: tests/day.c $(OUT)/win64/libgxpc.a
	$(WINCC) $(CPPFLAGS) $(CFLAGS) $^ -lm -o $@

.PHONY: academy-test
academy-test: $(OUT)/host/academy-test $(OUT)/win64/academy-test.exe
	cd build && "$(abspath $(OUT)/host/academy-test)" "$(abspath $(ROM))"
	cd build && $(WINE) "$(abspath $(OUT)/win64/academy-test.exe)" "Z:$(abspath $(ROM))"
$(OUT)/host/academy-test: tests/academy.c $(OUT)/host/libgxpc.a
	$(CC) $(CPPFLAGS) $(CFLAGS) $^ -lm -o $@
$(OUT)/win64/academy-test.exe: tests/academy.c $(OUT)/win64/libgxpc.a
	$(WINCC) $(CPPFLAGS) $(CFLAGS) $^ -lm -o $@

.PHONY: tree-test
tree-test: $(OUT)/host/tree-test $(OUT)/win64/tree-test.exe
	cd build && "$(abspath $(OUT)/host/tree-test)" "$(abspath $(ROM))"
	cd build && $(WINE) "$(abspath $(OUT)/win64/tree-test.exe)" "Z:$(abspath $(ROM))"
$(OUT)/host/tree-test: tests/tree.c $(OUT)/host/libgxpc.a
	$(CC) -iquote ../include $(CPPFLAGS) $(CFLAGS) $^ -lm -o $@
$(OUT)/win64/tree-test.exe: tests/tree.c $(OUT)/win64/libgxpc.a
	$(WINCC) -iquote ../include $(CPPFLAGS) $(CFLAGS) $^ -lm -o $@

.PHONY: deck-test
deck-test: $(OUT)/host/deck-test $(OUT)/win64/deck-test.exe
	cd build && "$(abspath $(OUT)/host/deck-test)" "$(abspath $(ROM))" "$(abspath $(IMAGE))" "$(abspath $(STORE))" $(if $(REPAIR),"$(abspath $(REPAIR))-host.bin" "$(abspath $(REFERENCE))")
	cd build && $(WINE) "$(abspath $(OUT)/win64/deck-test.exe)" "Z:$(abspath $(ROM))" "Z:$(abspath $(IMAGE))" "Z:$(abspath $(STORE))" $(if $(REPAIR),"Z:$(abspath $(REPAIR))-win.bin" "Z:$(abspath $(REFERENCE))")
$(OUT)/host/deck-test: tests/deck_store.c $(addprefix $(OUT)/host/,$(addsuffix .o,$(deck_menu) $(deck_pages) $(deck_details) deck/ov006_clear_save)) $(OUT)/host/libgxpc.a
	$(CC) $(CPPFLAGS) $(CFLAGS) $^ -lm -o $@
$(OUT)/win64/deck-test.exe: tests/deck_store.c $(addprefix $(OUT)/win64/,$(addsuffix .o,$(deck_menu) $(deck_pages) $(deck_details) deck/ov006_clear_save)) $(OUT)/win64/libgxpc.a
	$(WINCC) $(CPPFLAGS) $(CFLAGS) $^ -lm -o $@

.PHONY: password-test
password-test: $(OUT)/host/password-test $(OUT)/win64/password-test.exe
	cd build && "$(abspath $(OUT)/host/password-test)" "$(abspath $(ROM))"
	cd build && $(WINE) "$(abspath $(OUT)/win64/password-test.exe)" "Z:$(abspath $(ROM))"
$(OUT)/host/password-test: tests/password.c $(OUT)/host/libgxpc.a
	$(CC) $(CPPFLAGS) $(CFLAGS) -iquote pc/password -include pc/list/game/ov005_local.h -include pc/display_regs.h $^ -lm -o $@
$(OUT)/win64/password-test.exe: tests/password.c $(OUT)/win64/libgxpc.a
	$(WINCC) $(CPPFLAGS) $(CFLAGS) -iquote pc/password -include pc/list/game/ov005_local.h -include pc/display_regs.h $^ -lm -o $@

.PHONY: quiz-test
quiz-test: $(OUT)/host/quiz-test $(OUT)/win64/quiz-test.exe
	cd build && "$(abspath $(OUT)/host/quiz-test)" "$(abspath $(ROM))"
	cd build && $(WINE) "$(abspath $(OUT)/win64/quiz-test.exe)" "Z:$(abspath $(ROM))"
$(OUT)/host/quiz-test: tests/quiz.c $(OUT)/host/libgxpc.a
	$(CC) $(CPPFLAGS) $(CFLAGS) -iquote pc/quiz -include pc/list/game/ov005_local.h -include pc/display_regs.h $^ -lm -o $@
$(OUT)/win64/quiz-test.exe: tests/quiz.c $(OUT)/win64/libgxpc.a
	$(WINCC) $(CPPFLAGS) $(CFLAGS) -iquote pc/quiz -include pc/list/game/ov005_local.h -include pc/display_regs.h $^ -lm -o $@

$(OUT)/host/credits-test: tests/credits.c $(OUT)/host/libgxpc.a
	$(CC) $(CPPFLAGS) $(CFLAGS) -iquote pc/credits -include pc/list/game/ov005_local.h -include pc/deck/game/ov006_core.h -include pc/display_regs.h $^ -lm -o $@
$(OUT)/win64/credits-test.exe: tests/credits.c $(OUT)/win64/libgxpc.a
	$(WINCC) $(CPPFLAGS) $(CFLAGS) -iquote pc/credits -include pc/list/game/ov005_local.h -include pc/deck/game/ov006_core.h -include pc/display_regs.h $^ -lm -o $@

$(OUT)/host/tune-test: tests/tune.c $(OUT)/host/libgxpc.a
	$(CC) $(CPPFLAGS) $(CFLAGS) -iquote pc/deck -include pc/deck/game/ov006_core.h -include pc/display_regs.h $^ -lm -o $@
$(OUT)/win64/tune-test.exe: tests/tune.c $(OUT)/win64/libgxpc.a
	$(WINCC) $(CPPFLAGS) $(CFLAGS) -iquote pc/deck -include pc/deck/game/ov006_core.h -include pc/display_regs.h $^ -lm -o $@

$(OUT)/host/over-test: tests/over.c $(OUT)/host/libgxpc.a
	$(CC) $(CPPFLAGS) $(CFLAGS) -iquote pc/over -include pc/list/game/ov005_local.h -include pc/display_regs.h $^ -lm -o $@
$(OUT)/win64/over-test.exe: tests/over.c $(OUT)/win64/libgxpc.a
	$(WINCC) $(CPPFLAGS) $(CFLAGS) -iquote pc/over -include pc/list/game/ov005_local.h -include pc/display_regs.h $^ -lm -o $@

review_material := pc/links/func_ov002_02274bc0.c pc/links/func_ov002_02274ae0.c
observe_material := func_ov002_021ae400 func_ov002_022592ec Ov002_AiPickTarget Ov002_IsSlotProhibited Ov002_CountFreeMonsterZones Ov002_IsZoneUsable func_ov002_021de5d4 func_ov002_021dea48 Ov002_QueueDeckShuffle
review_activation := pc/links/summon.c
observe_activation := data_ov002_022ce288 data_ov002_022cf16c data_ov002_022cd744 func_ov002_021ae400 Ov002_CanActivateEffect func_ov002_0227ddf8 func_ov002_021ae4bc func_ov002_0226b094 Ov002_QueueCardActivation
review_restore := pc/request/hand.c pc/duel_queries.c pc/links/summon.c pc/trial/backup.c pc/phase_buttons.c pc/queue_copy.c $(OV)/data_ov002_022ca510.c
review_rules := pc/effects/slots.c pc/state/func_ov002_022537f8.c pc/replies/func_ov002_02280ad8.c pc/message/field_effects.c
review_scene := pc/story_code.c pc/ov011_pen.c pc/ov011_radar.c pc/ov011_script.c ../src/overlay011/ov011_goal.c pc/map_records.c pc/card_pool.c ../src/main/SysWork_GetDay.c
# Only these calls and globals are observed by the tests. Prefix both the
# test definitions and the references in the units under test. Other calls
# resolve against the normal archive, including on COFF without section GC.
observe_restore := Card_HasSameName Ov002_GetCardWord Ov002_QueueHandCardDeparture data_ov002_022cf16c func_ov002_0226acf8 pc_field_layout
observe_rules := Ov002_CountActiveMonstersIncludingBattle Ov002_QueueSetFieldSpell Sound_PlayEffect data_ov002_022ce288 data_ov002_022cf16c func_ov002_02257464 func_ov002_0227b090 func_ov002_022b35d8 gSharedState pc_slot_tests
observe_scene := FX_Atan2Idx GetSystemWork Ov000_LoadScriptByName Ov011_FindNearestSlot Ov011_GetSlotKind Ov011_GetSlotPosition Ov011_IsPersonFound Ov011_SetPersonFound Sound_FadeOut Sound_GetStatus Sound_PlayEffect Sound_SetPitch SysWork_GetNextScene SysWork_GetStoryEvent Touch_IsHeld Touch_IsReleased data_020c5ce4 data_020c5cf4 data_020c5d08 data_020c5d20 data_020c5d38 data_020c5d4c data_020c5d60 data_020c5d78 data_ov011_021d4000
review_flags = $(foreach sym,$(observe_$(1)),-D$(sym)=observe_$(sym))
review_omit = $(addprefix $(OUT)/win64/,$(patsubst %.c,%.o,$(patsubst pc/%,%,$(foreach f,$(review_$(1)),$(if $(filter ../src/%,$(f)),$(notdir $(f)),$(f))))))
define review_target
# COFF can pull a member before the test objects are resolved. Omit only
# those exact objects, keeping e.g. other directories' backup.o intact.
$(OUT)/win64/review-$(1).a: $(OUT)/win64/libgxpc.a tests/title.mk
	$(RM) $$@.tmp
	@$(WINAR) rcsD $$@.tmp $(filter-out $(call review_omit,$(1)),$(objects_win64))
	mv $$@.tmp $$@
$(OUT)/host/review-$(1): tests/type_only_$(1)_test.c $(review_$(1)) $(OUT)/host/libgxpc.a
	$$(CC) $$(CPPFLAGS) $$(CFLAGS) $(call review_flags,$(1)) tests/type_only_$(1)_test.c $(review_$(1)) $$(filter %.o,$$^) $$(filter %.a,$$^) -lm -o $$@
$(OUT)/win64/review-$(1).exe: tests/type_only_$(1)_test.c $(review_$(1)) $(OUT)/win64/review-$(1).a
	$$(WINCC) $$(CPPFLAGS) $$(CFLAGS) $(call review_flags,$(1)) tests/type_only_$(1)_test.c $(review_$(1)) $$(filter %.o,$$^) $$(filter %.a,$$^) -lm -o $$@
.PHONY: review-$(1)
review-$(1): $(OUT)/host/review-$(1) $(OUT)/win64/review-$(1).exe
ifneq ($(2),cards)
	$(OUT)/host/review-$(1)
	$$(WINE) $(OUT)/win64/review-$(1).exe
else
	cd "$$(REVIEW_ASSETS)" && "$$(abspath $$<)" "$$(abspath $$(ROM))"
	cd "$$(REVIEW_ASSETS)" && $$(WINE) "$$(abspath $(OUT)/win64/review-$(1).exe)" "Z:$$(abspath $$(ROM))"
endif
endef
$(foreach name,restore rules scene activation material,$(eval $(call review_target,$(name))))
.PHONY: review-tests
review-tests: review-restore review-rules review-scene review-activation review-material
$(OUT)/host/review-activation $(OUT)/win64/review-activation.exe: $(OV)/func_ov002_021f4a84.c

$(OUT)/host/progress-records: tests/progress_records.c $(OUT)/host/libgxpc.a
	$(CC) $(CPPFLAGS) $(CFLAGS) $^ -lm -o $@
$(OUT)/win64/progress-records.exe: tests/progress_records.c $(OUT)/win64/libgxpc.a
	$(WINCC) $(CPPFLAGS) $(CFLAGS) $^ -lm -o $@

$(OUT)/host/collection-records: tests/collection_records.c $(OUT)/host/libgxpc.a
	$(CC) $(CPPFLAGS) $(CFLAGS) $^ -lm -o $@
$(OUT)/win64/collection-records.exe: tests/collection_records.c $(OUT)/win64/libgxpc.a
	$(WINCC) $(CPPFLAGS) $(CFLAGS) $^ -lm -o $@

.PHONY: review-video
review-tests: review-video
review-video: $(OUT)/host/review-video $(OUT)/win64/review-video.exe
	$(OUT)/host/review-video
	$(WINE) $(OUT)/win64/review-video.exe
$(OUT)/host/review-video: tests/review_video.c $(OUT)/host/libgxpc.a
	$(CC) $(CPPFLAGS) $(CFLAGS) $^ -lm -o $@
$(OUT)/win64/review-video.exe: tests/review_video.c $(OUT)/win64/libgxpc.a
	$(WINCC) $(CPPFLAGS) $(CFLAGS) $^ -lm -o $@

define review_trace
$(OUT)/host/review-$(1): tests/review_$(1).c $(OUT)/host/libgxpc.a
	$$(CC) $$(CPPFLAGS) $$(CFLAGS) $$^ -lm -o $$@
$(OUT)/win64/review-$(1).exe: tests/review_$(1).c $(OUT)/win64/libgxpc.a
	$$(WINCC) $$(CPPFLAGS) $$(CFLAGS) $$^ -lm -o $$@
endef
$(foreach name,fx end,$(eval $(call review_trace,$(name))))
.PHONY: review-end review-fx
review-end: $(OUT)/host/review-end $(OUT)/win64/review-end.exe
	$< >$<.trace
	$(WINE) $(OUT)/win64/review-end.exe >$(OUT)/win64/review-end.trace
	python3 -B tests/review_end.py "$(ROM)" $<.trace $(OUT)/win64/review-end.trace
review-fx: $(OUT)/host/review-fx $(OUT)/win64/review-fx.exe
	python3 -B tests/review_fx.py $^

$(eval $(call review_trace,script))
.PHONY: review-slots review-script
review-tests: review-slots review-script review-fx
review-script: $(OUT)/host/review-script $(OUT)/win64/review-script.exe
	$<
	$(WINE) $(OUT)/win64/review-script.exe
review-slots: $(OUT)/host/review-slots $(OUT)/win64/review-slots.exe
	$<
	$(WINE) $(OUT)/win64/review-slots.exe
slot_inputs := tests/review_slots.c tests/review_slots_eur.c
slot_sources := $(addprefix $(OV)/,Ov002_ReturnSlotToDeck.c Ov002_ReturnSlotToHand.c Ov002_SendSlotToGrave.c \
    Ov002_TributeSlot.c func_ov002_021dea04.c func_ov002_021deac8.c \
    Ov002_ReturnSlotsToHand.c Ov002_ReturnSlotsToDeck.c Ov002_SendSlotsToGrave.c \
    func_ov002_021dec10.c func_ov002_021de528.c func_ov002_021de598.c \
    func_ov002_021ded54.c func_ov002_021deb28.c)
$(OUT)/host/review-slots: $(slot_inputs) $(slot_sources) $(OUT)/host/libgxpc.a
	$(CC) $(CPPFLAGS) $(CFLAGS) $(slot_inputs) $(filter %.a,$^) -lm -o $@
$(OUT)/win64/review-slots.exe: $(slot_inputs) $(slot_sources) $(OUT)/win64/libgxpc.a
	$(WINCC) $(CPPFLAGS) $(CFLAGS) $(slot_inputs) $(filter %.a,$^) -lm -o $@

$(eval $(call review_trace,supercharge))
REVIEW_ASSETS ?= build/solo
.PHONY: review-supercharge
review-supercharge: $(OUT)/host/review-supercharge $(OUT)/win64/review-supercharge.exe
	cd "$(REVIEW_ASSETS)" && "$(abspath $<)" "$(abspath $(ROM))"
	cd "$(REVIEW_ASSETS)" && $(WINE) "$(abspath $(OUT)/win64/review-supercharge.exe)" "Z:$(abspath $(ROM))"

$(eval $(call review_trace,banks))
.PHONY: review-banks
review-tests: review-banks
review-banks: $(OUT)/host/review-banks $(OUT)/win64/review-banks.exe
	$<
	$(WINE) $(OUT)/win64/review-banks.exe

$(eval $(call review_trace,catalog))
.PHONY: review-catalog
review-catalog: $(OUT)/host/review-catalog $(OUT)/win64/review-catalog.exe
	$< >$<.trace
	$(WINE) $(OUT)/win64/review-catalog.exe >$(OUT)/win64/review-catalog.trace
	python3 -B tests/review_catalog.py "$(ROM)" $<.trace $(OUT)/win64/review-catalog.trace

# Compile the original wait-state handlers separately. Only the test
# objects get alternate names. The game archive has normal symbol names.
message_ids := baf44 bb074 bb4b8 bd9c0 bb6fc bb84c bb9d8 bbb18 bd080 bd2c4 bc0b8 bced8 bbe88 bd1fc bd428 bd5a4 bd804 bd940
message_eur := $(addprefix func_ov002_022,$(message_ids))
message_renames := $(message_eur) data_ov002_022d28fc data_ov002_022d1af8
message_flags := $(foreach sym,$(message_renames),-D$(sym)=eur_$(sym))
define message_original
$(OUT)/$(1)/review-msg-%.o: ../src/overlay002/%.c tests/title.mk tests/review_message_paths.h
	@mkdir -p $$(@D)
	$(2) $$(CPPFLAGS) $$(CFLAGS) $$(message_flags) \
	    -Dfunc_ov002_022bdb88=$$(if $$(filter func_ov002_022bbe88 func_ov002_022bb4b8,$$*),eur_pointer_effect,eur_func_ov002_022bdb88) \
	    -Dfunc_ov002_022b867c=eur_locate -DSound_PlayMusic=observe_Sound_PlayMusic -DSound_FadeOut=eur_fade \
	    -Dfunc_ov002_022b3898=eur_hud -include tests/review_message_paths.h \
	    -DSound_PlayEffect=observe_Sound_PlayEffect -Dfunc_ov002_022a6324=observe_func_ov002_022a6324 -c $$< -o $$@
endef
$(eval $(call message_original,host,$(CC)))
$(eval $(call message_original,win64,$(WINCC)))
review_messages := tests/review_spell_read.c pc/message/field_effects.c $(addprefix pc/message/state_,1fc.c 428.c 5a4.c 804.c 940.c)
observe_messages := func_ov002_022b867c func_ov002_022b35d8 Sound_PlayMusic Sound_FadeOut Sound_PlayEffect func_ov002_022a6324 func_ov002_022bdb88
$(OUT)/host/review-messages: $(addprefix $(OUT)/host/review-msg-,$(addsuffix .o,$(message_eur)))
$(OUT)/win64/review-messages.exe: $(addprefix $(OUT)/win64/review-msg-,$(addsuffix .o,$(message_eur)))
$(eval $(call review_target,messages))
review-tests: review-messages

review_life := pc/command_life.c pc/Ov002_DealEffectDamage.c pc/life_effect.c
observe_life := data_ov002_022ce950 gOv002_Battle data_ov002_022cd73c func_ov002_0229ade0 Ov002_IsScreenCommandBusy func_ov002_021b1f20 data_ov002_022ce288 Ov002_QueueLoseLifePointsByEffect func_ov002_0226ad5c Ov002_QueueGainLifePoints func_ov002_0220eb00 func_ov002_021e2b3c func_ov002_021e2c5c
$(eval $(call review_target,life,cards))
$(OUT)/host/review-life $(OUT)/win64/review-life.exe: ../src/overlay002/Ov002_DealEffectDamage.c
review-supercharge: review-life

$(eval $(call review_trace,limits))
.PHONY: review-limits
review-supercharge: review-limits
review-limits: $(OUT)/host/review-limits $(OUT)/win64/review-limits.exe
	cd "$(REVIEW_ASSETS)" && "$(abspath $<)" "$(abspath $(ROM))"
	cd "$(REVIEW_ASSETS)" && $(WINE) "$(abspath $(OUT)/win64/review-limits.exe)" "Z:$(abspath $(ROM))"

$(eval $(call review_trace,layout))
.PHONY: review-layout
review-tests: review-layout
review-layout: $(OUT)/host/review-layout $(OUT)/win64/review-layout.exe
	$<
	$(WINE) $(OUT)/win64/review-layout.exe

$(eval $(call review_trace,display))
.PHONY: review-display
review-tests: review-display
review-display: $(OUT)/host/review-display $(OUT)/win64/review-display.exe
	$<
	$(WINE) $(OUT)/win64/review-display.exe

$(eval $(call review_trace,script_state))
.PHONY: review-script-state
review-tests: review-script-state
review-script-state: $(OUT)/host/review-script_state $(OUT)/win64/review-script_state.exe
	$<
	$(WINE) $(OUT)/win64/review-script_state.exe

$(eval $(call review_trace,traps))
.PHONY: review-traps
review-tests: review-traps
review-traps: $(OUT)/host/review-traps $(OUT)/win64/review-traps.exe
	cd "$(REVIEW_ASSETS)" && "$(abspath $<)" "$(abspath $(ROM))"
	cd "$(REVIEW_ASSETS)" && $(WINE) "$(abspath $(OUT)/win64/review-traps.exe)" "Z:$(abspath $(ROM))"
	python3 -B tests/review_traps.py "$(ROM)"

$(eval $(call review_trace,headers))
.PHONY: review-headers
review-tests: review-headers
review-headers: $(OUT)/host/review-headers $(OUT)/win64/review-headers.exe
	$< "$(REVIEW_ASSETS)/pc-scripts.bin" >$<.trace
	$(WINE) $(OUT)/win64/review-headers.exe "Z:$(abspath $(REVIEW_ASSETS)/pc-scripts.bin)" >$(OUT)/win64/review-headers.trace
	python3 -B tests/review_headers.py "$(ROM)" $<.trace $(OUT)/win64/review-headers.trace

$(eval $(call review_trace,copies))
.PHONY: review-copies
review-tests: review-copies
review-copies: $(OUT)/host/review-copies $(OUT)/win64/review-copies.exe
	cd "$(REVIEW_ASSETS)" && "$(abspath $<)" "$(abspath $(ROM))"
	cd "$(REVIEW_ASSETS)" && $(WINE) "$(abspath $(OUT)/win64/review-copies.exe)" "Z:$(abspath $(ROM))"

$(eval $(call review_trace,bindings))
.PHONY: review-bindings
review-tests: review-bindings
review-bindings: $(OUT)/host/review-bindings $(OUT)/win64/review-bindings.exe
	$<
	$(WINE) $(OUT)/win64/review-bindings.exe

$(eval $(call review_trace,handfilters))
.PHONY: review-handfilters
review-tests: review-handfilters
review-handfilters: $(OUT)/host/review-handfilters $(OUT)/win64/review-handfilters.exe
	cd "$(REVIEW_ASSETS)" && "$(abspath $<)" "$(abspath $(ROM))"
	cd "$(REVIEW_ASSETS)" && $(WINE) "$(abspath $(OUT)/win64/review-handfilters.exe)" "Z:$(abspath $(ROM))"

$(eval $(call review_trace,script_pools))
$(OUT)/host/review-script_pools $(OUT)/win64/review-script_pools.exe: .EXTRA_PREREQS := tests/review_visuals.inc ../src/main/func_02029f74.c
.PHONY: review-script-pools
review-tests: review-script-pools
review-script-pools: $(OUT)/host/review-script_pools $(OUT)/win64/review-script_pools.exe
	$< "$(REVIEW_ASSETS)/pc-scripts.bin"
	$(WINE) $(OUT)/win64/review-script_pools.exe "Z:$(abspath $(REVIEW_ASSETS)/pc-scripts.bin)"
$(eval $(call review_trace,fonts))
.PHONY: review-fonts
review-tests: review-fonts
review-fonts: $(OUT)/host/review-fonts $(OUT)/win64/review-fonts.exe
	cd "$(REVIEW_ASSETS)" && "$(abspath $<)" "$(abspath $(ROM))"
	cd "$(REVIEW_ASSETS)" && $(WINE) "$(abspath $(OUT)/win64/review-fonts.exe)" "Z:$(abspath $(ROM))"

# Optional EUR C differential. Clang for the legacy reference declarations.
REFCC ?= $(if $(ZIG),$(ZIG) cc,clang)
.PHONY: review-text-layout
review-text-layout: $(OUT)/host/review-text-layout $(OUT)/win64/review-text-layout.exe
	cd "$(REVIEW_ASSETS)" && "$(abspath $<)" "$(abspath $(ROM))"
	cd "$(REVIEW_ASSETS)" && $(WINE) "$(abspath $(OUT)/win64/review-text-layout.exe)" "Z:$(abspath $(ROM))"
text_ref_inputs := tests/review_text_ref.c tests/review_text_ref.h ../src/main/func_02003f70.c ../src/main/func_020048c0.c
$(OUT)/host/text-ref.o: $(text_ref_inputs)
	@mkdir -p $(@D)
	$(REFCC) $(CFLAGS) -c $< -o $@
$(OUT)/win64/text-ref.o: $(text_ref_inputs)
	@mkdir -p $(@D)
	$(WINCC) $(CFLAGS) -c $< -o $@
$(OUT)/host/review-text-layout: tests/review_text_layout.c $(OUT)/host/text-ref.o $(OUT)/host/libgxpc.a tests/review_text_ref.h
	$(CC) $(CPPFLAGS) $(CFLAGS) $(filter-out %.h,$^) -lm -o $@
$(OUT)/win64/review-text-layout.exe: tests/review_text_layout.c $(OUT)/win64/text-ref.o $(OUT)/win64/libgxpc.a tests/review_text_ref.h
	$(WINCC) $(CPPFLAGS) $(CFLAGS) $(filter-out %.h,$^) -lm -o $@

$(eval $(call review_trace,glyphs))
.PHONY: review-glyphs
review-tests: review-glyphs
review-glyphs: $(OUT)/host/review-glyphs $(OUT)/win64/review-glyphs.exe
	cd "$(REVIEW_ASSETS)" && "$(abspath $<)" "$(abspath $(ROM))"
	cd "$(REVIEW_ASSETS)" && $(WINE) "$(abspath $(OUT)/win64/review-glyphs.exe)" "Z:$(abspath $(ROM))"

$(eval $(call review_trace,residency))
.PHONY: review-residency
review-tests: review-residency
review-residency: $(OUT)/host/review-residency $(OUT)/win64/review-residency.exe
	$<
	$(WINE) $(OUT)/win64/review-residency.exe

$(eval $(call review_trace,track_memory))
.PHONY: review-track_memory
review-tests: review-track_memory
review-track_memory: $(OUT)/host/review-track_memory $(OUT)/win64/review-track_memory.exe
	$<
	$(WINE) $(OUT)/win64/review-track_memory.exe

$(eval $(call review_trace,card_panel))
.PHONY: review-card_panel
review-tests: review-card_panel
review-card_panel: $(OUT)/host/review-card_panel $(OUT)/win64/review-card_panel.exe
	cd "$(REVIEW_ASSETS)" && "$(abspath $<)" "$(abspath $(ROM))"
	cd "$(REVIEW_ASSETS)" && $(WINE) "$(abspath $(OUT)/win64/review-card_panel.exe)" "Z:$(abspath $(ROM))"

$(eval $(call review_trace,recipe_storage))
.PHONY: review-recipe-storage
review-recipe-storage: $(OUT)/host/review-recipe_storage $(OUT)/win64/review-recipe_storage.exe
	test -f "$(IMAGE)" && test -f "$(REFERENCE)"
	mkdir "$(RECIPE_TEST_DIR)"
	cd "$(REVIEW_ASSETS)" && "$(abspath $<)" "$(abspath $(ROM))" "$(abspath $(IMAGE))" "$(abspath $(REFERENCE))" "$(abspath $(RECIPE_TEST_DIR))/host.bin" "$(abspath $(RECIPE_TEST_DIR))/host-erase.bin"
	cd "$(REVIEW_ASSETS)" && $(WINE) "$(abspath $(OUT)/win64/review-recipe_storage.exe)" "Z:$(abspath $(ROM))" "Z:$(abspath $(IMAGE))" "Z:$(abspath $(REFERENCE))" "Z:$(abspath $(RECIPE_TEST_DIR))/win.bin" "Z:$(abspath $(RECIPE_TEST_DIR))/win-erase.bin"
	python3 -B tests/review_recipe_devices.py "$(REFERENCE)" "$(RECIPE_TEST_DIR)"

.PHONY: review-will
review-will: $(OUT)/host/review-will $(OUT)/win64/review-will.exe
	$<
	$(WINE) $(OUT)/win64/review-will.exe
$(OUT)/host/review-will: tests/review_will.c $(OUT)/host/resolve/Ov002_ResolveLastWill.o
	$(CC) $(CPPFLAGS) $(CFLAGS) $^ -o $@
$(OUT)/win64/review-will.exe: tests/review_will.c $(OUT)/win64/resolve/Ov002_ResolveLastWill.o
	$(WINCC) $(CPPFLAGS) $(CFLAGS) $^ -o $@

$(eval $(call review_trace,targets))
.PHONY: review-targets
review-targets: $(OUT)/host/review-targets $(OUT)/win64/review-targets.exe
	$<
	$(WINE) $(OUT)/win64/review-targets.exe
$(eval $(call review_trace,actions))
.PHONY: review-actions
review-actions: $(OUT)/host/review-actions $(OUT)/win64/review-actions.exe
	cd "$(REVIEW_ASSETS)" && "$(abspath $<)" "$(abspath $(ROM))"
	cd "$(REVIEW_ASSETS)" && $(WINE) "$(abspath $(OUT)/win64/review-actions.exe)" "Z:$(abspath $(ROM))"
$(eval $(call review_trace,immunity))
.PHONY: review-immunity
review-immunity: $(OUT)/host/review-immunity $(OUT)/win64/review-immunity.exe
	cd "$(REVIEW_ASSETS)" && "$(abspath $<)" "$(abspath $(ROM))"
	cd "$(REVIEW_ASSETS)" && $(WINE) "$(abspath $(OUT)/win64/review-immunity.exe)" "Z:$(abspath $(ROM))"
review-tests: review-will review-targets review-actions review-immunity
$(eval $(call review_trace,reuse))
.PHONY: review-reuse
review-reuse: $(OUT)/host/review-reuse $(OUT)/win64/review-reuse.exe
	cd "$(REVIEW_ASSETS)" && "$(abspath $<)" "$(abspath $(ROM))"
	cd "$(REVIEW_ASSETS)" && $(WINE) "$(abspath $(OUT)/win64/review-reuse.exe)" "Z:$(abspath $(ROM))"
review-tests: review-reuse

review_stat_inputs := tests/review_ai_stats.c tests/review_stats_eur.c tests/review_stats_scan.c
review_stat_deps := $(OV)/func_ov002_02283bc8.c $(addprefix $(OV)/func_ov002_,0227aee0.c 0227af30.c 02280a1c.c 02283908.c)
$(OUT)/host/review-ai_stats: $(review_stat_inputs) $(review_stat_deps) $(OUT)/host/libgxpc.a
	$(CC) $(CPPFLAGS) $(CFLAGS) $(review_stat_inputs) $(OUT)/host/libgxpc.a -lm -o $@
$(OUT)/win64/review-ai_stats.exe: $(review_stat_inputs) $(review_stat_deps) $(OUT)/win64/libgxpc.a
	$(WINCC) $(CPPFLAGS) $(CFLAGS) $(review_stat_inputs) $(OUT)/win64/libgxpc.a -lm -o $@
.PHONY: review-ai_stats
review-ai_stats: $(OUT)/host/review-ai_stats $(OUT)/win64/review-ai_stats.exe
	cd "$(REVIEW_ASSETS)" && "$(abspath $<)" "$(abspath $(ROM))"
	cd "$(REVIEW_ASSETS)" && $(WINE) "$(abspath $(OUT)/win64/review-ai_stats.exe)" "Z:$(abspath $(ROM))"
review-tests: review-ai_stats
$(eval $(call review_trace,scores))
.PHONY: review-scores
review-scores: $(OUT)/host/review-scores $(OUT)/win64/review-scores.exe
	cd "$(REVIEW_ASSETS)" && "$(abspath $<)" "$(abspath $(ROM))"
	cd "$(REVIEW_ASSETS)" && $(WINE) "$(abspath $(OUT)/win64/review-scores.exe)" "Z:$(abspath $(ROM))"
review-tests: review-scores

gate_inputs := tests/review_gates.c tests/review_gates_eur.c tests/review_stats_eur.c
gate_deps := $(OV)/Ov002_PassesAttackRestrictions.c $(review_stat_deps)
$(OUT)/host/review-gates: $(gate_inputs) $(gate_deps) $(OUT)/host/libgxpc.a
	$(CC) $(CPPFLAGS) $(CFLAGS) $(gate_inputs) $(OUT)/host/libgxpc.a -lm -o $@
$(OUT)/win64/review-gates.exe: $(gate_inputs) $(gate_deps) $(OUT)/win64/libgxpc.a
	$(WINCC) $(CPPFLAGS) $(CFLAGS) $(gate_inputs) $(OUT)/win64/libgxpc.a -lm -o $@
.PHONY: review-gates
review-gates: $(OUT)/host/review-gates $(OUT)/win64/review-gates.exe
	cd "$(REVIEW_ASSETS)" && "$(abspath $<)" "$(abspath $(ROM))"
	cd "$(REVIEW_ASSETS)" && $(WINE) "$(abspath $(OUT)/win64/review-gates.exe)" "Z:$(abspath $(ROM))"
review-tests: review-gates
$(eval $(call review_trace,domains))
.PHONY: review-domains
review-domains: $(OUT)/host/review-domains $(OUT)/win64/review-domains.exe
	cd "$(REVIEW_ASSETS)" && "$(abspath $<)" "$(abspath $(ROM))"
	cd "$(REVIEW_ASSETS)" && $(WINE) "$(abspath $(OUT)/win64/review-domains.exe)" "Z:$(abspath $(ROM))"
	python3 -B tests/review_domains.py "$(ROM)"
review-tests: review-domains
$(eval $(call review_trace,hand_rows))
$(OUT)/host/review-hand_rows $(OUT)/win64/review-hand_rows.exe: .EXTRA_PREREQS := tests/review_owner_filters.inc
.PHONY: review-hand_rows
review-hand_rows: $(OUT)/host/review-hand_rows $(OUT)/win64/review-hand_rows.exe
	cd "$(REVIEW_ASSETS)" && "$(abspath $<)" "$(abspath $(ROM))"
	cd "$(REVIEW_ASSETS)" && $(WINE) "$(abspath $(OUT)/win64/review-hand_rows.exe)" "Z:$(abspath $(ROM))"
review-tests: review-hand_rows

$(eval $(call review_trace,summon_rows))
.PHONY: review-summon_rows
review-summon_rows: $(OUT)/host/review-summon_rows $(OUT)/win64/review-summon_rows.exe
	python3 -B tests/check_frame_bindings.py "$(ROM)"
	$<
	$(WINE) $(OUT)/win64/review-summon_rows.exe
review-tests: review-summon_rows
$(eval $(call review_trace,ai_rows))
.PHONY: review-ai_rows
review-ai_rows: $(OUT)/host/review-ai_rows $(OUT)/win64/review-ai_rows.exe
	cd "$(REVIEW_ASSETS)" && "$(abspath $<)" "$(abspath $(ROM))"
	cd "$(REVIEW_ASSETS)" && $(WINE) "$(abspath $(OUT)/win64/review-ai_rows.exe)" "Z:$(abspath $(ROM))"
review-tests: review-ai_rows

.PHONY: review-packs
review-packs: $(OUT)/host/review-packs $(OUT)/win64/review-packs.exe
	$<
	$(WINE) $(OUT)/win64/review-packs.exe
$(OUT)/host/review-packs: tests/review_packs.c $(OUT)/host/libgxpc.a tests/review_packs_eur.inc
	$(CC) $(CPPFLAGS) $(CFLAGS) $(filter-out %.inc,$^) -lm -o $@
$(OUT)/win64/review-packs.exe: tests/review_packs.c $(OUT)/win64/libgxpc.a tests/review_packs_eur.inc
	$(WINCC) $(CPPFLAGS) $(CFLAGS) $(filter-out %.inc,$^) -lm -o $@
review-tests: review-packs
$(eval $(call review_trace,academy_rows))
.PHONY: review-academy_rows
review-academy_rows: $(OUT)/host/review-academy_rows $(OUT)/win64/review-academy_rows.exe
	cd "$(REVIEW_ASSETS)" && "$(abspath $<)" "$(abspath $(ROM))"
	cd "$(REVIEW_ASSETS)" && $(WINE) "$(abspath $(OUT)/win64/review-academy_rows.exe)" "Z:$(abspath $(ROM))"
review-tests: review-academy_rows
$(eval $(call review_trace,gifts))
.PHONY: review-gifts
review-gifts: $(OUT)/host/review-gifts $(OUT)/win64/review-gifts.exe
	cd "$(REVIEW_ASSETS)" && "$(abspath $<)" "$(abspath $(ROM))"
	cd "$(REVIEW_ASSETS)" && $(WINE) "$(abspath $(OUT)/win64/review-gifts.exe)" "Z:$(abspath $(ROM))"
review-tests: review-gifts
$(eval $(call review_trace,postduel))
.PHONY: review-postduel
review-postduel: $(OUT)/host/review-postduel $(OUT)/win64/review-postduel.exe
	cd "$(REVIEW_ASSETS)" && "$(abspath $<)" "$(abspath $(ROM))" >"$(abspath $<.trace)"
	cd "$(REVIEW_ASSETS)" && $(WINE) "$(abspath $(OUT)/win64/review-postduel.exe)" "Z:$(abspath $(ROM))" >"$(abspath $(OUT)/win64/review-postduel.trace)"
	python3 -B tests/review_postduel.py "$(ROM)" $<.trace $(OUT)/win64/review-postduel.trace
review-tests: review-postduel

$(eval $(call review_trace,texts))
.PHONY: review-texts
review-texts: $(OUT)/host/review-texts $(OUT)/win64/review-texts.exe
	python3 -B tests/review_texts.py "$(ROM)" >$<.names
	cd "$(REVIEW_ASSETS)" && "$(abspath $<)" "$(abspath $(ROM))" <"$(abspath $<.names)" >"$(abspath $<.trace)"
	cd "$(REVIEW_ASSETS)" && $(WINE) "$(abspath $(OUT)/win64/review-texts.exe)" "Z:$(abspath $(ROM))" <"$(abspath $<.names)" >"$(abspath $(OUT)/win64/review-texts.trace)"
	python3 -B tests/review_texts.py "$(ROM)" $<.trace $(OUT)/win64/review-texts.trace
review-tests: review-texts
$(eval $(call review_trace,stack))
.PHONY: review-stack
review-stack: $(OUT)/host/review-stack $(OUT)/win64/review-stack.exe
	cd "$(REVIEW_ASSETS)" && "$(abspath $<)" "$(abspath $(ROM))"
	cd "$(REVIEW_ASSETS)" && $(WINE) "$(abspath $(OUT)/win64/review-stack.exe)" "Z:$(abspath $(ROM))"
review-tests: review-stack
$(eval $(call review_trace,spirits))
.PHONY: review-spirits
review-spirits: $(OUT)/host/review-spirits $(OUT)/win64/review-spirits.exe
	cd "$(REVIEW_ASSETS)" && "$(abspath $<)" "$(abspath $(ROM))"
	cd "$(REVIEW_ASSETS)" && $(WINE) "$(abspath $(OUT)/win64/review-spirits.exe)" "Z:$(abspath $(ROM))"
review-tests: review-spirits
$(OUT)/host/review-calendar: tests/review_calendar.c $(OUT)/host/libgxpc.a tests/review_calendar_eur.inc
	$(CC) $(CPPFLAGS) $(CFLAGS) $(filter-out %.inc,$^) -lm -o $@
$(OUT)/win64/review-calendar.exe: tests/review_calendar.c $(OUT)/win64/libgxpc.a tests/review_calendar_eur.inc
	$(WINCC) $(CPPFLAGS) $(CFLAGS) $(filter-out %.inc,$^) -lm -o $@
.PHONY: review-calendar
review-calendar: $(OUT)/host/review-calendar $(OUT)/win64/review-calendar.exe
	cd "$(REVIEW_ASSETS)" && "$(abspath $<)" "$(abspath $(ROM))"
	cd "$(REVIEW_ASSETS)" && $(WINE) "$(abspath $(OUT)/win64/review-calendar.exe)" "Z:$(abspath $(ROM))"
review-tests: review-calendar
$(eval $(call review_trace,oam))
.PHONY: review-oam
review-oam: $(OUT)/host/review-oam $(OUT)/win64/review-oam.exe
	cd "$(REVIEW_ASSETS)" && "$(abspath $<)" "$(abspath $(ROM))"
	cd "$(REVIEW_ASSETS)" && $(WINE) "$(abspath $(OUT)/win64/review-oam.exe)" "Z:$(abspath $(ROM))"
review-tests: review-oam
$(eval $(call review_trace,tracks))
.PHONY: review-tracks
review-tracks: $(OUT)/host/review-tracks $(OUT)/win64/review-tracks.exe
	python3 -B tests/review_capacities.py "$(ROM)" >$(OUT)/host/review-banks.txt
	cd "$(REVIEW_ASSETS)" && "$(abspath $<)" "$(abspath $(ROM))" "$(abspath $(OUT)/host/review-banks.txt)"
	cd "$(REVIEW_ASSETS)" && $(WINE) "$(abspath $(OUT)/win64/review-tracks.exe)" "Z:$(abspath $(ROM))" "Z:$(abspath $(OUT)/host/review-banks.txt)"
review-tests: review-tracks
$(eval $(call review_trace,materials))
$(OUT)/host/review-materials $(OUT)/win64/review-materials.exe: .EXTRA_PREREQS := tests/review_model_lists.inc tests/review_object_life.inc tests/review_texture_ports.inc
.PHONY: review-materials
review-materials: $(OUT)/host/review-materials $(OUT)/win64/review-materials.exe
	python3 -B tests/review_object_life.py
	cd "$(REVIEW_ASSETS)" && "$(abspath $<)" "$(abspath $(ROM))"
	cd "$(REVIEW_ASSETS)" && $(WINE) "$(abspath $(OUT)/win64/review-materials.exe)" "Z:$(abspath $(ROM))"
review-tests: review-materials
$(eval $(call review_trace,providers))
.PHONY: review-providers
review-providers: $(OUT)/host/review-providers $(OUT)/win64/review-providers.exe
	cd "$(REVIEW_ASSETS)" && "$(abspath $<)" "$(abspath $(ROM))"
	cd "$(REVIEW_ASSETS)" && $(WINE) "$(abspath $(OUT)/win64/review-providers.exe)" "Z:$(abspath $(ROM))"
review-tests: review-providers
$(eval $(call review_trace,widget))
.PHONY: review-widget
review-widget: $(OUT)/host/review-widget $(OUT)/win64/review-widget.exe
	cd "$(REVIEW_ASSETS)" && "$(abspath $<)" "$(abspath $(ROM))"
	cd "$(REVIEW_ASSETS)" && $(WINE) "$(abspath $(OUT)/win64/review-widget.exe)" "Z:$(abspath $(ROM))"
review-tests: review-widget
$(eval $(call review_trace,submit))
.PHONY: review-submit
review-submit: $(OUT)/host/review-submit $(OUT)/win64/review-submit.exe
	cd "$(REVIEW_ASSETS)" && "$(abspath $<)" "$(abspath $(ROM))"
	cd "$(REVIEW_ASSETS)" && $(WINE) "$(abspath $(OUT)/win64/review-submit.exe)" "Z:$(abspath $(ROM))"
review-tests: review-submit
$(eval $(call review_trace,blank))
.PHONY: review-blank
review-blank: $(OUT)/host/review-blank $(OUT)/win64/review-blank.exe
	cd "$(REVIEW_ASSETS)" && "$(abspath $<)" "$(abspath $(ROM))"
	cd "$(REVIEW_ASSETS)" && $(WINE) "$(abspath $(OUT)/win64/review-blank.exe)" "Z:$(abspath $(ROM))"
review-tests: review-blank
$(eval $(call review_trace,store_owners))
.PHONY: review-store-owners
review-store-owners: $(OUT)/host/review-store_owners $(OUT)/win64/review-store_owners.exe
	test -f "$(STORE_IMAGE)" && test -f "$(STORE_ORACLE)"
	cd "$(REVIEW_ASSETS)" && "$(abspath $<)" "$(abspath $(ROM))" "$(abspath $(STORE_IMAGE))" "$(abspath $(STORE_ORACLE))"
	cd "$(REVIEW_ASSETS)" && $(WINE) "$(abspath $(OUT)/win64/review-store_owners.exe)" "Z:$(abspath $(ROM))" "Z:$(abspath $(STORE_IMAGE))" "Z:$(abspath $(STORE_ORACLE))"
$(eval $(call review_trace,gx))
$(OUT)/host/review-gx $(OUT)/win64/review-gx.exe: .EXTRA_PREREQS := tests/review_gx_camera.inc
.PHONY: review-gx
review-gx: $(OUT)/host/review-gx $(OUT)/win64/review-gx.exe
	cd "$(REVIEW_ASSETS)" && "$(abspath $<)" "$(abspath $(ROM))"
	cd "$(REVIEW_ASSETS)" && $(WINE) "$(abspath $(OUT)/win64/review-gx.exe)" "Z:$(abspath $(ROM))"
review-tests: review-gx
$(eval $(call review_trace,lessons))
.PHONY: review-lessons
review-lessons: $(OUT)/host/review-lessons $(OUT)/win64/review-lessons.exe
	cd "$(REVIEW_ASSETS)" && "$(abspath $<)" "$(abspath $(ROM))" >"$(abspath $<.trace)"
	cd "$(REVIEW_ASSETS)" && $(WINE) "$(abspath $(OUT)/win64/review-lessons.exe)" "Z:$(abspath $(ROM))" >"$(abspath $(OUT)/win64/review-lessons.trace)"
	python3 -B tests/review_lessons.py "$(ROM)" $<.trace $(OUT)/win64/review-lessons.trace
review-tests: review-lessons
$(eval $(call review_trace,file_ranges))
.PHONY: review-file_ranges
review-file_ranges: $(OUT)/host/review-file_ranges $(OUT)/win64/review-file_ranges.exe
	python3 -B tests/review_file_ranges.py "$(ROM)" >$<.names
	cd "$(REVIEW_ASSETS)" && "$(abspath $<)" "$(abspath $(ROM))" <"$(abspath $<.names)" >"$(abspath $<.trace)"
	cd "$(REVIEW_ASSETS)" && $(WINE) "$(abspath $(OUT)/win64/review-file_ranges.exe)" "Z:$(abspath $(ROM))" <"$(abspath $<.names)" >"$(abspath $(OUT)/win64/review-file_ranges.trace)"
review-tests: review-file_ranges
$(eval $(call review_trace,card_rows))
.PHONY: review-card_rows
review-card_rows: $(OUT)/host/review-card_rows $(OUT)/win64/review-card_rows.exe
	python3 -B tests/review_card_rows.py "$(ROM)" "$<.fixture"
	cd "$(REVIEW_ASSETS)" && "$(abspath $<)" "$(abspath $(ROM))" "$(abspath $<.fixture)"
	cd "$(REVIEW_ASSETS)" && $(WINE) "$(abspath $(OUT)/win64/review-card_rows.exe)" "Z:$(abspath $(ROM))" "Z:$(abspath $<.fixture)"
review-tests: review-card_rows
$(eval $(call review_trace,related))
.PHONY: review-related
review-related: $(OUT)/host/review-related $(OUT)/win64/review-related.exe
	cd "$(REVIEW_ASSETS)" && "$(abspath $<)" "$(abspath $(ROM))" >"$(abspath $<.trace)"
	cd "$(REVIEW_ASSETS)" && $(WINE) "$(abspath $(OUT)/win64/review-related.exe)" "Z:$(abspath $(ROM))" >"$(abspath $(OUT)/win64/review-related.trace)"
	python3 -B tests/review_related.py "$(ROM)" $<.trace $(OUT)/win64/review-related.trace
review-tests: review-related
$(eval $(call review_trace,lcd))
.PHONY: review-lcd
review-lcd: $(OUT)/host/review-lcd $(OUT)/win64/review-lcd.exe
	cd "$(REVIEW_ASSETS)" && "$(abspath $<)" "$(abspath $(ROM))"
	cd "$(REVIEW_ASSETS)" && $(WINE) "$(abspath $(OUT)/win64/review-lcd.exe)" "Z:$(abspath $(ROM))"
review-tests: review-lcd
$(eval $(call review_trace,backgrounds))
.PHONY: review-backgrounds
review-backgrounds: $(OUT)/host/review-backgrounds $(OUT)/win64/review-backgrounds.exe
	python3 -B tests/review_backgrounds.py "$(ROM)" >$<.names
	cd "$(REVIEW_ASSETS)" && "$(abspath $<)" "$(abspath $(ROM))" <"$(abspath $<.names)" >"$(abspath $<.trace)"
	cd "$(REVIEW_ASSETS)" && $(WINE) "$(abspath $(OUT)/win64/review-backgrounds.exe)" "Z:$(abspath $(ROM))" <"$(abspath $<.names)" >"$(abspath $(OUT)/win64/review-backgrounds.trace)"
review-tests: review-backgrounds

$(eval $(call review_trace,member_views))
$(OUT)/host/review-member_views $(OUT)/win64/review-member_views.exe: .EXTRA_PREREQS := tests/review_requests.inc pc/links/move.c $(addprefix ../src/overlay002/func_ov002_021de,5d4.c 940.c a48.c)
.PHONY: review-member_views
review-member_views: $(OUT)/host/review-member_views $(OUT)/win64/review-member_views.exe
	python3 -B tests/review_member_views.py
	python3 -B tests/review_duel_members.py
	$<
	$(WINE) $(OUT)/win64/review-member_views.exe
review-tests: review-member_views
$(eval $(call review_trace,editor_glyphs))
.PHONY: review-editor_glyphs
review-editor_glyphs: $(OUT)/host/review-editor_glyphs $(OUT)/win64/review-editor_glyphs.exe
	cd "$(REVIEW_ASSETS)" && "$(abspath $<)" "$(abspath $(ROM))"
	cd "$(REVIEW_ASSETS)" && $(WINE) "$(abspath $(OUT)/win64/review-editor_glyphs.exe)" "Z:$(abspath $(ROM))"
review-tests: review-editor_glyphs

voice_refs := $(addprefix ../src/main/,Sound_GetStatus.c Sound_GetCurrentMusic.c Sound_SetPitch.c)
$(OUT)/host/review-voices: tests/review_voices.c $(voice_refs) $(OUT)/host/libgxpc.a
	$(CC) $(CPPFLAGS) $(CFLAGS) $< $(filter %.a,$^) -lm -o $@
$(OUT)/win64/review-voices.exe: tests/review_voices.c $(voice_refs) $(OUT)/win64/libgxpc.a
	$(WINCC) $(CPPFLAGS) $(CFLAGS) $< $(filter %.a,$^) -lm -o $@
.PHONY: review-voices
review-voices: $(OUT)/host/review-voices $(OUT)/win64/review-voices.exe
	$<
	$(WINE) $(OUT)/win64/review-voices.exe
review-tests: review-voices

$(eval $(call review_trace,map_rows))
.PHONY: review-map_rows
review-map_rows: $(OUT)/host/review-map_rows $(OUT)/win64/review-map_rows.exe
	python3 -B tests/review_map_rows.py "$(ROM)" >$<.rows
	cd "$(REVIEW_ASSETS)" && "$(abspath $<)" "$(abspath $(ROM))" "$(abspath $<.rows)"
	cd "$(REVIEW_ASSETS)" && $(WINE) "$(abspath $(OUT)/win64/review-map_rows.exe)" "Z:$(abspath $(ROM))" "Z:$(abspath $<.rows)"
review-tests: review-map_rows

$(eval $(call review_trace,rotations))
$(OUT)/host/review-rotations $(OUT)/win64/review-rotations.exe: .EXTRA_PREREQS := ../src/overlay000/Ov000_InitCamera.c
.PHONY: review-rotations
review-rotations: $(OUT)/host/review-rotations $(OUT)/win64/review-rotations.exe
	cd "$(REVIEW_ASSETS)" && "$(abspath $<)" "$(abspath $(ROM))"
	cd "$(REVIEW_ASSETS)" && $(WINE) "$(abspath $(OUT)/win64/review-rotations.exe)" "Z:$(abspath $(ROM))"
review-tests: review-rotations
$(eval $(call review_trace,bonus))
$(OUT)/host/review-bonus $(OUT)/win64/review-bonus.exe: .EXTRA_PREREQS := ../src/overlay002/func_ov002_022b03f4.c ../src/overlay002/func_ov002_022b0444.c ../src/overlay002/func_ov002_022b18a0.c
.PHONY: review-bonus
review-bonus: $(OUT)/host/review-bonus $(OUT)/win64/review-bonus.exe
	cd "$(REVIEW_ASSETS)" && "$(abspath $<)" "$(abspath $(ROM))"
	cd "$(REVIEW_ASSETS)" && $(WINE) "$(abspath $(OUT)/win64/review-bonus.exe)" "Z:$(abspath $(ROM))"
review-tests: review-bonus

# Legacy EUR switches fall through from rewind to seek to stop.
$(eval $(call review_trace,modes))
$(OUT)/host/review-modes: private CC = $(REFCC)
$(OUT)/host/review-modes $(OUT)/win64/review-modes.exe: .EXTRA_PREREQS := $(addprefix ../src/main/func_0200f,044.c 13c.c 2ac.c 4b4.c 684.c)
.PHONY: review-modes
review-modes: $(OUT)/host/review-modes $(OUT)/win64/review-modes.exe
	$<
	$(WINE) $(OUT)/win64/review-modes.exe
review-tests: review-modes
$(eval $(call review_trace,panels))
.PHONY: review-panels
review-panels: $(OUT)/host/review-panels $(OUT)/win64/review-panels.exe
	cd "$(REVIEW_ASSETS)" && "$(abspath $<)" "$(abspath $(ROM))"
	cd "$(REVIEW_ASSETS)" && $(WINE) "$(abspath $(OUT)/win64/review-panels.exe)" "Z:$(abspath $(ROM))"
review-tests: review-panels

$(eval $(call review_trace,counters))
$(OUT)/host/review-counters $(OUT)/win64/review-counters.exe: .EXTRA_PREREQS := ../src/main/Card_HasSameName.c
.PHONY: review-counters
review-counters: $(OUT)/host/review-counters $(OUT)/win64/review-counters.exe
	$<
	$(WINE) $(OUT)/win64/review-counters.exe
review-tests: review-counters
$(eval $(call review_trace,over))
.PHONY: review-over
review-over: $(OUT)/host/review-over $(OUT)/win64/review-over.exe
	cd "$(REVIEW_ASSETS)" && "$(abspath $<)" "$(abspath $(ROM))"
	cd "$(REVIEW_ASSETS)" && $(WINE) "$(abspath $(OUT)/win64/review-over.exe)" "Z:$(abspath $(ROM))"
review-tests: review-over

$(eval $(call review_trace,bounds))
$(OUT)/host/review-bounds $(OUT)/win64/review-bounds.exe: .EXTRA_PREREQS := ../src/overlay002/func_ov002_021ba834.c ../src/overlay002/func_ov002_021b1d48.c tests/review_deal.inc ../src/overlay002/func_ov002_021ae89c.c
.PHONY: review-bounds
review-bounds: $(OUT)/host/review-bounds $(OUT)/win64/review-bounds.exe
	$<
	$(WINE) $(OUT)/win64/review-bounds.exe
review-tests: review-bounds

$(OUT)/host/review-pair.o: tests/review_position_pair.cpp $(OV)/func_ov002_022b8430.cpp
	$(CXX) -O2 -Wall -Wextra -Werror -fno-strict-aliasing -std=c++11 -c $< -o $@
$(OUT)/win64/review-pair.o: tests/review_position_pair.cpp $(OV)/func_ov002_022b8430.cpp
	$(WINCC) -x c++ -O2 -Wall -Wextra -Werror -fno-strict-aliasing -std=c++11 -c $< -o $@
$(eval $(call review_trace,positions))
$(OUT)/host/review-positions: $(OUT)/host/review-pair.o
$(OUT)/win64/review-positions.exe: $(OUT)/win64/review-pair.o
$(OUT)/host/review-positions $(OUT)/win64/review-positions.exe: .EXTRA_PREREQS := $(OV)/func_ov002_022b867c.c
.PHONY: review-positions
review-positions: $(OUT)/host/review-positions $(OUT)/win64/review-positions.exe
	python3 -B -c 'from overlay_data import overlay,Path; import sys; b,d=overlay(Path(sys.argv[1]).read_bytes(),2); i=0x022ccc5c-b; assert i+66==0x022ccbdc+194-b; Path(sys.argv[2]).write_bytes(d[i:i+96])' "$(ROM)" "$(OUT)/positions.bin"
	cd "$(REVIEW_ASSETS)" && "$(abspath $<)" "$(abspath $(OUT)/positions.bin)"
	cd "$(REVIEW_ASSETS)" && $(WINE) "$(abspath $(OUT)/win64/review-positions.exe)" "Z:$(abspath $(OUT)/positions.bin)"
review-tests: review-positions
$(eval $(call review_trace,hud))
$(OUT)/host/review-hud $(OUT)/win64/review-hud.exe: .EXTRA_PREREQS := tests/review_hud_eur.inc tests/review_hud_steps.inc
.PHONY: review-hud
review-hud: $(OUT)/host/review-hud $(OUT)/win64/review-hud.exe
	python3 -B tests/review_hud_sources.py
	python3 -B tests/review_hud_images.py "$(ROM)" "$(OUT)/hud-images.bin"
	cd "$(REVIEW_ASSETS)" && "$(abspath $<)" "$(abspath $(ROM))" "$(abspath $(OUT)/hud-images.bin)"
	cd "$(REVIEW_ASSETS)" && $(WINE) "$(abspath $(OUT)/win64/review-hud.exe)" "Z:$(abspath $(ROM))" "Z:$(abspath $(OUT)/hud-images.bin)"
review-tests: review-hud
$(eval $(call review_trace,grid))
.PHONY: review-grid
review-grid: $(OUT)/host/review-grid $(OUT)/win64/review-grid.exe
	python3 -B tests/review_grid_sources.py
	cd "$(REVIEW_ASSETS)" && "$(abspath $<)" "$(abspath $(ROM))"
	cd "$(REVIEW_ASSETS)" && $(WINE) "$(abspath $(OUT)/win64/review-grid.exe)" "Z:$(abspath $(ROM))"
$(OUT)/host/review-grid $(OUT)/win64/review-grid.exe: .EXTRA_PREREQS := tests/review_grid_routes.inc tests/review_grid_nodes.inc tests/review_sort_eur.inc
review-tests: review-grid
$(foreach name,tile_rows icon_rows,$(eval $(call review_trace,$(name))))
.PHONY: review-tile-rows
review-tile-rows: $(OUT)/host/review-tile_rows $(OUT)/win64/review-tile_rows.exe $(OUT)/host/review-icon_rows $(OUT)/win64/review-icon_rows.exe
	python3 -B tests/review_tile_sources.py
	cd "$(REVIEW_ASSETS)" && "$(abspath $(OUT)/host/review-tile_rows)" "$(abspath $(ROM))"
	cd "$(REVIEW_ASSETS)" && $(WINE) "$(abspath $(OUT)/win64/review-tile_rows.exe)" "Z:$(abspath $(ROM))"
	cd "$(REVIEW_ASSETS)" && "$(abspath $(OUT)/host/review-icon_rows)" "$(abspath $(ROM))"
	cd "$(REVIEW_ASSETS)" && $(WINE) "$(abspath $(OUT)/win64/review-icon_rows.exe)" "Z:$(abspath $(ROM))"
review-tests: review-tile-rows
$(OUT)/host/review-tile_rows $(OUT)/win64/review-tile_rows.exe: .EXTRA_PREREQS := tests/review_tile_dialog.inc
$(OUT)/host/review-mail_rows: tests/review_mail_rows.c $(OUT)/host/libgxpc.a
	$(CC) -iquote ../include $(CPPFLAGS) $(CFLAGS) $^ -lm -o $@
$(OUT)/win64/review-mail_rows.exe: tests/review_mail_rows.c $(OUT)/win64/libgxpc.a
	$(WINCC) -iquote ../include $(CPPFLAGS) $(CFLAGS) $^ -lm -o $@
.PHONY: review-mail-rows
review-mail-rows: $(OUT)/host/review-mail_rows $(OUT)/win64/review-mail_rows.exe
	python3 -B tests/review_mail_rows.py "$(ROM)" "$(OUT)/mail-rows.bin"
	cd "$(REVIEW_ASSETS)" && "$(abspath $<)" "$(abspath $(ROM))" "$(abspath $(OUT)/mail-rows.bin)"
	cd "$(REVIEW_ASSETS)" && $(WINE) "$(abspath $(OUT)/win64/review-mail_rows.exe)" "Z:$(abspath $(ROM))" "Z:$(abspath $(OUT)/mail-rows.bin)"
review-tests: review-mail-rows
$(OUT)/host/review-portraits: tests/review_portraits.c $(OUT)/host/libgxpc.a
	$(CC) -iquote ../include $(CPPFLAGS) $(CFLAGS) $^ -lm -o $@
$(OUT)/win64/review-portraits.exe: tests/review_portraits.c $(OUT)/win64/libgxpc.a
	$(WINCC) -iquote ../include $(CPPFLAGS) $(CFLAGS) $^ -lm -o $@
.PHONY: review-portraits
review-portraits: $(OUT)/host/review-portraits $(OUT)/win64/review-portraits.exe
	python3 -B tests/review_portraits.py "$(ROM)" "$(OUT)/portraits.bin"
	cd "$(REVIEW_ASSETS)" && "$(abspath $<)" "$(abspath $(ROM))" "$(abspath $(OUT)/portraits.bin)"
	cd "$(REVIEW_ASSETS)" && $(WINE) "$(abspath $(OUT)/win64/review-portraits.exe)" "Z:$(abspath $(ROM))" "Z:$(abspath $(OUT)/portraits.bin)"
review-tests: review-portraits
$(OUT)/host/tree-test $(OUT)/win64/tree-test.exe: .EXTRA_PREREQS := tests/review_list_cells.inc
$(eval $(call review_trace,mail_scene))
.PHONY: review-mail-scene
review-mail-scene: $(OUT)/host/review-mail_scene $(OUT)/win64/review-mail_scene.exe
	python3 -B tests/review_mail_contract.py "$(ROM)" "$(OUT)/mail-parts.bin"
	cd "$(REVIEW_ASSETS)" && "$(abspath $<)" "$(abspath $(ROM))" "$(abspath $(OUT)/mail-parts.bin)"
	cd "$(REVIEW_ASSETS)" && $(WINE) "$(abspath $(OUT)/win64/review-mail_scene.exe)" "Z:$(abspath $(ROM))" "Z:$(abspath $(OUT)/mail-parts.bin)"
review-tests: review-mail-scene
$(eval $(call review_trace,lesson_scene))
$(OUT)/host/review-lesson_scene $(OUT)/win64/review-lesson_scene.exe: private CPPFLAGS += -iquote pc/academy/lessons -iquote pc/list -include game/ov005_local.h -include pc/display_regs.h
.PHONY: review-lesson-scene
review-lesson-scene: $(OUT)/host/review-lesson_scene $(OUT)/win64/review-lesson_scene.exe
	python3 -B tests/review_lesson_owners.py "$(ROM)"
	python3 -B tests/review_lesson_updates.py "$(ROM)"
	cd "$(REVIEW_ASSETS)" && "$(abspath $<)" "$(abspath $(ROM))"
	cd "$(REVIEW_ASSETS)" && $(WINE) "$(abspath $(OUT)/win64/review-lesson_scene.exe)" "Z:$(abspath $(ROM))"
review-tests: review-lesson-scene
$(eval $(call review_trace,card_images))
.PHONY: review-card-images
review-card-images: $(OUT)/host/review-card_images $(OUT)/win64/review-card_images.exe
	python3 -B tests/review_card_images.py "$(ROM)" "$(OUT)/card-images.bin"
	cd "$(REVIEW_ASSETS)" && "$(abspath $<)" "$(abspath $(ROM))" "$(abspath $(OUT)/card-images.bin)"
	cd "$(REVIEW_ASSETS)" && $(WINE) "$(abspath $(OUT)/win64/review-card_images.exe)" "Z:$(abspath $(ROM))" "Z:$(abspath $(OUT)/card-images.bin)"
review-tests: review-card-images

NODE_TEST_SRC := tests/review_nodes.c tests/review_node_eur.c
$(OUT)/host/review-nodes: $(NODE_TEST_SRC) $(OUT)/host/libgxpc.a
	$(CC) $(CPPFLAGS) $(CFLAGS) $^ -lm -o $@
$(OUT)/win64/review-nodes.exe: $(NODE_TEST_SRC) $(OUT)/win64/libgxpc.a
	$(WINCC) $(CPPFLAGS) $(CFLAGS) $^ -lm -o $@
$(OUT)/host/review-nodes $(OUT)/win64/review-nodes.exe: .EXTRA_PREREQS := ../src/main/func_0200c874.c ../src/main/func_0200bd90.c
.PHONY: review-nodes
review-nodes: $(OUT)/host/review-nodes $(OUT)/win64/review-nodes.exe
	$<
	$(WINE) $(OUT)/win64/review-nodes.exe
review-tests: review-nodes

pick_sources := tests/review_pick.c tests/review_pick_ref.c
pick_inputs := $(OV)/Ov002_StartSlotSelection.c $(OV)/func_ov002_022593a8.c $(OV)/func_ov002_02259774.c $(OV)/ov002_core.h
$(OUT)/host/review-pick: $(pick_sources) $(OUT)/host/libgxpc.a $(pick_inputs)
	$(CC) $(CPPFLAGS) $(CFLAGS) $(pick_sources) $(OUT)/host/libgxpc.a -lm -o $@
$(OUT)/win64/review-pick.exe: $(pick_sources) $(OUT)/win64/libgxpc.a $(pick_inputs)
	$(WINCC) $(CPPFLAGS) $(CFLAGS) $(pick_sources) $(OUT)/win64/libgxpc.a -lm -o $@
.PHONY: review-pick
review-pick: $(OUT)/host/review-pick $(OUT)/win64/review-pick.exe
	$<
	$(WINE) $(OUT)/win64/review-pick.exe
review-tests: review-pick

.PHONY: visual-units
visual-units: $(OUT)/host/visual-units $(OUT)/win64/visual-units.exe
$(OUT)/host/visual-units: tests/visual_units.c $(OUT)/host/libgxpc.a tests/texels.inc tests/raster_grid.inc
	$(CC) $(CPPFLAGS) $(CFLAGS) $< $(word 2,$^) -lm -o $@
$(OUT)/win64/visual-units.exe: tests/visual_units.c $(OUT)/win64/libgxpc.a tests/texels.inc tests/raster_grid.inc
	$(WINCC) $(CPPFLAGS) $(CFLAGS) $< $(word 2,$^) -lm -o $@
