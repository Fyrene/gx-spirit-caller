# Standalone C build. No regenerated sources, ROM, generated headers or replay tree.
CC ?= cc
AR ?= ar
WINCC ?= x86_64-w64-mingw32-gcc
WINAR ?= x86_64-w64-mingw32-ar
WINE ?= wine
OUT ?= build/direct
CFLAGS ?= -std=c11 -O2 -Wall -Wextra -Werror -fno-strict-aliasing
CPPFLAGS += -DGX_DIRECT -I. -Ipc -I../include -I../libs/nitro/include
OV := ../src/overlay002
# The original selection request and status readers share the same
# typed state as the port. They compile directly as separate units.
DUEL := Ov002_StartLocalSelection Ov002_GetActiveSelectionKind Ov002_IsKind1SelectionActive
DUEL += Ov002_FindEffectNode Ov002_HasCompleteDestinyBoard Ov002_DecideDuelWinner Card_HasSameName
include pc/reaction_units.mk
include pc/standby_units.mk
include pc/phase_units.mk
include pc/main_units.mk
UNITS := card_assets card_lookup card_readers reaction reaction_text reaction_step duel_queries outcome input selection turn draw_phase discard $(DUEL) $(reaction_units) standby_checks $(standby_units) attack_checks attack_limits standby_slots standby_phase command_queue command_activation command_life Ov002_CommandGainLifePoints Ov002_CommandLoseLifePoints Ov002_CommandSetSlotFlag Ov002_CommandClearSlotFlagOne Ov002_CommandMoveCardFromSlot Ov002_DispatchCommand Ov002_RunChainsAndEvents Ov002_CommandPlaceSpellOrTrap Ov002_CommandSetPlayerFlag Ov002_QueueCommand Ov002_EnterPhase $(phase_units) phase_hud $(main_units) $(main_pc)
include pc/frame_units.mk
include pc/request_units.mk
include pc/trial_units.mk
include pc/links_units.mk
# VPATH rules affect which translation unit is selected. Keep them out
# of the membership-only lists so changes to these still recompile C.
vpath %.legacy.c ../libs/nitro
frame_units += scene_storage scene_owner
include pc/menu_units.mk
frame_units += resources card duel_heap io_clock lz File_Read
include pc/list_units.mk
include pc/ai_units.mk
include pc/fit_units.mk
include pc/activate_units.mk
include pc/frame_providers.mk
include pc/command_units.mk
UNITS += $(frame_units)
UNITS += controls touch Touch_GetPoint Touch_GetReleasePoint Touch_GetStartPoint Touch_IsHeld
UNITS += duel_storage records duel_records video_memory Ov002_ResetDuelState Ov002_CopyCardWord
UNITS += Touch_IsPressed Touch_IsReleased Touch_IsPressedTwice Touch_IsDoubleTapped Bits_Count
$(OUT)/host/lists/%.o $(OUT)/win64/lists/%.o: CPPFLAGS += -iquote $(OV)
# Collect these before the automatic header dependencies are included.
# A changed list or removal from the resolver directory must rebuild
# both archives even when the remaining objects are older than the archive.
unit_lists := $(filter %.mk,$(MAKEFILE_LIST)) pc/resolve
vpath %.c pc $(OV) ../src/main tests
.PHONY: all windows test test-windows
all: $(OUT)/host/pc-check
windows: $(OUT)/win64/pc-check.exe
test: all
	$(OUT)/host/pc-check
test-windows: windows
	$(WINE) $(OUT)/win64/pc-check.exe

define platform
objects_$(1) := $$(addprefix $$(OUT)/$(1)/,$$(addsuffix .o,$$(UNITS)))
$$(OUT)/$(1)/menu/%.o: pc/menu/%.cpp pc.mk pc/menu_units.mk
	@mkdir -p $$(@D)
	$($(2)) $$(CPPFLAGS) $$(filter-out -std=c11,$$(CFLAGS)) -std=c++17 -fno-exceptions -fno-rtti -nostdinc++ -MMD -MP -c $$< -o $$@
$$(OUT)/$(1)/%.o: pc/%.S
	@mkdir -p $$(@D)
	$($(2)) -c $$< -o $$@
$$(OUT)/$(1)/g3_test.o: tests/g3_init.c pc.mk
	@mkdir -p $$(@D)
	$($(2)) $$(CPPFLAGS) $$(CFLAGS) -MMD -MP -c $$< -o $$@
$$(OUT)/$(1)/%.o: %.c pc.mk pc/frame_units.mk
	@mkdir -p $$(@D)
	$($(2)) $$(CPPFLAGS) $$(CFLAGS) -MMD -MP -c $$< -o $$@
$$(OUT)/$(1)/libgxpc.a: $$(objects_$(1)) $$(unit_lists)
	$$(RM) $$@.tmp
	$($(3)) rcsD $$@.tmp $$(filter %.o,$$^)
	mv $$@.tmp $$@
