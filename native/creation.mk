# Keep the guided prototype's shortened structures out of the overlay builds.
build/creation/game/ov014_core.h: ../include/game/ov014_core.h creation.mk
	mkdir -p build/creation/game
	sed 's/gOv014_PathFaceNclr\[12\]/gOv014_PathFaceNclr[]/;s|#include "scene2d.h"|#include "host2d.h"\n#include "card.h"\n#include "nitro/os_format.h"\n#include "nitro/g2.h"\n#define LOOKS_TITLE_SHIFT HOST_TITLE_SHIFT\n#define LOOKS_FACE_SHIFT HOST_FACE_SHIFT\n#define LOOKS_CLOTHES_SHIFT HOST_CLOTHES_SHIFT\n#define LOOKS_DISK_SHIFT HOST_DISK_SHIFT|' $< >$@
.PHONY: creation-audit
creation-audit: build/creation/game/ov014_core.h build/scene2d.h build/shared.h
	python3 -B duel_audit.py --zig "$(ZIG)" --include build/creation --root ../src/overlay005 --out build/check005
	python3 -B duel_audit.py --zig "$(ZIG)" --include build/creation --root ../src/overlay014 --out build/check014

KB_ROOT = ../src/overlay005
KB_UNITS = ov005_021ad018.c ov005_021ad030.c func_ov005_021ad060.c func_ov005_021ad20c.c func_ov005_021acb50.c
KB_INPUT = $(addprefix func_ov005_021,ae5a4.c aeefc.c ad35c.c b1000.c b103c.c b1388.c afba0.c b0b30.c)
KB_EDIT = $(addprefix build/keyboard/,$(KB_INPUT)) $(addprefix build/keyboard/func_ov005_021a,ef74.c f8ec.c df3c.c)
KB_GEN = $(addprefix build/keyboard/,$(KB_UNITS))
$(KB_GEN) $(KB_EDIT) &: keyboard_build.py $(addprefix $(KB_ROOT)/,func_ov005_021aef74.c func_ov005_021af8ec.c func_ov005_021adf3c.c) $(addprefix $(KB_ROOT)/,$(KB_UNITS) $(KB_INPUT))
	python3 -B keyboard_build.py
.PHONY: keyboard-abi
keyboard-abi: $(KB_GEN) $(KB_EDIT) build/scene2d.h build/shared.h
	python3 -B duel_audit.py --include $(KB_ROOT) --root build/keyboard --zig "$(ZIG)" --out build/keyboard-report --support keyboard_refs.c $(KB_ROOT)/data_ov005_021b1e4c.c

CREATION_SRC = keyboard_refs.c $(KB_ROOT)/data_ov005_021b1e4c.c $(wordlist 1,2,$(KB_GEN)) scene_state.c tests/creation.c video_memory.c $(addprefix ../src/overlay014/Ov014_,GetLooks.c PulseColours.c CloseDialog.c)
CREATION_DEPS = keyboard_refs.h $(CREATION_SRC) build/creation/game/ov014_core.h build/scene2d.h build/shared.h host2d.h nitro/gx.h nitro/g2.h creation.mk
build/creation-units: $(CREATION_DEPS)
	$(CC) -Ibuild/creation $(FLAGS) -fPIE -pie $(CREATION_SRC) -o $@
build/creation-units.exe: $(CREATION_DEPS)
	$(ZIG) cc -target x86_64-windows-gnu -Wl,--image-base,0x140000000 -Ibuild/creation $(FLAGS) $(CREATION_SRC) -o $@
.PHONY: creation-units creation-units-wine
creation-units: build/creation-units
	./$<
creation-units-wine: build/creation-units.exe
	wine $<

KB_ORIGINAL = $(addprefix $(KB_ROOT)/func_ov005_021,af090.c af2dc.c af704.c af750.c af874.c afac8.c b0658.c)
KB_ORIGINAL += $(addprefix $(KB_ROOT)/,data_ov005_021b158c.c data_ov005_021b15b4.c data_ov005_021b1618.c data/data_ov005_021b1c8c.c gOv005_ScrollBar.c Ov005_ClearScrollBar.c Ov005_GetScrollThumbPosition.c)
KB_ORIGINAL += $(addprefix $(KB_ROOT)/,func_ov005_021b018c.c func_ov005_021ad284.c Ov005_UpdateScrollBar.c data_ov005_021b1568.c data_ov005_021b1a44.c data_ov005_021b1aa8.c data/data_ov005_021b1c90.c data/data_ov005_021b1c94.c data/data_ov005_021b1c98.c data/data_ov005_021b1c9c.c)
KB_TEST = $(word 5,$(KB_GEN)) ../src/main/data_020b4728.c $(addprefix $(KB_ROOT)/,func_ov005_021aee84.c func_ov005_021b0a10.c func_ov005_021acfb0.c func_ov005_021acf34.c func_ov005_021acf78.c data/data_ov005_021b17e8.c data_ov005_021b1e4c.c) $(word 3,$(KB_GEN)) ../libs/nitro/func_0201e7e0.legacy.c $(addprefix ../src/main/func_020,01d84.c 34784.c) $(KB_ROOT)/data/data_ov005_021b1be0.c tests/keyboard.c keyboard_resources.c keyboard_refs.c $(KB_EDIT) $(word 1,$(KB_GEN)) $(word 4,$(KB_GEN)) $(KB_ORIGINAL) ../src/main/func_020aaddc.c
