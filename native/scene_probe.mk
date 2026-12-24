sdk = -Ibuild/room-abi -Iscene_sdk -I../include -I../libs/nitro/include -I. -I../libs/runtime/include
owners = 11 12 13
.PHONY: check
check: $(foreach n,$(owners),build/allocator-$(n) build/allocator-$(n).exe)
	@set -e; for n in $(owners); do ./build/allocator-$$n; wine build/allocator-$$n.exe; done
build/allocator-12 build/allocator-12.exe: build/room-abi/game/ov012_core.h
build/allocator-%: tests/scene_allocator.c scene_allocator.c scene_sdk/nnsys/fnd.h
	$(ZIG) cc $(sdk) -DSCENE=$* -fsanitize=undefined -fno-sanitize-recover=all -O1 $(filter %.c,$^) -o $@
build/allocator-%.exe: tests/scene_allocator.c scene_allocator.c scene_sdk/nnsys/fnd.h
	$(ZIG) cc -target x86_64-windows-gnu $(sdk) -DSCENE=$* -O2 $(filter %.c,$^) -o $@

room_files = tests/room_input.c ../src/main/Time_GetPartOfDay.c ../src/main/SysWork_GetPartOfDay.c build/room-abi/paths.c ../src/overlay000/Ov000_IsButtonPressed.c ../src/overlay012/gOv012_NextObjects.c ../src/overlay012/gOv012_ButtonSizes.c ../src/main/GraphicsFile_FindBlock.c ../src/main/GraphicsFile_GetBackgroundTiles.c
build/room-abi/ov012_room.c build/room-abi/input.bin build/room-abi/layers.bin build/room-abi/paths.c build/room-abi/game/ov012_core.h build/room-abi/banks.inc build/room-abi/back.inc &: ../src/overlay000/Ov000_AddButtonSprite.c ../include/game/ov012_core.h room_abi.py overlay_paths.py ../config/eur/arm9/overlays/ov012/symbols.txt ../config/eur/arm9/overlays/ov012/relocs.txt ../src/overlay012/ov012_room.c
	python3 -B room_abi.py "$(ROM)"
build/room-%.obj: build/room-abi/ov012_room.c build/room-abi/game/ov012_core.h probe_dce.py scene_sdk/nnsys/fnd.h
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
include g3.mk
inventory: build/room-abi/paths.c $(g3_init) build/gfd.c
	@set -e; for bank in $(owners); do \
		extra=""; if test "$$bank" = 12; then extra=build/room-abi/paths.c; fi; \
		python3 -Bu duel_audit.py -j 4 --root ../src/overlay0$$bank --out build/sdk$$bank \
			--include build/room-abi --include scene_sdk --include ../include --include ../libs/nitro/include \
			--include . --include ../libs/runtime/include --zig "$(ZIG)" --closure \
			--story-overlay --sdk-support host_fx.c --support scene_allocator.c matrix_copy.c camera_ports.c $(g3_init) build/gfd.c mi34.c runtime_div.c $$extra \
			>build/story$$bank.log 2>&1; \
		grep '^{' build/story$$bank.log; \
	done

build/scene_regs.h: scene_registers.py ../include/game/scene2d.h ../include/game/ov000_core.h ../include/game/ov013_core.h
	python3 -B scene_registers.py
room_bindings = -DOS_SPrintf=sprintf -DFile_Load=func_02006c0c -DGraphicsFile_GetBackgroundTiles=func_0201d710 -DSysWork_GetPartOfDay=func_020139b4 -DSpriteSet_Load=func_0201ef90 -DSpriteSet_Free=func_0201ef3c -DScreen_Reset=func_0200592c -DSpriteList_Create=func_02005bfc -DLayer_SetSpriteMapping=func_0201d5c0 -DCardData_SetWork=func_0202adf8 -DOv000_InitScreens=func_ov000_021ab21c -DOv000_ShowPlanes=func_ov000_021ab4bc -DOv000_ClearBackground=func_ov000_021af4bc
build/init-%.ll: room_init.c build/room-abi/back.inc ../src/overlay000/Ov000_DrawBackButton.c ../src/overlay012/Ov012_FinishRoom.c ../src/overlay012/Ov012_FadeOut.c ../src/overlay012/Ov012_OnVBlank.c replay_keys.h build/room-abi/game/ov012_core.h build/room-abi/banks.inc build/room-abi/paths.c $(wildcard ../src/overlay012/gOv012_*.c) ../src/overlay012/Ov012_RunRoomScene.c ../src/overlay012/gOv012_RoomSteps.c build/scene_regs.h build/room-abi/ov012_room.c scene_probe.mk
	$(ZIG) cc -target $* $(sdk) $(room_bindings) -O2 -fno-strict-aliasing -g0 -S -emit-llvm $< -o $@
