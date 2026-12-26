include pc.mk
STORY_REF ?= build/eur-pixels-223
$(OUT)/host/story-test: $(OUT)/host/story_check.o $(OUT)/host/libgxpc.a
	$(CC) $(LDFLAGS) $^ -lm -o $@
$(OUT)/win64/story-test.exe: $(OUT)/win64/story_check.o $(OUT)/win64/libgxpc.a
	$(WINCC) $(LDFLAGS) $^ -lm -o $@
-include $(OUT)/host/story_check.d $(OUT)/win64/story_check.d
.PHONY: story-test
story-test: $(OUT)/host/story-test $(OUT)/win64/story-test.exe
	cd build && "$(abspath $<)" "$(abspath $(ROM))" "$(abspath $(STORY_REF))/before-command.bin" >story-host.log
	cd build && $(WINE) "$(abspath $(OUT))/win64/story-test.exe" "Z:$(abspath $(ROM))" "Z:$(abspath $(STORY_REF))/before-command.bin" >story-wine.log
	python3 -B tests/story_check.py "$(STORY_REF)" "$(ROM)" build/story-host.log build/story-wine.log
