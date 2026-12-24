common = tests/duel_fx.c matrix22.c matrix33.c oam.c duel_records.c build/duel_records.S ../src/overlay002/func_ov002_0229d258.c $(addprefix ../src/main/,MTX_ScaleApply22.legacy.c MTX_Inverse43.legacy.c MTX_Concat43.legacy.c func_02024368.c)
sdk = -I../include -I../libs/nitro/include -I../libs/runtime/include
flags = -fno-strict-aliasing -O1
checked = -fsanitize=undefined -fno-sanitize-recover=all -fPIE
win = $(ZIG) cc -target x86_64-windows-gnu
.PHONY: fixture fx fx-win
fixture:
	mkdir -p build
	python3 -B host_scene.py --headers-only
	python3 -B duel_probe.py "$(ROM)"
fx: fixture
	$(ZIG) cc $(flags) $(checked) $(sdk) -c host_fx.c -o build/host_fx.o
	$(ZIG) cc $(flags) $(checked) -pie -I. -I../include -I../libs/nitro/include $(common) build/host_fx.o -o build/duel-fx
	./build/duel-fx
fx-win: fixture
	$(win) $(flags) $(sdk) -c host_fx.c -o build/host_fx.obj
	$(win) $(flags) -I. -I../include -I../libs/nitro/include $(common) build/host_fx.obj -o build/duel-fx.exe
	wine build/duel-fx.exe
.PHONY: inventory
inventory: fixture
	python3 -Bu duel_audit.py --out build/duel34 --zig "$(ZIG)" --closure --sdk-support host_fx.c --support matrix22.c matrix33.c oam.c build/duel_records.S duel_records.c
