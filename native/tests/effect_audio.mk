include pc.mk
.PHONY: effect-audio
effect-audio: $(OUT)/host/effect-audio $(OUT)/win64/effect-audio.exe
	cd build && "$(abspath $(OUT)/host/effect-audio)" "$(abspath $(ROM))"
	cd build && $(WINE) "$(abspath $(OUT)/win64/effect-audio.exe)" "Z:$(abspath $(ROM))"
$(OUT)/host/effect-audio: tests/effect_audio_test.c $(OUT)/host/libgxpc.a
	$(CC) $(CPPFLAGS) $(CFLAGS) $^ -lm -o $@
$(OUT)/win64/effect-audio.exe: tests/effect_audio_test.c $(OUT)/win64/libgxpc.a
	$(WINCC) $(CPPFLAGS) $(CFLAGS) $^ -lm -o $@

.PHONY: effect-device
effect-device: $(OUT)/win64/effect-device.exe
	$(WINE) "$<"
$(OUT)/win64/effect-device.exe: tests/effect_output_test.c $(OUT)/win64/effect_output.o $(OUT)/win64/libgxpc.a
	$(WINCC) $(CPPFLAGS) $(CFLAGS) $^ -lm -lwinmm -o $@