$$(OUT)/$(1)/pc-check$(4): $$(OUT)/$(1)/pc-check.o $$(OUT)/$(1)/card_text_suite.o $$(OUT)/$(1)/sprite_pools.o $$(OUT)/$(1)/storage_check.o $$(OUT)/$(1)/storage_view.o $$(OUT)/$(1)/libgxpc.a
	$($(2)) $$(LDFLAGS) $$^ -lm -o $$@
-include $$(objects_$(1):.o=.d) $$(OUT)/$(1)/pc-check.d $$(OUT)/$(1)/card_text_suite.d $$(OUT)/$(1)/storage_check.d $$(OUT)/$(1)/storage_view.d $$(OUT)/$(1)/sprite_pools.d
endef
$(eval $(call platform,host,CC,AR,))
$(eval $(call platform,win64,WINCC,WINAR,.exe))

# Optional integration check. Read only the private data prepared by duel_probe.py.
.PHONY: test-eur test-eur-windows
test-eur: $(OUT)/host/activation-eur
	$<
test-eur-windows: $(OUT)/win64/activation-eur.exe
	$(WINE) $<
$(OUT)/host/activation-eur: $(OUT)/host/activation_eur.o $(OUT)/host/storage_view.o $(OUT)/host/libgxpc.a
	$(CC) $(LDFLAGS) $^ -lm -o $@
$(OUT)/win64/activation-eur.exe: $(OUT)/win64/activation_eur.o $(OUT)/win64/storage_view.o $(OUT)/win64/libgxpc.a
	$(WINCC) $(LDFLAGS) $^ -lm -o $@
-include $(OUT)/host/activation_eur.d $(OUT)/win64/activation_eur.d

# Full integration gate, including the original command and screen dispatchers.
.PHONY: test-request-dispatch
test-request-dispatch: $(OUT)/host/request_dispatch.o $(OUT)/host/storage_view.o $(OUT)/host/libgxpc.a
	$(CC) $(LDFLAGS) $^ -lm -o $(OUT)/host/request-dispatch
	$(OUT)/host/request-dispatch
.PHONY: test-request-dispatch-windows
test-request-dispatch-windows: $(OUT)/win64/request_dispatch.o $(OUT)/win64/storage_view.o $(OUT)/win64/libgxpc.a
	$(WINCC) $(LDFLAGS) $^ -lm -o $(OUT)/win64/request-dispatch.exe
	$(WINE) $(OUT)/win64/request-dispatch.exe
-include $(OUT)/host/request_dispatch.d $(OUT)/win64/request_dispatch.d

# Prepared private archive plus independent, original EUR bytes.
RESOURCE_DIR ?= build/replay/native/build
.PHONY: test-resources test-resources-windows
test-resources: $(OUT)/host/resource-eur
	cd "$(RESOURCE_DIR)" && "$(abspath $<)" "$(abspath $(ROM))" "$(abspath build/duel-records.bin)" "$(abspath build/pc-scripts.bin)"
test-resources-windows: $(OUT)/win64/resource-eur.exe
	cd "$(RESOURCE_DIR)" && $(WINE) "$(abspath $<)" "Z:$(abspath $(ROM))" "Z:$(abspath build/duel-records.bin)" "Z:$(abspath build/pc-scripts.bin)"
$(OUT)/host/resource-eur: $(OUT)/host/map_replay.o $(OUT)/host/room_replay.o
$(OUT)/win64/resource-eur.exe: $(OUT)/win64/map_replay.o $(OUT)/win64/room_replay.o
-include $(OUT)/host/room_replay.d $(OUT)/win64/room_replay.d
-include $(OUT)/host/map_replay.d $(OUT)/win64/map_replay.d
$(OUT)/host/resource-eur: $(OUT)/host/resource_eur.o $(OUT)/host/resource_tables.o $(OUT)/host/frame_vram_test.o $(OUT)/host/gfd.o $(OUT)/host/g3_test.o $(OUT)/host/libgxpc.a
	$(CC) $(LDFLAGS) $^ -lm -o $@
$(OUT)/win64/resource-eur.exe: $(OUT)/win64/resource_eur.o $(OUT)/win64/resource_tables.o $(OUT)/win64/frame_vram_test.o $(OUT)/win64/gfd.o $(OUT)/win64/g3_test.o $(OUT)/win64/libgxpc.a
	$(WINCC) $(LDFLAGS) $^ -lm -o $@
-include $(foreach target,host win64,$(addprefix $(OUT)/$(target)/,resource_eur.d resource_tables.d frame_vram_test.d gfd.d g3_test.d))

# The comparison writes only to OUT. Its reference and starting state are private.
SHUFFLE_LOG ?= build/queue-eur.log
SHUFFLE_SETUP ?= $(RESOURCE_DIR)/duel-start.bin
.PHONY: test-entry test-entry-windows
test-entry: $(OUT)/host/resource-eur
	cd "$(RESOURCE_DIR)" && "$(abspath $<)" "$(abspath $(ROM))" "$(abspath build/duel-records.bin)" "$(abspath build/pc-scripts.bin)" "$(abspath $(SHUFFLE_SETUP))"
