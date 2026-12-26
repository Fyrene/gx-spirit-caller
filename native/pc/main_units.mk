# Original units used by main phase selection and attack eligibility.
main_units :=
main_units += Card_IsSpecialSummonOnly
main_units += Ov002_CanChangeBattlePosition
main_units += Ov002_CanFlipSummon
main_units += Ov002_CanStillEnterBattlePhase
main_units += Ov002_CountMonstersByFaceAndPosition
main_units += Ov002_CountTributesForSummon
main_units += Ov002_CountsAsTwoTributes
main_units += Ov002_IsSpellTrapSetBlocked
main_units += func_0202f1d8
main_units += func_0202f59c
main_units += func_020305d8
main_units += func_020317c0
main_units += func_02031838
main_units += func_ov002_021b359c
main_units += func_ov002_021bd200
main_units += func_ov002_021be2d8
main_units += func_ov002_021c031c
main_units += func_ov002_021c9c48
main_units += func_ov002_021c9c94
main_units += func_ov002_021c9e14
main_units += func_ov002_021c9fc4
main_units += func_ov002_021fd584
main_units += func_ov002_021fd668
main_units += func_ov002_021fd74c
main_units += func_ov002_02258690
main_units += func_ov002_022589c0
main_units += func_ov002_02258d4c
main_units += func_ov002_02259f98
main_units += func_ov002_0225a098
main_units += func_ov002_0225a0e0
main_units += func_ov002_0226e918
main_units += func_ov002_0226e9ac
main_units += func_ov002_0226e9fc
main_units += func_ov002_0226ea7c
main_units += func_ov002_0226eb48
main_units += func_ov002_0226eb5c
main_pc := main_phase zone_actions attack_target direct_attack tribute_checks
main_units += func_020300bc
main_pc += activation
main_units += Ov002_CanActivateLastWill func_ov002_02203580
main_units += func_ov002_021e8a18 func_ov002_021c1ef0
main_pc += card_action duel_trigger
main_units += func_ov002_021b141c links/place_spell func_ov002_02254a2c
main_units += links/activate_reaction links/field_spell
main_units += Ov002_QueuePlaceSpellOrTrap
main_units += Ov002_AllowsDuplicateTrigger
main_units += Ov002_CardWordsEqual Ov002_RemoveCardAt Ov002_RemoveDeckCardByWord
main_units += func_ov002_021ba524 func_ov002_021c2bd4 func_ov002_021c3150 func_ov002_021c37f4
main_units += func_ov002_021b1e80 func_ov002_021ba9e8 func_ov002_021b1d84
main_units += func_ov002_021b21e8 func_ov002_021b212c func_ov002_021b2094
main_units += func_ov002_021c2b4c func_ov002_021c30bc func_ov002_021b0c04
main_units += func_ov002_021b1f20 Ov002_InitSpellOrTrapSlot.legacy_sp3
main_pc += free_node detach_copy
main_pc += board_message board_request board_position
main_pc += board_effects
main_units += func_02031208 func_ov002_021e35ac func_ov002_021e36b8 func_ov002_02245100
main_units += func_ov002_02257c88 func_ov002_02257cdc func_ov002_0223fd2c
main_units += links/target_write Ov002_AddTarget func_ov002_021d86fc
main_pc += chain
main_units += func_ov002_0229a060 data_ov002_022ca370
main_pc += field_entry
main_units += func_ov002_022a51cc data_ov002_022cbe28
main_pc += material_override
main_pc += field_draw
main_units += func_ov002_021d677c func_ov002_02245cc8 func_ov002_02245f18
main_pc += chain_response

