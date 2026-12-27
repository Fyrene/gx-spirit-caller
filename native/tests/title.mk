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
$(OUT)/host/title-run: tests/title_run.c tests/shop_trace.c tests/mail_trace.c tests/closet_trace.c tests/deck_trace.c tests/password_trace.c $(OUT)/host/libgxpc.a
	$(CC) $(CPPFLAGS) $(CFLAGS) $^ -lm -o $@
$(OUT)/win64/title-run.exe: tests/title_run.c tests/shop_trace.c tests/mail_trace.c tests/closet_trace.c tests/deck_trace.c tests/password_trace.c $(OUT)/win64/libgxpc.a
	$(WINCC) $(CPPFLAGS) $(CFLAGS) $^ -lm -o $@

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
	$(CC) $(CPPFLAGS) $(CFLAGS) -iquote pc/credits -include pc/list/game/ov005_local.h -include pc/display_regs.h $^ -lm -o $@
$(OUT)/win64/credits-test.exe: tests/credits.c $(OUT)/win64/libgxpc.a
	$(WINCC) $(CPPFLAGS) $(CFLAGS) -iquote pc/credits -include pc/list/game/ov005_local.h -include pc/display_regs.h $^ -lm -o $@

$(OUT)/host/tune-test: tests/tune.c $(OUT)/host/libgxpc.a
	$(CC) $(CPPFLAGS) $(CFLAGS) -iquote pc/deck -include pc/deck/game/ov006_core.h -include pc/display_regs.h $^ -lm -o $@
$(OUT)/win64/tune-test.exe: tests/tune.c $(OUT)/win64/libgxpc.a
	$(WINCC) $(CPPFLAGS) $(CFLAGS) -iquote pc/deck -include pc/deck/game/ov006_core.h -include pc/display_regs.h $^ -lm -o $@

$(OUT)/host/over-test: tests/over.c $(OUT)/host/libgxpc.a
	$(CC) $(CPPFLAGS) $(CFLAGS) -iquote pc/over -include pc/list/game/ov005_local.h -include pc/display_regs.h $^ -lm -o $@
$(OUT)/win64/over-test.exe: tests/over.c $(OUT)/win64/libgxpc.a
	$(WINCC) $(CPPFLAGS) $(CFLAGS) -iquote pc/over -include pc/list/game/ov005_local.h -include pc/display_regs.h $^ -lm -o $@
