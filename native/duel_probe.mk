include g3.mk
common = mi34.c runtime_div.c ../src/main/SpriteList_HideAll.c tests/duel_fx.c matrix22.c matrix33.c oam.c duel_records.c build/duel_records.S ../src/overlay002/func_ov002_0229d258.c $(addprefix ../src/main/,Duel_GetDeck.c Duel_SetDeck.c Array_RemoveDuplicates.c func_02037c54.c func_02037ca0.c MTX_ScaleApply22.legacy.c MTX_Inverse43.legacy.c MTX_Concat43.legacy.c func_02024368.c)
sdk = -I../include -I../libs/nitro/include -I../libs/runtime/include
flags = -fno-strict-aliasing -O1
checked = -fsanitize=undefined -fno-sanitize-recover=all -fPIE
win = $(ZIG) cc -target x86_64-windows-gnu
.PHONY: fixture fx fx-win
fixture: cameras build/g3_storage.S build/gfd.c
	mkdir -p build
	python3 -B host_scene.py --headers-only
	python3 -B duel_probe.py "$(ROM)"
	python3 -B duel_storage.py
	python3 -B duel_fits.py "$(ROM)"
fx: fixture
	$(ZIG) cc $(flags) $(checked) $(sdk) -c host_fx.c -o build/host_fx.o
	$(ZIG) cc $(flags) $(checked) -pie -Isdk34 -I. -I../include -I../libs/nitro/include $(common) build/host_fx.o -o build/duel-fx
	./build/duel-fx
fx-win: fixture
	$(win) $(flags) $(sdk) -c host_fx.c -o build/host_fx.obj
	$(win) $(flags) -Isdk34 -I. -I../include -I../libs/nitro/include $(common) build/host_fx.obj -o build/duel-fx.exe
	wine build/duel-fx.exe
.PHONY: inventory
.PHONY: shared-inventory layouts
layouts:
	mkdir -p build
	python3 -B layout_shared.py "$(ZIG)"
shared-inventory: fixture layouts
	python3 -Bu duel_audit.py -j 6 --out build/shared34 --include sdk34 --zig "$(ZIG)" --closure --sdk-support host_fx.c --support $(camera) matrix22.c matrix33.c oam.c build/duel_records.S duel_records.c mi34.c runtime_div.c build/duel_storage.S

inventory: fixture
	python3 -Bu duel_audit.py --out build/duel34 --zig "$(ZIG)" --closure --sdk-support host_fx.c --support matrix22.c matrix33.c oam.c build/duel_records.S duel_records.c
common += tests/duel_storage.c build/duel_storage.S $(addprefix ../src/overlay002/,$(addsuffix .c,func_ov002_021ae7b8 func_ov002_0229cd5c Ov002_CountInGrave Ov002_CopyCardWord Ov002_PutOnTopOfDeck))
common += fit_handler.c build/Ov002_EffectFitsSlot.c build/func_ov002_0225764c.c build/Ov002_CountFittingSlotsOf.c

camera = build/matrix_commands.c matrix_copy.c camera_ports.c build/camera_scene.c build/G3i_OrthoW_.c build/G3i_PerspectiveW_.c build/G3i_LookAt_.c
common += $(camera) tests/camera.c ../src/main/data/data_02186b00.c ../src/main/func_02011098.c ../src/main/func_02023214.c ../src/main/MTX_TransApply44.legacy.c $(addprefix ../src/main/,func_02010eb8.c func_02011178.c VEC_CrossProduct.legacy.c VEC_DotProduct.legacy.c func_0208bfa8.legacy.c)
.PHONY: cameras
cameras: $(camera)
build/matrix_commands.c build/G3i_OrthoW_.c build/G3i_PerspectiveW_.c build/G3i_LookAt_.c build/camera_scene.c &: camera_build.py ../src/main/G3_MultMtx33.c ../src/main/G3_MultMtx43.c ../src/main/G3X_GetVectorMtx.legacy.c ../src/main/func_02023a68.c $(wildcard ../src/main/G3i_*.legacy.c)
	mkdir -p build
	python3 -B camera_build.py
common += tests/gfd.c build/gfd.c $(g3_init) tests/g3_init.c $(g3_calls)