main_pc += resolve_chain target_check
main_units += func_ov002_0226af38 Ov002_MatchesArchfiendDieRoll Ov002_QueueFlipCard Ov002_QueueWait
main_units += func_ov002_021b0c54 func_ov002_021e2e38 func_ov002_021e381c func_ov002_021fd928
main_units += func_ov002_0223e080 func_ov002_02256f38 func_ov002_0226b258
main_units += func_ov002_0220eb00 func_ov002_021b4270 Card_IsNormalMonster func_ov002_0226ad5c
main_units += Ov002_DealEffectDamage
main_pc += life_effect
main_units += Ov002_AddToActiveCardCounters Ov002_SetActiveCardFlag5 Ov002_PlaceCardAt
main_units += Ov002_AddToGrave Ov002_AddToRemoved Ov002_InitMonsterSlot
main_units += Ov002_PutOnTopOfDeck func_ov002_021b27a4
main_pc += life_hud
main_pc += script_player
main_pc += script_slots
main_pc += frame_clock
main_pc += keyboard
main_pc += card_text card_page card_init
main_pc += card_selection
main_pc += script_request script_shared card_focus card_focus_update
main_pc += board_storage
main_pc += deck_write
main_pc += script_owner script_frame
main_pc += script_lifecycle script_sprites
main_units += func_02021c28
main_pc += layers link_mode
main_pc += screen_busy
main_pc += queue_copy
main_pc += command_transport trigger_insert trigger_promote
main_pc += hand_write
main_units += func_ov002_021ba38c
main_pc += slot_counter
main_pc += target_filter zone_context hand_departure
main_pc += spell_immunity
main_pc += prompt_text

# Overlay 18, without the historical generated compatibility header in game/.
title_units := title/Ov018_Rgb555ToHsv Ov018_HsvToRgb555 Ov018_BrightenColours Ov018_DarkenColours
title_units += gOv018_ContinueWidths gOv018_NewGameWidths
title_units += gOv018_SelectedContinueWidths gOv018_SelectedNewGameWidths
title_units += title/ov018_title title/title_files Ov018_RunTitleScene gOv018_TitleSteps gOv018_BgFiles
main_pc += $(title_units)
vpath Ov018_%.c ../src/overlay018
vpath gOv018_%.c ../src/overlay018
$(foreach t,host win64,$(addprefix $(OUT)/$(t)/,$(addsuffix .o,$(title_units)))): CPPFLAGS += -iquote ../include

# Typed EUR save blocks and exclusive host device.
main_pc += save/backup save/game_save save/pack save/match data_020c3f94
main_pc += MATHi_CRC32InitTableRev.legacy MATHi_CRC32UpdateRev.legacy
vpath data_020c3f94.c ../src/main/data
main_pc += save/story Ov000_HasTextLeft Ov000_CmdGetWriteError
main_pc += Ov000_CmdSetFold
main_pc += save/mail

# Overlay 12 shares the story interpreter, cells and display banks with the map.
vpath Ov012_%.c ../src/overlay012
vpath gOv012_%.c ../src/overlay012
main_pc += ov012_room room_paths Ov012_FadeOut Ov012_FinishRoom Ov012_OnVBlank Ov012_RunRoomScene
main_pc += gOv012_ButtonAnimations gOv012_ButtonCallbacks gOv012_ButtonPositions gOv012_ButtonSizes
main_pc += gOv012_CameraPoints gOv012_MapPicturePaths gOv012_NextObjects gOv012_ObjectMenus
main_pc += gOv012_OutlinePositions gOv012_RoomFiles gOv012_RoomSteps
main_pc += FX_Atan2.legacy data_020c2f80 SysWork_CanSleep
main_pc += Ov000_ApplyCameraAngles Ov000_ChooseCamera Ov000_FindCameraAngles Ov000_InitCamera
main_pc += Ov000_SetCameraAngles Ov000_SetCameraCallback Ov000_SetCameraMode Ov000_SetCameraPosition
main_pc += Ov000_SetCameraTarget Ov000_SetCameraView Ov000_StartCameraMove Ov000_StepCameraMove
main_pc += Ov000_GetMenuPhase Ov000_SetMenuChoice Ov000_StopEffect
main_pc += func_ov000_021aaec4 func_ov000_021aaeb8 func_ov000_021aaea0 func_ov000_021af3d0
$(OUT)/host/Ov000_StopEffect.o $(OUT)/win64/Ov000_StopEffect.o: CPPFLAGS += -include pc/game/ov000_story.h -include pc/display_regs.h
main_pc += Ov000_CmdWindow Ov000_CmdWinWait Ov000_CmdPlaySE Ov000_CmdStopSE
main_pc += Ov000_CmdMoveToStructure Ov000_CmdWaitMoveToStructure Ov000_CmdStopMapWin
main_pc += SysWork_ClearField0x810
main_pc += effect_audio
main_pc += save/starter data_020c59c4
vpath data_020c59c4.c ../src/main/data
