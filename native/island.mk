include camera_units.mk
sdk = -I../include -I../libs/nitro/include -I../libs/runtime/include
build/map_buttons.inc build/map_controls.inc build/map_input.inc &: map_controls.py ../src/overlay011/ov011_buttons.c ../src/overlay011/ov011_input.c ../src/overlay011/Ov011_StartMap.c
	python3 -B map_controls.py
build/island-%.obj: build/map_controls.inc build/map_input.inc build/map_buttons.inc island_runtime.c island_calls.h people_calls.h replay_keys.h map_host.h probe_dce.py island.mk $(wildcard ../src/overlay011/*.c)
	$(ZIG) cc -target $* -g0 -O3 -fno-strict-aliasing $(sdk) -DISLAND_RUNTIME -S -emit-llvm island_runtime.c -o build/island-$*.ll
	python3 -B probe_dce.py build/island-$*.ll $@ native_map_script native_map_fade native_radar_trace native_update_phase native_set_phase GraphicsLoad_Init GraphicsLoad_Run GraphicsLoad_Map native_place_at_dorm Ov011_GetAreaDistance Ov011_GetWalkingTime func_ov011_021d1028 func_ov011_021d0ffc func_ov011_021ccf3c func_ov011_021cd638 func_ov011_021c9e98 func_ov011_021cabbc native_open_view native_map_choice native_island_move native_island_vblank native_island_goal native_island_scroll native_area_grid native_close_grid Ov011_CreatePathFinder Ov011_GetSearch Ov011_GetTile Ov011_GetTileDistance Ov011_GetFreeNeighbours Ov011_GetStepCost Ov011_IsSearchStopped
include map_probe.mk
include g3.mk
vpath NNS_G3dGlbInit.legacy_sp3.c build
# Address-bearing extern declarations have local views. Remaining providers
# are complete original main units. Reuse existing replay definitions by EUR name.
placement_views = func_0201bfb4 Story_LoadDuelistScript Sleep_SetDisabled Sleep_IsDisabled func_020a9950 SysWork_StartNewDay Pack_UpdateState PackShop_PlanDelivery PackShop_TakeDelivery PackShop_GetPacksOnSale PackShop_SellSome Pack_DrawRarities Save_GetSchoolLevel func_0201b82c func_020198ec func_02019820 Duelist_GetDuelCount Mail_Get Mail_ClearDayMarks Mail_HasUnread Mail_TakeNew Area_PickDuelists func_0201a044 Spirit_IsObtained Spirit_GetEffect DuelistSpot_Find
placement_inputs = $(addprefix ../src/main/,$(addsuffix .c,$(placement_views)))
build/story_handle.inc build/ambience.inc $(addprefix build/,$(addsuffix .c,$(placement_views))) &: ../src/overlay000/Ov000_LoadScript.c ../src/overlay000/Ov000_UpdateAmbience.c placement.py $(placement_inputs) ../config/eur/arm9/symbols.txt
	python3 -B placement.py
$(foreach v,$(placement_views),$(eval vpath $(v).c build))
placement_units = Scene_FollowStoryFromMapOrRoom Duel_SetUpStory func_020125ac Duelist_ChooseDeck func_02011a94 Deck_ChooseForPerson data_020b4a0c data_020b4b1c data_020b4d60 Duelist_IsValid Duelist_SetMet Duelist_IsFirstMeeting func_0201a3a0 func_0201ad90 SysWork_AddDays func_0201a388 func_02013a38 SysWork_IsMondayToThursday func_02013c64 StoryEvent_Prepare func_02018a2c StoryEvent_CheckGoHome StoryEvent_CheckGoToSchool SysWork_IsWeekday SysWork_GetPointDistance SysWork_GetDuelResult func_0201a0e0 Duelist_GetMissingItems func_02019f94 func_02018dcc func_020197ac func_02019898 func_02018d98 func_02019858 Duelist_ListClosetItems SysWork_CanSleep $(placement_views) func_02013b4c func_0201b690 FX_Atan2Idx.legacy data_020c3084 Area_ClearAllDuelists Area_PlaceAllDuelists Area_PlaceDuelists SysWork_SetVisitEventSeen MapPlace_GetOpenNow MapPlace_GetBit SysWork_GetNextMapMark SysWork_HasMapMark func_0201ac60 Story_GetChapter Story_GetPart Story_GetPhase SysWork_GetTimeSlot Time_GetSlot Time_GetSlotBit Weekday_IsMondayToFriday data_020b5b80 data_020b5a8c func_020139d4 func_0201a0b8 func_0201ada0
vpath gfd.c build
vpath gOv012_CameraPoints.c ../src/overlay012
camera_units = ChooseCamera SetCameraPosition SetCameraTarget SetCameraView SetCameraCallback CreatePath FindCameraAngles SetCameraAngles StartCameraMove SetCameraMode
build/room_camera.inc: room_camera.py ../src/overlay000/Ov000_InitCamera.c ../config/eur/arm9/symbols.txt
	python3 -B room_camera.py
build/x86_64-linux-gnu/room_camera.o build/x86_64-windows-gnu/room_camera.o: build/room_camera.inc ../src/overlay000/Ov000_ApplyCameraAngles.c ../src/overlay000/Ov000_StepCameraMove.c
button_units = IsButtonActive SetButtonChosen UpdateButton InitButton SetButtonDraw SetButtonAnimation SetButtonActive ShowButton IsButtonPressed IsButtonChosen DrawButton
nav = SysWork_SetPlace.c SysWork_IsVisitEventSeen.c Ov000_HasScript.c SpriteList_SetAffine.c Touch_IsDoubleTapped.c Bits_Count.c Ov000_SetPortraitTalking.c Ov000_SetPortraitsTalking.c Ov000_ClearBlockList.c Ov000_FreeBlockList.c func_ov000_021aaea0.c func_ov000_021aaeb8.c func_ov000_021aaec4.c Ov000_HasDuelScript.c Ov000_FindDuelistScript.c Ov000_FindScript.c portrait_transfer.c Layer_GetSpriteEngine.c NNS_G2dInitImagePaletteProxy.c NNS_G2dInitImageProxy.c NNS_G2dSetImagePaletteLocation.c story_scripts.c story_window.c Ov000_StopEffect.c $(addprefix Ov000_,$(addsuffix .c,$(button_units))) room_camera.c $(addprefix Ov000_,$(addsuffix .c,$(camera_units))) ../src/overlay012/gOv012_CameraPoints.c FX_Atan2.legacy.c data_020c2f80.c gfd.c camera_ports.c g3_init.c NNS_G3dGlbInit.legacy_sp3.c scene_allocator.c background_formats.c Ov000_AdjustBackground.c Ov000_WriteBackgroundFilePath.c Ov000_WriteBackgroundPath.c func_0201ab44.c ambience.c $(addsuffix .c,$(placement_units)) grid_owner.c ../src/main/Duelist_GetState.c $(filter-out runtime_div.c mi34.c,$(search_src)) affine.c ../src/overlay011/gOv011_ButtonLooks.c ../src/main/SpriteList_MakeMatrix.c ../src/main/func_0208bf8c.legacy.c ../src/main/SysWork_AddTime.c ../src/main/SysWork_SetTime.c ../src/main/SysWork_GetTime.c $(filter-out map_bgdt.c ../src/main/GraphicsFile_%.c,$(graphics))
include encounter.mk
define platform
build/$(1)/g3_storage.o: build/g3_storage.S
	@mkdir -p $$(@D)
	$$(ZIG) cc -target $(1) -c $$< -o $$@
nav_$(1) = $$(enc_$(1)) build/$(1)/g3_storage.o $$(addprefix build/$(1)/,$$(notdir $$(nav:.c=.o)))
build/$(1)/%.o: %.c
	@mkdir -p $$(@D)
	$$(ZIG) cc -target $(1) -fPIC -g0 -O2 -fno-strict-aliasing $$(sdk) -DISLAND_RUNTIME -DNNS_G2dTickCellAnimation=island_tick_cell $$(if $$(filter grid_owner.c story_window.c portrait_transfer.c,$$<),,-DTask_InvokeLocked=release_path_memory) -c $$< -o $$@
build/$(1)/navigation.a: $$(nav_$(1)) island.mk encounter.mk turn_effects.mk pc/main_units.mk tests/unique_providers.py
	@tmp=$$$$(mktemp -d $$(@D)/archive.XXXXXXXX) && \
	$$(ZIG) ar rcs $$$$tmp/navigation.a $$(nav_$(1)) && \
	python3 -B tests/unique_providers.py $$$$tmp/navigation.a && \
	mv $$$$tmp/navigation.a $$@ && rmdir $$$$tmp
endef
vpath %.c ../src/main ../src/overlay000 ../libs/nitro
build/x86_64-linux-gnu/Duelist_GetState.o build/x86_64-windows-gnu/Duelist_GetState.o: sdk += -DDuelist_GetPerson=func_02019210
$(eval $(call platform,x86_64-linux-gnu))
$(eval $(call platform,x86_64-windows-gnu))
.PHONY: navigation
navigation: room-init fixture build/story-card.bin build/archive-check.txt build/x86_64-linux-gnu/navigation.a build/x86_64-windows-gnu/navigation.a
	cp build/duel-commands.bin build/duel-records.bin build/story-card.bin build/archive-check.txt build/areas.bin build/placement.bin build/spot_paths.bin build/pictures.bin build/area_paths.bin build/routes.bin build/replay/native/build/
	cp build/duel-commands.bin build/duel-records.bin build/story-card.bin build/archive-check.txt build/areas.bin build/placement.bin build/spot_paths.bin build/pictures.bin build/area_paths.bin build/routes.bin build/replay/native/build/win64/
build/affine.inc: affine_build.py ../libs/nitro/G2x_SetBGyAffine_.legacy.c
	python3 -B affine_build.py
affine_objects = build/x86_64-linux-gnu/affine.o build/x86_64-windows-gnu/affine.o
$(affine_objects): sdk := -I. $(sdk)
$(affine_objects): build/affine.inc
vpath gOv011_ButtonLooks.c ../src/overlay011
build/x86_64-linux-gnu/SpriteList_MakeMatrix.o build/x86_64-windows-gnu/SpriteList_MakeMatrix.o: sdk += -DgSinCosTable=data_020bef80
build/x86_64-linux-gnu/grid_owner.o build/x86_64-windows-gnu/grid_owner.o: map_host.h
placement_targets = $(foreach target,x86_64-linux-gnu x86_64-windows-gnu,$(addprefix build/$(target)/,$(addsuffix .o,$(placement_units))))
$(placement_targets): sdk += -DDuelist_GetPerson=func_02019210 -DSysWork_GetPartOfDay=func_020139b4 -DSysWork_GetWeekday=func_020190c0 -DDuelist_IsSpirit=func_0201942c
build/x86_64-linux-gnu/ambience.o build/x86_64-windows-gnu/ambience.o: build/ambience.inc ../src/overlay000/Ov000_SetPlace.c

build/x86_64-linux-gnu/FX_Atan2Idx.legacy.o build/x86_64-windows-gnu/FX_Atan2Idx.legacy.o: sdk += -DFX_Atan2Idx=map_atan2_index
build/x86_64-linux-gnu/func_02013b4c.o build/x86_64-windows-gnu/func_02013b4c.o: sdk += -DMapPlace_GetBits=story_place_bits -DStoryEvent_GetTrigger=story_trigger

vpath background_formats.c build
build/window_paths.inc build/background_formats.c build/story-card.bin build/archive-check.txt &: background_paths.py overlay_paths.py ../config/eur/arm9/overlays/ov000/symbols.txt ../config/eur/arm9/overlays/ov000/relocs.txt build/replay/native/build/card.bin
	python3 -B background_paths.py "$(ROM)"
build/x86_64-linux-gnu/Ov000_WriteBackgroundFilePath.o build/x86_64-windows-gnu/Ov000_WriteBackgroundFilePath.o: sdk += -DOS_SPrintf=sprintf -DFile_Exists=story_file_exists

build/x86_64-linux-gnu/scene_allocator.o build/x86_64-windows-gnu/scene_allocator.o: sdk := -Iscene_sdk -I../include -I../libs/nitro/include -I. -I../libs/runtime/include

build/x86_64-linux-gnu/camera_ports.o build/x86_64-windows-gnu/camera_ports.o build/x86_64-linux-gnu/g3_init.o build/x86_64-windows-gnu/g3_init.o: camera_ports.h

build/x86_64-linux-gnu/gfd.o build/x86_64-windows-gnu/gfd.o: sdk += -I.

.PHONY: room-init
room-init: build/scene_regs.h
	$(MAKE) -f scene_probe.mk init-objects

build/x86_64-linux-gnu/Ov000_UpdateButton.o build/x86_64-windows-gnu/Ov000_UpdateButton.o: sdk += -DTouch_GetPoint=func_02006110 -DTouch_IsPressed=func_02006164 -DTouch_IsReleased=func_0200617c -DTouch_IsHeld=func_02006194
build/scene_regs.h: scene_registers.py ../include/game/scene2d.h ../include/game/ov000_core.h ../include/game/ov013_core.h
	python3 -B scene_registers.py
build/x86_64-linux-gnu/Ov000_StopEffect.o build/x86_64-windows-gnu/Ov000_StopEffect.o: build/scene_regs.h
build/x86_64-linux-gnu/Ov000_StopEffect.o build/x86_64-windows-gnu/Ov000_StopEffect.o: sdk += -include game/ov000_story.h -include build/scene_regs.h

story_deps = $(wildcard ../src/overlay000/*Window*.c) ../src/overlay000/gOv000_CursorFiles.c ../src/overlay000/gOv000_TextIconFiles.c $(addprefix ../src/overlay000/,Ov000_SetNameColour.c Ov000_SetMenuTiles.c Ov000_HideTimeBar.c func_ov000_021af3d0.c)
story_objects = build/x86_64-linux-gnu/story_window.o build/x86_64-windows-gnu/story_window.o
$(story_objects): build/window_paths.inc build/scene_regs.h $(story_deps)
$(story_objects): sdk += -DFile_Load=func_02006c0c -DLayer_GetMap=func_0201d4b4 -DLayer_GetTiles=func_0201d530 -DSpriteSet_Load=func_0201ef90 -DSpriteSet_Free=func_0201ef3c -DOv000_UpdateScreens=func_ov000_021ab8f8 -DOv000_HidePlanes=func_ov000_021ab4ec -DOv000_LoadMenuGraphics=func_ov000_021ad660
build/x86_64-linux-gnu/story_scripts.o build/x86_64-windows-gnu/story_scripts.o: ../src/overlay000/Ov000_InitScripts.c
$(story_objects): ../src/overlay000/Ov000_SendGraphics.c
build/x86_64-linux-gnu/portrait_transfer.o build/x86_64-windows-gnu/portrait_transfer.o: ../src/overlay000/Ov000_SendPortraitColours.c ../src/overlay000/Ov000_SendPortraits.c
$(story_objects): ../src/overlay000/Ov000_SetMenuPlanes.c ../src/overlay000/Ov000_ShowFinger.c

build/x86_64-linux-gnu/story_scripts.o build/x86_64-windows-gnu/story_scripts.o: ../src/overlay000/Ov000_RunScriptFile.c
$(story_objects): ../src/overlay000/Ov000_GetMenuPhase.c ../src/overlay000/Ov000_SetMenuChoice.c
$(placement_targets): sdk += -DStoryEvent_GetTrigger=func_0201b7e0 -DDuelist_GetArea=func_02019184 -DSysWork_GetDuelist=func_0201969c -DStoryEvent_Prepare=func_0201bddc

$(foreach t,x86_64-linux-gnu x86_64-windows-gnu,$(addprefix build/$(t)/,Ov000_FindDuelistScript.o Ov000_FindScript.o)): sdk += -DOS_SPrintf=sprintf -DFile_Exists=story_file_exists
build/x86_64-linux-gnu/ambience.o build/x86_64-windows-gnu/ambience.o: ../src/overlay000/Ov000_CmdSetBg.c ../src/overlay000/Ov000_CmdWaitBg.c
build/x86_64-linux-gnu/func_02013c64.o build/x86_64-windows-gnu/func_02013c64.o: sdk += -DSysWork_GetPlace=func_02019664
$(placement_targets): sdk += -DgSharedState=data_021040ac -DgSaveState=data_02104f3c -DSysWork_GetDay=func_02019034 -DSysWork_GetWeekdayAfter=func_02019088
build/x86_64-linux-gnu/SysWork_StartNewDay.o build/x86_64-windows-gnu/SysWork_StartNewDay.o: sdk += -DMapPlace_GetBits=func_0201b75c
build/x86_64-linux-gnu/ambience.o build/x86_64-windows-gnu/ambience.o: ../src/overlay000/Ov000_CmdGotoNextDay.c ../src/overlay000/Ov000_CmdSetFold.c ../src/overlay000/Ov000_CmdSetBgRoomBtm.c

navigation: build/effect.inc build/island-x86_64-linux-gnu.obj build/island-x86_64-windows-gnu.obj
build/effect.inc: effect_build.py effect_clock.inc events.py prepare.py $(addprefix ../src/main/,$(addsuffix .c,Sound_GetStatus Sound_SetPitch Sound_FindEntry func_020385f8 func_020386f4))
	python3 -B effect_build.py "$(ROM)"

build/map_script.inc: map_script.py ../include/game/ov000_core.h ../src/overlay011/ov011_script.c
	python3 -B map_script.py
build/island-x86_64-linux-gnu.obj build/island-x86_64-windows-gnu.obj: build/map_script.inc map_script.h

build/x86_64-linux-gnu/story_scripts.o build/x86_64-windows-gnu/story_scripts.o: build/story_handle.inc
build/x86_64-linux-gnu/func_0201bfb4.o build/x86_64-windows-gnu/func_0201bfb4.o: sdk += -DSysWork_SetDuelist=func_0201967c

# State 51 chooses the deck, pushes the prior scene and transfers to state 52.
build/x86_64-linux-gnu/Scene_FollowStoryFromMapOrRoom.o build/x86_64-windows-gnu/Scene_FollowStoryFromMapOrRoom.o: sdk += -DScene_FollowStoryFromMapOrRoom=func_02000fc8 -DScene_Push=func_02000cc4 -DScene_Pop=func_02000d4c -DScene_Reset=func_02000e34 -DSysWork_SetNextScene=func_02018b34 -DSysWork_GetNextScene=func_02018b48 -DSysWork_GetStoryEvent=func_02018b94
build/x86_64-linux-gnu/story_scripts.o build/x86_64-windows-gnu/story_scripts.o: ../src/overlay000/Ov000_CmdSetFlag.c ../src/overlay000/Ov000_CmdGetFlag.c
