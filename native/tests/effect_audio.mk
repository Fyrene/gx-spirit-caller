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

.PHONY: audio-synthetic
audio-synthetic: $(OUT)/host/audio-synthetic $(OUT)/win64/audio-synthetic.exe
	$(OUT)/host/audio-synthetic
	$(WINE) $(OUT)/win64/audio-synthetic.exe
$(OUT)/host/audio-synthetic: tests/audio_synthetic.c $(OUT)/host/libgxpc.a
	$(CC) $(CPPFLAGS) $(CFLAGS) $^ -lm -o $@
$(OUT)/win64/audio-synthetic.exe: tests/audio_synthetic.c $(OUT)/win64/libgxpc.a
	$(WINCC) $(CPPFLAGS) $(CFLAGS) $^ -lm -o $@
$(OUT)/host/effect-device: tests/audio_device_linux.c pc/effect_output_linux.c $(OUT)/host/libgxpc.a
	$(CC) $(CPPFLAGS) $(CFLAGS) $^ -lm -ldl -o $@

DSP_SOURCES := tests/audio_dsp.c ../src/main/Snd_ApplyStereoDifference.legacy_sp3.c ../src/main/Snd_ApplyDelayedCrossfeed.legacy_sp3.c
.PHONY: audio-dsp
audio-dsp: $(OUT)/host/audio-dsp $(OUT)/win64/audio-dsp.exe
	$(OUT)/host/audio-dsp
	$(WINE) $(OUT)/win64/audio-dsp.exe
$(OUT)/host/audio-dsp: $(DSP_SOURCES) $(OUT)/host/libgxpc.a
	$(CC) $(CPPFLAGS) $(CFLAGS) $< $(filter %.a,$^) -lm -o $@
$(OUT)/win64/audio-dsp.exe: $(DSP_SOURCES) $(OUT)/win64/libgxpc.a
	$(WINCC) $(CPPFLAGS) $(CFLAGS) $< $(filter %.a,$^) -lm -o $@

CONTROL_SOURCES := tests/audio_controls.c ../src/main/NNSi_SndPlayerMain.legacy_sp3.c \
    ../src/main/NNS_SndPlayerMoveVolume.legacy_sp3.c ../src/main/Snd_SetHandleTrackVolume.legacy_sp3.c
.PHONY: audio-controls
audio-controls: $(OUT)/host/audio-controls $(OUT)/win64/audio-controls.exe
	$(OUT)/host/audio-controls
	$(WINE) $(OUT)/win64/audio-controls.exe
$(OUT)/host/audio-controls: $(CONTROL_SOURCES) $(OUT)/host/libgxpc.a
	$(CC) $(CPPFLAGS) $(CFLAGS) $^ -lm -o $@
$(OUT)/win64/audio-controls.exe: $(CONTROL_SOURCES) $(OUT)/win64/libgxpc.a
	$(WINCC) $(CPPFLAGS) $(CFLAGS) $^ -lm -o $@
