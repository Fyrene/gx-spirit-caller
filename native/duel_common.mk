# Shared by the native subsystem test, the overlay audit and the guided binary.
CARD_FORWARD = e258 b950 b980 e270 e310 e328 e340 eab0 b8f0 b920 de9c e2f8 e2c8
CARD_GEN = $(addprefix build/card_,$(addsuffix .c,$(CARD_FORWARD)))
$(CARD_GEN) &: card_build.py $(addprefix ../src/main/func_0202,$(addsuffix .c,$(CARD_FORWARD)))
	mkdir -p build
	python3 -B card_build.py
CARD_TABLES = card_context.c $(filter-out build/card_eab0.c build/card_e258.c,$(CARD_GEN)) ../src/main/func_0202df78.c $(addprefix ../src/main/func_0202,b31c.c b0e0.c b878.c b890.c b8a8.c b8c0.c b8d8.c e234.c)
build/duel_storage.S: duel_storage.py $(wildcard ../src/overlay002/bss/*.s)
	mkdir -p build
	python3 -B duel_storage.py

OV2_CONFIG = ../config/eur/arm9/overlays/ov002
build/duel_records.S build/duel_records.h &: duel_data.py $(addprefix $(OV2_CONFIG)/,delinks.txt relocs.txt symbols.txt)
	mkdir -p build
	python3 -B duel_data.py

build/affine.inc: affine_build.py ../libs/nitro/G2x_SetBGyAffine_.legacy.c
	mkdir -p build
	python3 -B affine_build.py
duel-audit duel-abi: build/affine.inc
DUEL_MAIN = 300bc 3058c 30608 30808 30c7c 215d8 21650 21660 23d44 25880 2bcb0 2e358 2e42c 2e5ac 2e60c 2e6f4 2e79c 2e864 2e8ec 2eac8 2ed04 2ed90 2ee40 2ef08 2ef38 2effc 2f050 2f164 2f1d8 2f218 2f2e4 2f3e8 2f410 2f430 2f46c 2f4cc 2f500 2f59c 2f5cc 2f620 2f9e8 30b84 30ea4 310d8 31208 312a0 31358 31470 3158c 315e8 31684 31764 317c0 317e0 31838
DUEL_MAIN += 21b38 22234 2224c 216b0 216bc 22260 22270
TOUCH = touch.c $(addprefix ../src/main/func_020061,10.c 2c.c 48.c 64.c 7c.c 94.c)
# The original table exports two half-word aliases into each four-byte row.
build/card_limits.S: ../src/main/data/data_020be820.s
	mkdir -p build
	printf '%s\n' '.data' '.balign 4' >$@
	sed -n '/^[[:space:]]*\.global /p;/^data_020be82[02]:/p;/^[[:space:]]*\.byte /p' $< >>$@
	printf '%s\n' '#ifndef _WIN32' '.section .note.GNU-stack,"",@progbits' '#endif' >>$@
OBJ_SHIFT = obj_shift.c $(addprefix ../src/main/func_0201,d5c0.c d5e8.c e928.c)
DUEL_SUPPORT = build/card_e258.c build/resource_blocks.c $(OBJ_SHIFT) build/card_limits.S ../src/main/func_0202b9b0.c ../src/main/data_020b4728.c runtime_abi.c ../src/main/func_02034784.c scene_state.c affine.c matrix22.c ../src/main/IsValue12D3Or147E.c $(TOUCH) save_state.c build/card_eab0.c build/duel_records.S duel_records.c $(addprefix ../src/main/func_020,$(addsuffix .c,$(DUEL_MAIN))) $(CARD_TABLES) build/duel_storage.S video_memory.c oam.c
.PHONY: duel-audit
duel-audit: $(DUEL_SUPPORT) build/duel_records.h build/scene2d.h build/shared.h
	python3 -B duel_audit.py --zig "$(ZIG)" --out build/duel-win64 --support $(DUEL_SUPPORT)

ABI_SRC = $(addprefix build/duel-abi/func_ov002_,021ba1a0.c 021ba1e8.c 021ae400.c 021ae484.c 021ae4a0.c 0229ade0.c 021b0bdc.c)
LOCATOR = build/text-abi/func_ov002_021b9b64.c ../src/overlay002/func_ov002_021b947c.c ../src/overlay002/func_ov002_021c93f0.c
UNIT_SRC = ../src/overlay002/func_ov002_021b0b0c.c ../src/overlay002/func_ov002_021b0b54.c $(LOCATOR) $(filter-out %0229ade0.c,$(ABI_SRC)) ../src/overlay002/func_ov002_021b91c4.c tests/duel_units.c $(DUEL_SUPPORT) $(addprefix ../src/overlay002/func_ov002_,022a16b0.c 022a1890.c 0223b3cc.c 022b84c0.c 021ae7b8.c 021b00e8.c 0229cd5c.c 022b2660.c)
UNIT_DEPS = ../libs/nitro/func_0208e2f4.legacy.c build/affine.inc nitro/fx_mtx.h ../src/main/func_02005f2c.c game/newgame.h build/duel_records.h $(UNIT_SRC) build/scene2d.h build/shared.h card_context.h host2d.h nitro/mi.h nitro/g2.h nitro/gx.h nitro/gx_load.h nnsys/g2d.h duel_common.mk
build/duel-units: $(UNIT_DEPS)
	$(CC) $(FLAGS) -fPIE -pie $(UNIT_SRC) -o $@
build/duel-units.exe: $(UNIT_DEPS)
	$(ZIG) cc -target x86_64-windows-gnu $(FLAGS) -Wl,--image-base,0x140000000 $(UNIT_SRC) -o $@
.PHONY: duel-units duel-units-wine
duel-units: build/duel-units
	cd build && ./duel-units
duel-units-wine: build/duel-units.exe
	cd build && wine ./duel-units.exe

$(ABI_SRC) &: duel_abi_build.py $(wildcard ../src/overlay002/*.c) ../src/overlay002/ov002_core.h
	python3 -B duel_abi_build.py
.PHONY: duel-abi
duel-abi: $(ABI_SRC) $(DUEL_SUPPORT) build/duel_records.h build/scene2d.h build/shared.h
	python3 -B duel_audit.py --root build/duel-abi --zig "$(ZIG)" --out build/duel-abi-report --support $(DUEL_SUPPORT)

.PHONY: duel-closure
duel-closure: duel-audit build/native
	python3 -B duel_audit.py --report-only --closure --zig "$(ZIG)" --out build/duel-win64 --support $(DUEL_SUPPORT)
	python3 -B duel_audit.py --report-only --closure --host-exports build/native --zig "$(ZIG)" --out build/duel-win64 --support $(DUEL_SUPPORT)
	python3 -B tests/closure.py

TEXT_FORMAT = $(addprefix build/text-abi/func_ov002_0229,cd88.c cdb8.c cde8.c ce5c.c cf10.c cfa0.c)
build/text-abi/func_ov002_021b9b64.c $(TEXT_FORMAT) build/dialog_lookup.c &: $(ABI_SRC) duel_text.py $(wildcard ../src/overlay002/*.c) ../src/main/func_0202b7cc.c
	python3 -B duel_text.py
TEXT_TEST = $(TEXT_FORMAT) build/dialog_lookup.c card_context.c tests/duel_text.c
build/duel-text: $(TEXT_TEST) card_context.h duel_text.h
	$(ZIG) cc $(FLAGS) -O1 -fsanitize=undefined -fno-sanitize-recover=all -fPIE -pie $(TEXT_TEST) -o $@
build/duel-text.exe: $(TEXT_TEST) card_context.h duel_text.h
	$(ZIG) cc -target x86_64-windows-gnu $(FLAGS) -Wl,--image-base,0x140000000 $(TEXT_TEST) -o $@
.PHONY: duel-text
duel-text: build/duel-text build/duel-text.exe build/shared.h build/scene2d.h $(ABI_SRC)
	python3 -B duel_audit.py --root build/text-abi --include build/duel-abi --zig "$(ZIG)" --out build/text-report --support card_context.c build/dialog_lookup.c
	python3 -B tests/duel_text.py "$(ROM)"
	cd build && ./duel-text && wine ./duel-text.exe

.PHONY: duel-combined
duel-combined: $(ABI_SRC) $(TEXT_FORMAT) build/dialog_lookup.c $(DUEL_SUPPORT) build/affine.inc build/duel_records.h build/scene2d.h build/shared.h build/native
	python3 -B duel_audit.py --variant build/duel-abi --variant build/text-abi --include build/duel-abi --closure --host-exports build/native --zig "$(ZIG)" --out build/duel-combined --support $(DUEL_SUPPORT) build/dialog_lookup.c