test-entry-windows: $(OUT)/win64/resource-eur.exe
	cd "$(RESOURCE_DIR)" && $(WINE) "$(abspath $<)" "Z:$(abspath $(ROM))" "Z:$(abspath build/duel-records.bin)" "Z:$(abspath build/pc-scripts.bin)" "Z:$(abspath $(SHUFFLE_SETUP))"


.PHONY: test-shuffle
test-shuffle: $(OUT)/host/first-shuffle $(OUT)/win64/first-shuffle.exe
	python3 -B tests/check_shuffle.py "$(SHUFFLE_LOG)" --direct "$(OUT)" "$(SHUFFLE_SETUP)"
$(OUT)/host/first-shuffle: $(OUT)/host/first_shuffle.o $(OUT)/host/libgxpc.a
	$(CC) $(LDFLAGS) $^ -lm -o $@
$(OUT)/win64/first-shuffle.exe: $(OUT)/win64/first_shuffle.o $(OUT)/win64/libgxpc.a
	$(WINCC) $(LDFLAGS) $^ -lm -o $@
-include $(OUT)/host/first_shuffle.d $(OUT)/win64/first_shuffle.d

.PHONY: duel-windows
duel-windows: $(OUT)/win64/gx-duel.exe
$(OUT)/win64/gx-duel.exe: $(OUT)/win64/duel_window.o $(OUT)/win64/effect_output.o $(OUT)/win64/libgxpc.a
	$(WINCC) $(LDFLAGS) $^ -lm -luser32 -lgdi32 -lwinmm -o $@
-include $(OUT)/win64/duel_window.d
-include $(OUT)/win64/effect_output.d

.PHONY: test-window-keys
$(OUT)/win64/window-keys.exe: tests/window_keys.c
	@mkdir -p $(@D)
	$(WINCC) $(CFLAGS) $< -luser32 -o $@
test-window-keys: $(OUT)/win64/window-keys.exe $(OUT)/win64/gx-duel.exe
	cd "$(RESOURCE_DIR)" && $(WINE) "$(abspath $<)" "Z:$(abspath $(OUT)/win64/gx-duel.exe)" "Z:$(abspath $(ROM))" "Z:$(abspath build/duel-records.bin)" "Z:$(abspath build/pc-scripts.bin)" "Z:$(abspath $(SHUFFLE_SETUP))"

$(foreach t,host win64,$(addprefix $(OUT)/$(t)/,Ov000_CmdGetFirstSpirit.o Ov000_CmdGetSelResult.o Ov000_CmdGetWriteError.o Ov000_CmdGotoNextDay.o Ov000_CmdInitTarget.o Ov000_CmdPlayLastBGM.o Ov000_CmdRetBg.o Ov000_CmdSetBgNow.o Ov000_CmdSetBgRoomBtm.o Ov000_CmdSetBrightWait.o Ov000_CmdStopBGM.o Ov000_CmdStopMapBGM.o Ov000_CmdWaitBg.o Ov000_CmdWaitMoveToStructure.o Ov000_CmdWaitSelect.o Ov000_CmdWaitText.o Ov000_CmdWaitWipe.o Ov000_CmdWinWait.o Ov002_AiAcceptAnyCostDownDiscard.o Ov002_CanTributeAllOrUseCopyEffect.o Ov002_IsFaceUpEffectMonster.o VEC_CrossProduct.legacy.o activate/Ov002_CanActivateAWingbeatOfGiantDragon.o activate/Ov002_CanActivateCard7.o activate/Ov002_CanActivateDDTrapHole.o activate/func_ov002_02203558.o activate/func_ov002_02206050.o activate/func_ov002_0220c4e8.o activate/func_ov002_0223bdb8.o fits/func_ov002_021f33c8.o resolve/func_ov002_02223d48.o)): CFLAGS += -Wno-unused-parameter

$(foreach t,host win64,$(addprefix $(OUT)/$(t)/,GraphicsFile_GetBackgroundTiles.o GraphicsFile_GetPaletteSize.o GraphicsFile_GetSpriteTiles.o)): CFLAGS += -Wno-multichar

$(foreach t,host win64,$(addprefix $(OUT)/$(t)/,Ov002_CommandHighlightCard.o Ov002_CountInGraveByType.o Ov002_CountInHandByType.o Ov002_CountTrapsInGraveByIcon.o Ov002_FindInHand.o Ov002_FindInRemoved.o activate/Ov002_CanActivateLastTurn.o activate/func_ov002_0220aad0.o)): CFLAGS += -Wno-sign-compare

$(foreach t,host win64,$(addprefix $(OUT)/$(t)/,oam.o)): CFLAGS += -Wno-missing-braces