build/init-%.obj: build/init-%.ll probe_dce.py
	python3 -B probe_dce.py $< $@ Ov012_InitRoom Ov012_RunRoomScene room_step_available room_internal_step room_internal_object Ov012_LoadBackground update_menu_back Ov012_ShowObjectPicture
build/check-%.obj: build/init-%.ll probe_dce.py
	python3 -B probe_dce.py $< $@ check_room_finish check_room_update check_room_start Ov012_OnVBlank check_room_layer check_room_hit check_room_shared check_room_banks check_room_camera check_room_init Ov012_InitRoom Ov012_RunRoomScene room_step_available room_internal_step room_internal_object Ov012_LoadBackground update_menu_back Ov012_ShowObjectPicture
.PHONY: init-objects
targets = x86_64-linux-gnu x86_64-windows-gnu
init-objects: $(foreach t,$(targets),build/init-$(t).ll build/init-$(t).obj build/check-$(t).obj)

# Diagnostic only. Symbol presence does not establish ABI or lifetime.
.PHONY: room-imports
room-imports: build/init-x86_64-linux-gnu.ll
	python3 -B scene_imports.py build/init-x86_64-linux-gnu.ll build/replay/native/build/island build/replay/native/build/placement-test build/x86_64-linux-gnu/navigation.a Ov012_StartRoom Ov012_UpdateRoom Ov012_FreeRoom

build/story-test-%.obj: tests/story_window.c scene_probe.mk
	$(ZIG) cc -target $* $(sdk) -O2 -g0 -DSpriteSet_Free=func_0201ef3c -c $< -o $@
init-objects: $(foreach t,$(targets),build/story-test-$(t).obj)

# Overlay 12 and map 11 consume the same legacy providers for the
# following calls. Window and menu state uses the new shared Story.
room_bindings += -DGameText_Get=func_0202c0c0 -DGameText_Load=func_0202c070 \
 -DOv000_AddBrightPlanes=func_ov000_021ab520 -DOv000_ChangeBackground=func_ov000_021af4d8 \
 -DOv000_DrawText=func_ov000_021add44 -DOv000_FadeIn=func_ov000_021ab6ec \
 -DOv000_HidePlanes=func_ov000_021ab4ec -DOv000_IsScriptDone=func_ov000_021b142c \
 -DOv000_SetBackground=func_ov000_021af560 -DOv000_SetBrightness=func_ov000_021ab5ac \
 -DOv000_UpdateScreens=func_ov000_021ab8f8 -DSound_PlayEffect=func_02037208 \
 -DSound_PlayMusic=func_020373cc -DTouch_GetPoint=func_02006110 -DTouch_IsHeld=func_02006194 \
 -DVBlank_SetCallback=func_02005800

room_bindings += -DOv000_CopyLine=func_ov000_021adf18 -DOv000_FillInNames=func_ov000_021b1e40 \
 -DOv000_FindCentredX=func_ov000_021add24 -DOv000_GetMenuChoice=func_ov000_021ae4ac \
 -DOv000_IsFadeOver=func_ov000_021ab6cc -DOv000_IsMenuDone=func_ov000_021ae48c \
 -DOv000_FadeOut=func_ov000_021ab740 -DOv000_UpdateStory=event_update_story -DOv000_OpenWindow=story_attach_window -DOv000_ShowFinger=story_show_finger \
 -DSpriteList_Clear=func_02005ca0 -DSpriteList_Send=func_02005e20 \
 -DStoryEvent_SetTrigger=func_0201c198 -DStory_PrepareScript=func_0201c6a0 \
 -DSysWork_GetNextScene=func_02018b48 -DTouch_IsReleased=func_0200617c \
 -DgOv000_MenuLayouts=data_ov000_021b56b4

room_bindings += -DVBlank_ClearCallback=func_020058b4 -DGameText_Free=func_0202c1ac -DSpriteList_Free=func_02005c60

# Bank 3 precedes the duel when the scene request specifies Janken.
# No story bank symbols are assumed resident in this overlay.
.PHONY: janken-inventory
janken-inventory: $(g3_init) build/gfd.c build/janken-paths.c build/duel-main.S
	python3 -Bu duel_audit.py -j 4 --root ../src/overlay003 --out build/sdk03 --variant build/janken-abi \
		--include scene_sdk --include ../include --include ../libs/nitro/include \
		--include . --include ../libs/runtime/include --zig "$(ZIG)" --closure \
		--sdk-support host_fx.c --support build/duel-main.S scene_sync.c build/janken-paths.c scene_allocator.c matrix_copy.c camera_ports.c $(g3_init) build/gfd.c mi34.c runtime_div.c

