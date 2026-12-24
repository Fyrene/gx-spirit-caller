sdk = -Iscene_sdk -I../include -I../libs/nitro/include -I. -I../libs/runtime/include
owners = 11 12 13
.PHONY: check
check: $(foreach n,$(owners),build/allocator-$(n) build/allocator-$(n).exe)
	@set -e; for n in $(owners); do ./build/allocator-$$n; wine build/allocator-$$n.exe; done
build/allocator-%: tests/scene_allocator.c scene_allocator.c scene_sdk/nnsys/fnd.h
	$(ZIG) cc $(sdk) -DSCENE=$* -fsanitize=undefined -fno-sanitize-recover=all -O1 $(filter %.c,$^) -o $@
build/allocator-%.exe: tests/scene_allocator.c scene_allocator.c scene_sdk/nnsys/fnd.h
	$(ZIG) cc -target x86_64-windows-gnu $(sdk) -DSCENE=$* -O2 $(filter %.c,$^) -o $@

room_files = tests/room_input.c ../src/main/Time_GetPartOfDay.c ../src/main/SysWork_GetPartOfDay.c build/room-abi/paths.c ../src/overlay000/Ov000_IsButtonPressed.c ../src/overlay012/gOv012_NextObjects.c ../src/overlay012/gOv012_ButtonSizes.c ../src/main/GraphicsFile_FindBlock.c ../src/main/GraphicsFile_GetBackgroundTiles.c
build/room-abi/ov012_room.c build/room-abi/input.bin build/room-abi/layers.bin build/room-abi/paths.c &: room_abi.py overlay_paths.py ../config/eur/arm9/overlays/ov012/symbols.txt ../config/eur/arm9/overlays/ov012/relocs.txt ../src/overlay012/ov012_room.c
	python3 -B room_abi.py "$(ROM)"
build/room-%.obj: build/room-abi/ov012_room.c probe_dce.py scene_sdk/nnsys/fnd.h
	$(ZIG) cc -target $* $(sdk) -DOS_SPrintf=sprintf -O2 -fno-strict-aliasing -g0 -S -emit-llvm $< -o build/room-$*.ll
	python3 -B probe_dce.py build/room-$*.ll $@ Ov012_ReadInput Ov012_GetObjectAt Ov012_LoadHitMap Ov012_FreeHitMap Ov012_LoadBackground Ov012_LoadHighlight
build/room-input: build/room-x86_64-linux-gnu.obj $(room_files)
	$(ZIG) cc $(sdk) -O1 -fsanitize=undefined -fno-sanitize-recover=all $(filter-out %.h,$^) -o $@
build/room-input.exe: build/room-x86_64-windows-gnu.obj $(room_files)
	$(ZIG) cc -target x86_64-windows-gnu $(sdk) -O2 $(filter-out %.h,$^) -o $@
.PHONY: input
input: build/room-abi/layers.bin build/room-abi/input.bin build/room-input build/room-input.exe
	./build/room-input
	wine build/room-input.exe

build/room-input build/room-input.exe: scroll_bg.h

.PHONY: inventory
inventory: build/room-abi/paths.c
	@set -e; for bank in $(owners); do \
		extra=""; if test "$$bank" = 12; then extra=build/room-abi/paths.c; fi; \
		python3 -Bu duel_audit.py -j 4 --root ../src/overlay0$$bank --out build/sdk$$bank \
			--include scene_sdk --include ../include --include ../libs/nitro/include \
			--include . --include ../libs/runtime/include --zig "$(ZIG)" --closure \
			--story-overlay --sdk-support host_fx.c --support scene_allocator.c matrix_copy.c mi34.c runtime_div.c $$extra \
			>build/story$$bank.log 2>&1; \
		grep '^{' build/story$$bank.log; \
	done