build/janken-abi/Ov003_LoadGraphics.c: ../src/overlay003/Ov003_LoadGraphics.c ../src/main/func_020aaddc.c
	mkdir -p build/janken-abi
	grep -q '^int func_020aaddc(const char \*s)' ../src/main/func_020aaddc.c
	(printf 'extern int func_020aaddc(const char *);\n'; cat $<) >$@
janken-inventory: build/janken-abi/Ov003_LoadGraphics.c

build/janken-paths.c build/janken-files.txt &: janken_paths.py overlay_paths.py prepare.py ../config/eur/arm9/overlays/ov003/symbols.txt ../config/eur/arm9/overlays/ov003/relocs.txt $(ROM)
	python3 -B janken_paths.py "$(ROM)"
janken_files = tests/janken_paths.c build/janken-paths.c ../src/overlay003/Ov003_WriteSpritePaths.c ../src/overlay003/Ov003_WriteMap.c
janken_flags = -O2 -Iscene_sdk -I../include -I../libs/nitro/include -I. -DNITRO_OS_FORMAT_H_ -include ./nitro/os_format.h
.PHONY: janken-check
janken-check: build/janken-files.txt build/check03 build/check03.exe
	./build/check03
	wine build/check03.exe
build/check03: $(janken_files)
	$(ZIG) cc $(janken_flags) -fsanitize=undefined -fno-sanitize-recover=all $^ -o $@
build/check03.exe: $(janken_files)
	$(ZIG) cc -target x86_64-windows-gnu $(janken_flags) $^ -o $@

sync03 = tests/janken_sync.c scene_sync.c ../src/main/PacketQueue_Add.c ../src/main/PacketQueue_Peek.c ../src/main/PacketQueue_Drop.c mi34.c build/duel-main.S
build/duel-main.S: duel_main_storage.py duel_probe.py $(ROM)
	python3 -B duel_probe.py "$(ROM)"
.PHONY: janken-sync
janken-sync: build/sync03 build/sync03.exe
	./build/sync03
	wine build/sync03.exe
build/sync03: $(sync03)
	$(ZIG) cc $(sdk) -fno-strict-aliasing -O2 -fsanitize=undefined -fno-sanitize-recover=all $^ -o $@
build/sync03.exe: $(sync03)
	$(ZIG) cc -target x86_64-windows-gnu $(sdk) -fno-strict-aliasing -O2 $^ -o $@

build/janken-native/game/ov003_core.h build/janken-native/game/scene2d.h build/janken-native/scene_owner.c build/janken-native/Ov003_AddFigurePart.c build/janken-native/Ov003_AddSprite.c &: ../src/overlay003/Ov003_AddFigurePart.c ../src/overlay003/Ov003_AddSprite.c ../src/main/Scene_SetFunction.c janken_abi.py ../include/game/ov003_core.h ../include/game/scene2d.h build/comparison/eur.tsv
	python3 -B janken_abi.py
build/control-%.obj: tests/janken_control.c janken_control.c build/janken-native/Ov003_AddFigurePart.c build/janken-native/Ov003_AddSprite.c build/janken-native/game/ov003_core.h build/janken-native/game/scene2d.h build/janken-paths.c build/scene_regs.h $(wildcard ../src/overlay003/*.c) build/janken-abi/Ov003_LoadGraphics.c
	$(ZIG) cc -target $* -Ibuild/janken-native $(sdk) -O2 -fno-strict-aliasing -c $< -o $@
init-objects: build/control-x86_64-linux-gnu.obj build/control-x86_64-windows-gnu.obj
build/owner03-%.obj: build/janken-native/scene_owner.c
	$(ZIG) cc -target $* -O2 -c $< -o $@
init-objects: build/owner03-x86_64-linux-gnu.obj build/owner03-x86_64-windows-gnu.obj
build/janken-%.obj: janken_control.c build/janken-native/Ov003_AddFigurePart.c build/janken-native/Ov003_AddSprite.c build/janken-native/game/ov003_core.h build/janken-native/game/scene2d.h build/janken-paths.c build/scene_regs.h $(wildcard ../src/overlay003/*.c) build/janken-abi/Ov003_LoadGraphics.c
	$(ZIG) cc -target $* -Ibuild/janken-native $(sdk) -O2 -fno-strict-aliasing -c $< -o $@
init-objects: build/janken-x86_64-linux-gnu.obj build/janken-x86_64-windows-gnu.obj
