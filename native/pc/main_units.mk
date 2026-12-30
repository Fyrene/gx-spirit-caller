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
main_units += Card_IsThreePartMonsterGroup
main_units += Card_SetPasswordMark
main_units += Card_IsInSet1AD6_1AD7_1AD8
main_units += Card_CanBeNormalSummoned
main_units += Card_IsBackRowSettableMonster
main_units += Card_GetCardNeededForSummon
main_units += Ov002_CountFaceUpMonstersLinkedToId
main_units += Ov002_HasNoLightDarkOrWindMonsterFaceUp
main_units += Ov002_HasAttackOption
main_units += Ov002_CanAttackDirectlyWithoutBlockers
main_units += Ov002_CanSetSpellOrTrap
main_units += Ov002_CanSetMonster
main_units += Ov002_IsNormalSummonAllowed
main_units += Ov002_CanPlayerFlipSummon
main_units += Ov002_CanUseFaceUpSlotById
main_units += Ov002_CanPlaySetSlotById
main_units += Ov002_CanPlayHandCardById
main_units += Ov002_GetHandActionMask
main_units += Ov002_GetMonsterActionMask
main_units += Ov002_GetSpellTrapActionMask
main_units += Ov002_IsBattlePhaseAllowed
main_units += Ov002_IsBattlePhaseSkipped
main_units += Ov002_CanFinishAttacking
main_units += Ov002_HasAlternativeSummonTribute
main_units += Ov002_CanUseElementalHeroNecroshade
main_units += Ov002_CanUseAncientGearCastle
main_units += Ov002_CanUseBigEvolutionPill
main_units += Ov002_GetNormalSummonOrSetMask
main_units += Ov002_GetNormalSummonOrSetMaskByMode
main_pc := main_phase zone_actions attack_target direct_attack tribute_checks
main_units += Card_GetSpecialSummonOnlyKind
main_pc += activation
main_units += Ov002_CanActivateLastWill Ov002_CanActivateSelfTributeOrMarkedRecovery
main_units += Ov002_FitsSlotEquipTarget Ov002_CanTargetSlot
main_pc += card_action duel_trigger
main_units += Ov002_RunSelectedAction links/place_spell Ov002_PayChainEnergyCost
main_units += links/activate_reaction links/field_spell
main_units += Ov002_QueuePlaceSpellOrTrap
main_units += Ov002_AllowsDuplicateTrigger
main_units += Ov002_CardWordsEqual Ov002_RemoveCardAt Ov002_RemoveDeckCardByWord
main_units += Ov002_RemoveExtraDeckCardByWord Ov002_RemoveLastGraveCardByWord Ov002_RemoveRemovedCardByWord Ov002_RemoveFromHand
main_units += Ov002_RemoveLinksFromSlot Ov002_ClearSlotAndEffects Ov002_DeleteEffectNode
main_units += Ov002_RemoveEffectsByPairAndValue Ov002_RemoveEffectsById Ov002_ClearSlotEffectChain
main_units += Ov002_RemoveGraveCardAt Ov002_DeleteRemovedCardAt Ov002_AddToDuelRecord
main_units += Ov002_AppendSlotEffect Ov002_InitSpellOrTrapSlot.legacy_sp3
main_pc += free_node detach_copy
main_pc += board_message board_request board_position
main_pc += board_effects
main_units += Card_TracksSpellActivation Ov002_ShouldShowChainActivation Ov002_CanReplyToChainLink Ov002_SendLinkEvents
main_units += func_ov002_02257c88 func_ov002_02257cdc Ov002_ChooseOpponent
main_units += links/target_write Ov002_AddTarget Ov002_QueueShowTarget
main_pc += chain
main_units += Ov002_IsCurrentSpiritCard gOv002_SpiritCardIds
main_pc += field_entry
main_units += Ov002_HideDuelStatus gOv002_BannerPictureNames
main_pc += material_override
main_pc += field_draw
main_units += Ov002_QueueFlipCardForActivation Ov002_IsChainReplyException Ov002_HasChainReply
main_pc += chain_response

main_pc += resolve_chain target_check
main_units += Ov002_RequestRandomDiscard Ov002_MatchesArchfiendDieRoll Ov002_QueueFlipCard Ov002_QueueWait
main_units += Ov002_RecordSpellTrapActivation Ov002_IsRemoteEffect Ov002_ShouldSendToGraveAfterChain Ov002_CanResolveLink
main_units += Ov002_RefreshMovedTargetSlot Ov002_ApplyRoyalWritOfTaxation Ov002_RequestDieRoll
main_units += Ov002_ComputeEffectLifePointChanges Ov002_SumSlotEffectValues Card_IsNormalMonster Ov002_RequestDiscard
main_units += Ov002_DealEffectDamage
main_pc += life_effect
main_units += Ov002_AddToActiveCardCounters Ov002_SetActiveCardFlag5 Ov002_PlaceCardAt
main_units += Ov002_AddToGrave Ov002_AddToRemoved Ov002_InitMonsterSlot
main_units += Ov002_PutOnTopOfDeck Ov002_ClearCopyKindThreeEffects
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
main_units += Script_ReturnOneStub
main_pc += layers link_mode
main_pc += screen_busy
main_pc += queue_copy
main_pc += command_transport trigger_insert trigger_promote
main_pc += hand_write
main_units += Ov002_TakeDeckCardAt
main_pc += slot_counter
main_pc += target_filter zone_context hand_departure
main_pc += spell_immunity
main_pc += prompt_text

# Overlay 18, without the historical generated compatibility header in game/.
title_units := title/Ov018_Rgb555ToHsv Ov018_HsvToRgb555 Ov018_BrightenColours Ov018_DarkenColours
title_units += gOv018_ContinueWidths gOv018_NewGameWidths
title_units += gOv018_SelectedContinueWidths gOv018_SelectedNewGameWidths
title_units += title/ov018_title title/title_files Ov018_RunTitleScene gOv018_TitleSteps gOv018_BgFiles
title_units += Scene_ReturnOne title/ov001_logos
main_pc += $(title_units)
vpath Ov018_%.c ../src/overlay018
vpath gOv018_%.c ../src/overlay018
$(foreach t,host win64,$(addprefix $(OUT)/$(t)/,$(addsuffix .o,$(title_units)))): CPPFLAGS += -iquote ../include

# Typed EUR save blocks and exclusive host device.
main_pc += save/backup save/game_save save/pack save/match gSaveHeaderMagic
main_pc += MATHi_CRC32InitTableRev.legacy MATHi_CRC32UpdateRev.legacy
vpath gSaveHeaderMagic.c ../src/main/data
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
main_pc += FX_Atan2.legacy gAtanTable SysWork_CanSleep
main_pc += Ov000_ApplyCameraAngles Ov000_ChooseCamera Ov000_FindCameraAngles Ov000_InitCamera
main_pc += Ov000_SetCameraAngles Ov000_SetCameraCallback Ov000_SetCameraMode Ov000_SetCameraPosition
main_pc += Ov000_SetCameraTarget Ov000_SetCameraView Ov000_StartCameraMove Ov000_StepCameraMove
main_pc += Ov000_GetMenuPhase Ov000_SetMenuChoice Ov000_StopEffect
main_pc += Ov000_ResetOwnerAndFreePath Ov000_ResetPathOwner Ov000_ClearPathOwnerState Ov000_SetWindowFlag13
$(OUT)/host/Ov000_StopEffect.o $(OUT)/win64/Ov000_StopEffect.o: CPPFLAGS += -include pc/game/ov000_story.h -include pc/display_regs.h
main_pc += Ov000_CmdWindow Ov000_CmdWinWait Ov000_CmdPlaySE Ov000_CmdStopSE
main_pc += Ov000_CmdMoveToStructure Ov000_CmdWaitMoveToStructure Ov000_CmdStopMapWin
main_pc += SysWork_ClearField0x810
main_pc += effect_audio audio_random
main_units += NNSi_SndFaderUpdate NNSi_SndFaderIsFinished
main_units += NNSi_SndFaderGet NNSi_SndFaderSet.legacy_sp3
main_units += SND_CalcChannelVolume.legacy_sp3 gSndVolumeTenthDb gSndTenthDbVolumeTable
main_units += Sound_FadeGlobalVolume Sound_SetFaderValue Sound_StartLinearRamp Sound_StepLinearRamp Sound_StartRamp Sound_StartShortRamp Sound_StepTrackFade
main_units += Sound_SetRandomSeed Sound_GetRandomValue Sound_GetRandomBelow Sound_SetTrackParam25 Sound_SetTrackParam26
main_units += Sound_UpdatePlaybackThunk Sound_StopCaptureEffect Sound_GetPendingWork
main_pc += save/starter gDefaultDeckPath
vpath gDefaultDeckPath.c ../src/main/data
main_pc += save/owner save/reset SysWork_Init
main_pc += save/guest
main_pc += Scene_LeaveTitle Scene_StartNewGame
main_pc += Ov000_CmdPlayBGM Ov000_CmdStopBGM
main_pc += Ov000_CmdSetBg Ov000_CmdSetBgImm Ov000_CmdWipe Ov000_CmdWaitWipe
main_pc += Ov000_CmdWaitBg Ov000_CmdSetTimeMin Ov000_CmdSetDuelType Ov000_CmdInitTarget
main_pc += SysWork_SetTimeSlot
main_pc += Ov000_CmdWaitTime Ov000_CmdGetFirstSpirit Ov000_CmdWinWave Ov000_StartWindowWave
main_pc += Ov000_CmdMapWarp Ov000_CmdPlayLastBGM Ov000_CmdAddTime
main_pc += Ov000_CmdRetBg Ov000_CmdSetBgNow Scene_GetDefaultBgVariant Ov000_CmdSetBgRoomBtm
main_pc += Ov000_CmdGotoNextDay SysWork_AddDays SysWork_ResetShipPoints
main_pc += day/func_02013a38 day/SysWork_StartNewDay day/Pack_UpdateState day/Pack_DrawRarities
main_pc += day/PackShop_GetPacksOnSale day/PackShop_PlanDelivery day/PackShop_TakeDelivery day/PackShop_SellSome
main_pc += Ov000_CmdSetBright Ov000_CmdSetBrightWait Ov000_CmdStopMapBGM Ov000_CmdSetBlackRoom
main_pc += Ov000_RemoveBrightPlanes Ov000_StartWipe Ov000_IsWipeDone gOv000_WipeFiles story_files
main_pc += Ov000_SetAcademyBackground Ov000_FindAcademyPlace
$(OUT)/host/Ov000_StartWipe.o $(OUT)/win64/Ov000_StartWipe.o: CPPFLAGS += -include pc/game/ov000_story.h -include pc/display_regs.h
$(foreach t,host win64,$(addprefix $(OUT)/$(t)/,Ov000_SetAcademyBackground.o Ov000_FindAcademyPlace.o story_files.o)): CPPFLAGS += -iquote pc/academy
include pc/academy/units.mk
main_pc += shop/catalog shop/Pack_ListCards gPackTextPathFormat
vpath gPackTextPathFormat.c ../src/main/data
include pc/shop/units.mk

# Whole units from overlays 5 and 14. Private copies only for host ABI and diagnostics.
keyboard_units := Ov005_CloseKeyboard Ov005_DrawKeys Ov005_EraseLetter Ov005_FinishKeyboard
keyboard_units += Ov005_GetPageLetters Ov005_GetWidthBefore Ov005_InitKeyboard Ov005_IsTextEntered
keyboard_units += Ov005_MakeKanjiPage Ov005_OpenKeyboard Ov005_PressButton Ov005_PressKey
keyboard_units += Ov005_RunKeyboard Ov005_RunKeyboardScene Ov005_SetKeyboardFontMemory
keyboard_units += Ov005_SetKeyboardText Ov005_TrimText Ov005_UpdateDialog Ov005_UpdateKeyboard
keyboard_units += Ov005_AddDialogSprites gOv005_JapaneseLetters gOv005_KanaOfKeys
keyboard_units += gOv005_KanjiPageEdge gOv005_KanjiRanges creation/gOv005_KeyboardButtons gOv005_KeyboardState
keyboard_units += Ov005_SetUpKeyScrollBar Ov005_UpdateScrollBar gOv005_KeyScrollBarAreas gOv005_ScrollBar
keyboard_units += creation/Ov005_ClearScrollBar creation/Ov005_CloseDialog creation/Ov005_DrawKeyboardText
keyboard_units += creation/Ov005_IsReleaseInRect creation/Ov005_IsTouchInRect creation/Ov005_IsTextAllowed
keyboard_units += creation/Ov005_LoadKeyboardGraphics creation/Ov005_OpenDialog creation/Ov005_PulseColours
keyboard_units += creation/Ov005_AddKeyboardSprites creation/Ov005_ReadKeyboardInput creation/gOv005_KeyboardColours

creation_units := Ov014_AddDialogSprites creation/Ov014_AddPlayerSprites Ov014_FinishCharaMake Ov014_FinishMenu
creation_units += Ov014_FreePlayerSprites Ov014_GetLooks Ov014_InitMenu creation/Ov014_InitPlayer
creation_units += Ov014_LoadFace Ov014_LoadHair Ov014_OpenDialog Ov014_RunCharaMakeScene
creation_units += Ov014_SendPlayerPalettes Ov014_UpdateCharaMake Ov014_UpdateDialog Ov014_UpdatePlayer
creation_units += gOv014_CharaMakeSteps gOv014_Menu creation/avatar gOv014_Player
keyboard_units += creation/keyboard Ov005_GetScrollThumbPosition gOv005_KeyboardSteps
keyboard_units += gOv005_LetterAt gOv005_LetterDollar gOv005_LetterSpace gOv005_LetterZ
keyboard_units += gOv005_LetterZero gOv005_TextBack
vpath gOv005_%.c ../src/overlay005/data
creation_units += creation/Ov014_CloseDialog creation/Ov014_PulseColours creation/ov014_menu creation/Ov014_InitCharaMake

vpath Ov005_%.c ../src/overlay005
vpath gOv005_%.c ../src/overlay005
vpath Ov014_%.c ../src/overlay014
vpath gOv014_%.c ../src/overlay014
main_pc += $(creation_units) $(keyboard_units)
creation_objects = $(foreach t,host win64,$(addprefix $(OUT)/$(t)/,$(addsuffix .o,$(1))))
$(call creation_objects,$(keyboard_units)): CPPFLAGS += -iquote ../include -include game/ov005_local.h -include pc/display_regs.h
$(call creation_objects,$(creation_units)): CPPFLAGS += -iquote pc/creation -include pc/creation/game/ov014_core.h -include pc/display_regs.h

tree_units := list/owner Ov005_ClearTree Ov005_SetTreeFile Ov005_LoadTree Ov005_MakeFlatTree
tree_units += Ov005_FreeTree Ov005_GetTreeItemCount Ov005_SetItemValue Ov005_GetItemGroup
tree_units += Ov005_GetItemValue Ov005_GetItemParent Ov005_GetItemState Ov005_SetItemState
tree_units += Ov005_ClearItemState Ov005_CountShownItems Ov005_GetFirstChild Ov005_GetNextChild Ov005_GetChildCount
tree_units += gOv005_TreeList list/Ov005_InitTreeList list/Ov005_GetRowHeight Ov005_FreeTreeList
tree_units += Ov005_ClearTreeListPage Ov005_ClearLines Ov005_ClearLinesWrapped Ov005_ForgetDrawnRows
tree_units += Ov005_ReadTreeRows Ov005_WriteTreeListMap Ov005_GetVisibleRowCount Ov005_FindItemRow
tree_units += Ov005_SetTreeListPosition Ov005_GetTreeListPosition Ov005_GetItemInRow Ov005_SetTouchCallback
tree_units += Ov005_ScrollTreeListDown Ov005_ScrollTreeListUp Ov005_SendTreeListScroll
tree_units += list/Ov005_SetTreeListIcons list/Ov005_UpdateTreeList
tree_units += list/Ov005_DrawTreeList gOv005_JapaneseEllipsis
tree_units += list/mail
vpath Ov015_%.c ../src/overlay015
vpath gOv015_%.c ../src/overlay015
tree_units += list/message gOv015_ScrollBar Ov015_ClearScrollBar Ov015_PlaceScrollBarPart
tree_units += Ov015_GetScrollMin Ov015_GetScrollMax Ov015_SetScrollPage Ov015_SetScrollRange
tree_units += Ov015_SetScrollValue Ov015_GetScrollValue Ov015_CanScroll Ov015_ClearMap
tree_units += Ov015_GetLayerTiles Ov015_GetLayerMap Ov015_ClearTiles Ov015_WriteMap
tree_units += Ov005_UpdateScrollBar Ov015_UpdateScrollBar list/Ov015_AddScrollBarSprite
tree_units += list/Ov015_SetScrollBarCells
tree_units += list/scene list/Ov015_InitCursor list/Ov015_UpdateCursor list/Ov015_SetButtonCells
tree_units += list/Ov015_AddButtonSprite Ov015_ClearButton Ov015_SetButtonArea Ov015_SetButtonKind
tree_units += Ov015_SetButtonCallback Ov015_UpdateButton Ov015_IsButtonDown Ov015_SetCursorArea
tree_units += Ov015_SetCursorRange Ov015_SetCursorRow Ov015_MoveCursorUp Ov015_MoveCursorDown
tree_units += Ov015_LoadBackground Ov015_DrawTitle gOv015_MailSteps gOv015_BackgroundFiles
main_pc += $(tree_units)
$(call creation_objects,$(tree_units)): CPPFLAGS += -iquote pc/list -include game/ov005_local.h -include pc/display_regs.h

vpath Ov010_%.c ../src/overlay010
vpath gOv010_%.c ../src/overlay010
lesson_units := academy/lessons/ov010_scene academy/lessons/ov010_puzzles academy/lessons/ov010_tutorial
lesson_units += academy/lessons/Ov010_UnpackCardPicture Ov010_RunTutorialScene Ov010_RunPuzzleScene
lesson_units += gOv010_TutorialSteps gOv010_PuzzleSteps gOv010_CardSprites gOv010_TutorialFiles
lesson_units += Ov010_ShowCard Ov010_AddCardSprites
main_pc += $(lesson_units) Duel_SetUpPuzzle GXx_GetMasterBrightness_.legacy
$(call creation_objects,$(lesson_units)): CPPFLAGS += -iquote pc/academy/lessons -iquote pc/list -include game/ov005_local.h -include pc/display_regs.h

vpath Ov019_%.c ../src/overlay019
vpath gOv019_%.c ../src/overlay019
pda_units := pda/storage
pda_units += Ov019_AddButtonSprite Ov019_AddDialogSprites pda/Ov019_AddListSprites
pda_units += Ov019_AddNumberSprite pda/Ov019_AddPortraitSprites pda/Ov019_AddSprite
pda_units += Ov019_AddSpriteAt Ov019_AddTextSprites Ov019_CanListDuelist
pda_units += Ov019_CloseDialog Ov019_CollectDuelists Ov019_DoListAction
pda_units += Ov019_DrawInfo pda/Ov019_DrawListRow Ov019_DrawNumber
pda_units += Ov019_DrawSpriteText Ov019_FinishDuelistList Ov019_FreeListSprites
pda_units += Ov019_FreePortraits Ov019_GetPortrait Ov019_GetTouchedRow
pda_units += pda/Ov019_HasSpirit pda/Ov019_InitDuelistList Ov019_InitInfo
pda_units += pda/Ov019_InitList Ov019_IsReleaseInRect Ov019_IsTouchInRect
pda_units += pda/Ov019_LoadPortraits Ov019_OpenDialog Ov019_ReadListInput
pda_units += Ov019_RunDuelistListScene Ov019_SendPortraitPalettes Ov019_SetScrollBar
pda_units += Ov019_ShowTiles Ov019_UpdateDialog Ov019_UpdateDuelistList
pda_units += Ov019_UpdateInfo Ov019_UpdateList gOv019_BackButton
pda_units += gOv019_DuelistListSteps gOv019_FloatOffsets gOv019_Info
pda_units += gOv019_List gOv019_SceneState gOv019_ScrollBarAreas
main_pc += $(pda_units)
$(call creation_objects,$(pda_units)): CPPFLAGS += -iquote pc/pda -include pc/list/game/ov005_local.h -include pc/display_regs.h

vpath Ov017_%.c ../src/overlay017
vpath gOv017_%.c ../src/overlay017
closet_units := closet/storage
closet_units += Ov017_AddButtonSprite Ov017_AddDialogSprites closet/Ov017_AddListSprites
closet_units += closet/Ov017_AddMenuSprites closet/Ov017_AddNumberSprites Ov017_AddPlayTimeSprites
closet_units += closet/Ov017_AddSprite Ov017_AddSpriteAt Ov017_AddTextSprites
closet_units += Ov017_CloseDialog closet/Ov017_CloseList Ov017_CountBits
closet_units += Ov017_DrawSpiritEffect Ov017_DrawSpriteText Ov017_DrawTitle
closet_units += Ov017_FinishCloset Ov017_FreeMenuSprites Ov017_GetChoiceName
closet_units += Ov017_GetTouchedRow closet/Ov017_HideEffectWindow closet/Ov017_InitCloset
closet_units += closet/Ov017_InitMenu Ov017_IsReleaseInRect Ov017_IsTouchInRect
closet_units += Ov017_LoadClothes Ov017_LoadDisk closet/Ov017_LoadSpirit
closet_units += Ov017_OpenDialog closet/Ov017_OpenList Ov017_PressListButton
closet_units += Ov017_PressMenuButton closet/Ov017_ReadMenuInput Ov017_RestoreChoice
closet_units += Ov017_RunClosetScene Ov017_SendPlayerPalettes Ov017_SetScrollBar
closet_units += closet/Ov017_ShowEffectWindow closet/Ov017_ShowStatus closet/Ov017_TryChoice
closet_units += Ov017_UpdateCloset Ov017_UpdateDialog Ov017_UpdateList
closet_units += Ov017_UpdateMenu gOv017_BackButton gOv017_ChoiceName
closet_units += gOv017_ClosetSteps gOv017_ClothesButton gOv017_FloatOffsets
closet_units += gOv017_ListOkButton gOv017_ListSpiritCards gOv017_NcerPath
closet_units += gOv017_SceneState gOv017_ScrollBarAreas gOv017_SpiritButton
closet_units += gOv017_StatusSpiritCards closet/ov017_player
main_pc += $(closet_units) Card_HasDuelUseMark
$(call creation_objects,$(closet_units)): CPPFLAGS += -iquote pc/closet -include pc/list/game/ov005_local.h -include pc/display_regs.h

vpath Ov006_%.c ../src/overlay006
deck_units := Ov006_ClearList Ov006_FillTrunk Ov006_CompareEntries Ov006_MoveCards
deck_units += deck/Ov006_AddDeckToTrunk deck/Ov006_TakeDeckFromTrunk
deck_units += deck/Ov006_CountSameCards deck/Ov006_PackDeck
main_pc += $(deck_units)
$(call creation_objects,$(deck_units)): CPPFLAGS += -iquote pc/deck
vpath gOv006_%.c ../src/overlay006
deck_sort := deck/store deck/Ov006_ChooseSortKeys deck/Ov006_SetSortOrder
deck_sort += deck/Ov006_LoadCardLimits deck/Ov006_SetFilter deck/Ov006_GetFilter
deck_sort += deck/Ov006_LoadGenres deck/Ov006_FreeGenres deck/Ov006_HasGenre
deck_sort += deck/Ov006_GetLetterSection deck/Ov006_GetPointsSection
deck_sort += deck/Ov006_FilterList deck/Ov006_PassesFilters deck/Ov006_IndexSections
deck_sort += Ov006_CompareCards deck/Ov006_CompareCardsKnownFirst Ov006_CompareLetters
deck_sort += Ov006_ComparePointsToRange Ov006_CopyList Ov006_FreeReadings
deck_sort += Ov006_GetReading deck/Ov006_LoadReadings Ov006_RebuildList Ov006_RebuildLists
deck_sort += gOv006_AsciiSections gOv006_AttributeOrder gOv006_PointsSections
deck_sort += gOv006_SpellOrder gOv006_SpellSections gOv006_TrapOrder gOv006_TrapSections gOv006_TypeOrder
main_pc += $(deck_sort) Card_IsNew Card_HasListMark Runtime_SortArray
main_pc += Card_SetListMark Card_HasPackMark
$(call creation_objects,$(deck_sort)): CPPFLAGS += -iquote pc/deck
deck_init := deck/Ov006_InitStoreForDeckEdit deck/Ov006_FinishStoreForDeckEdit
deck_init += deck/Ov006_LoadRecipes deck/Ov006_HasRecipe deck/Deck_RemoveMissingCards
deck_init += Ov006_AllocRelatedCards Ov006_FreeRelatedCards deck/recipes
deck_init += deck/Ov006_ShowRecipe deck/Ov006_LoadRecipeIntoDeck
main_pc += $(deck_init)
$(call creation_objects,$(deck_init)): CPPFLAGS += -iquote pc/deck
deck_view := deck/Ov006_InitListPage deck/Ov006_FinishListPage deck/Ov006_FindRelatedCards
deck_view += deck/Card_ListLinked deck/Array_RemoveDuplicates Ov006_CompareCardIds
deck_view += Ov006_FindShownCard Ov006_GetShownCount Ov006_GetShownCard Ov006_GetShownAmount
deck_view += Ov006_GetCardAmount Ov006_GetRelatedCard Ov006_GetRelatedCount Ov006_GetSectionStart
deck_view += Ov006_GetSelectedIndex Ov006_SelectIndex Ov006_UpdateListView Ov006_ToggleListView
deck_view += Ov006_BringRowIntoView
deck_view += Ov006_MoveAndShowCards deck/Ov006_MoveSelectedCard
main_pc += $(deck_view) Card_MatchesBlueEyesWhiteDragon Card_MatchesDarkMagician Card_MatchesHarpieLady Card_MatchesUmi
main_pc += Card_MatchesPolymerization Card_IsCyberDragonOrProto Card_IsBubblemanOrNeoBubbleman
main_pc += deck/Ov006_PrintNumber deck/Ov006_PrintWideNumber
$(call creation_objects,$(deck_view)): CPPFLAGS += -iquote pc/deck
deck_popup := deck/Ov006_GetIconOfValue deck/Ov006_GetValueOfIcon
deck_popup += Ov006_GetPopupChoice Ov006_GetPopupItem gOv006_CardMenuItems
deck_popup += gOv006_GenreIcons gOv006_LetterJumpKana gOv006_LevelIcons
deck_popup += gOv006_LevelJumpSections gOv006_LimitIcons gOv006_MarkIcons
deck_popup += gOv006_NewJumpSections gOv006_PointsJumpSections
deck_popup += gOv006_Popups gOv006_PopupsJapanese gOv006_TypeIcons
main_pc += $(deck_popup)
$(call creation_objects,$(deck_popup)): CPPFLAGS += -iquote pc/deck -include pc/deck/game/ov006_core.h
deck_icons := deck/Ov006_LoadAttributeIcon deck/Ov006_LoadTypeIcon deck/Ov006_LoadSpellTrapIcon
main_pc += $(deck_icons)
$(call creation_objects,$(deck_icons)): CPPFLAGS += -iquote pc/deck -include pc/deck/game/ov006_core.h -include pc/display_regs.h
vpath data_ov006_%.c ../src/overlay006
deck_menu := Ov006_AskToFinishDeck Ov006_BringRecipeIntoView Ov006_CloseDialog
deck_menu += Ov006_ClosePopup Ov006_EmptyDeck Ov006_FindCardOverLimit
deck_menu += Ov006_FindTouchedDialogButton Ov006_FindTouchedInRecipeList Ov006_FindTouchedPopupItem
deck_menu += Ov006_GetRecipe Ov006_GetRecipeCount Ov006_GetRecipeNumber
deck_menu += Ov006_GetRecipePercent Ov006_InitRecipePage Ov006_KeepDeck
deck_menu += Ov006_PlacePopup Ov006_RestoreDeck Ov006_SelectPopupItem
deck_menu += Ov006_SetDialogTextTiles Ov006_SetDialogWindowTiles Ov006_SetPopupCard
deck_menu += Ov006_SetPopupList Ov006_SetPopupTextTiles Ov006_SetPopupWindowTiles
deck_menu += Ov006_UpdateHasFilter Ov006_UpdateRecipePercents gOv006_Popup
deck_menu += deck/Ov006_ChooseRecipe deck/Ov006_FindTouchedInRecipeMenu deck/Ov006_FinishDialog
deck_menu += deck/Ov006_FinishPopup deck/Ov006_FinishRecipePage deck/Ov006_GetSortOrder
deck_menu += deck/Ov006_InitPopup deck/Ov006_ShowDialogText deck/Ov006_ShowDialogWindow
deck_menu += deck/Ov006_ShowPopupText deck/Ov006_ShowPopupWindow deck/Ov006_ShowRecipeText
deck_menu += gOv006_RecipeListTouchAreas gOv006_RecipeMenuTouchAreas gOv006_RecipePageKinds
deck_menu += gOv006_RecipeTabTouchAreas
main_pc += $(deck_menu)
$(call creation_objects,$(deck_menu)): CPPFLAGS += -iquote pc/deck -include pc/deck/game/ov006_core.h -include pc/display_regs.h
deck_pages := Ov006_DrawDialogWindow Ov006_DrawLimitName Ov006_DrawListDeckName
deck_pages += Ov006_DrawListPackName Ov006_DrawPopupWindow Ov006_DrawRecipeListTitle
deck_pages += Ov006_DrawRecipeMenuDeckName Ov006_DrawRecipeMenuHelp Ov006_DrawRecipeMenuTitle
deck_pages += Ov006_DrawRecipeNames Ov006_DrawRecipeTabNames Ov006_FreeGlyphs
deck_pages += Ov006_GetFramesLeft Ov006_GetSecondsLeft Ov006_InitDialogText
deck_pages += Ov006_InitDialogWindow Ov006_InitDragLayer Ov006_InitListText
deck_pages += Ov006_InitRecipeListText Ov006_InitRecipeMenuText Ov006_LimitMenuPosition
deck_pages += Ov006_PressRecipeMenuButton Ov006_SetDragSource Ov006_SetGlyphColour
deck_pages += deck/Ov006_SetGlyphTarget Ov006_SetUpListScrollBar Ov006_SetUpRecipeScrollBar
deck_pages += Ov006_StartDrag Ov006_StopDrag Ov006_UpdateDialog
deck_pages += Ov006_UpdateDialogButtons Ov006_UpdateListIcons Ov006_UpdatePopupCursor
deck_pages += Ov006_UpdateRecipeBackground Ov006_UpdateRecipeButtons Ov006_UpdateRecipeMenuButtons
deck_pages += Ov006_UpdateSignalStrength Ov006_UpdateTimeAndDifference deck/Ov006_DrawDialogTexts
deck_pages += deck/Ov006_DrawGlyph deck/Ov006_DrawListPage deck/Ov006_DrawRecipePage
deck_pages += deck/Ov006_FinishDrag deck/Ov006_InitPopupWindow deck/Ov006_OpenRecipeMenu
deck_pages += deck/Ov006_ShowDrag deck/Ov006_ShowListText deck/Ov006_UpdateListBackground
deck_pages += deck/Ov006_UpdatePopupItems gOv006_CopyMarksDeckEdit gOv006_CopyMarksRecipe
deck_pages += gOv006_CopyMarksSideExchange gOv006_CopyMarksTradeList gOv006_Dialogs
deck_pages += gOv006_FramePictures gOv006_ListIconsDeckEdit gOv006_ListIconsOther
deck_pages += gOv006_ListIconsTradeList gOv006_ListScrollBarAreas gOv006_MenuHelpPalette
deck_pages += gOv006_MenuTitlePalette gOv006_RecipeLightPalette gOv006_RecipeListButtons
deck_pages += gOv006_RecipeMenuButtons gOv006_RecipeMenuPalettes gOv006_RecipeMenuTexts
deck_pages += gOv006_RecipeNamesPalette gOv006_RecipeScrollBarAreas gOv006_RecipeSecondTabPalette
deck_pages += gOv006_RecipeTabPalette gOv006_RecipeTitlePalette gOv006_RelatedScrollBarAreas
deck_pages += gOv006_TimeSprites
main_pc += $(deck_pages)
$(call creation_objects,$(deck_pages)): CPPFLAGS += -iquote pc/deck -include pc/deck/game/ov006_core.h -include pc/display_regs.h
deck_details := Ov006_AskToFinishSideExchange Ov006_AskToFinishTradeList Ov006_DrawCardInfo
deck_details += Ov006_DrawCardPack Ov006_DrawKindCounts Ov006_DrawPopupHelp
deck_details += Ov006_DrawRecipeSource Ov006_DrawSideDifference Ov006_DrawTradeCount
deck_details += Ov006_FindTouchedInList Ov006_InitCardInfo Ov006_InitModelView
deck_details += Ov006_IsCardInfoShown Ov006_IsInfoSecondView Ov006_IsModelSecondView
deck_details += Ov006_LoadDialogWindow Ov006_LoadGlyphs Ov006_LoadPopupWindow
deck_details += Ov006_SetInfoCard Ov006_SetInfoSecondView Ov006_SetInfoUnknown
deck_details += Ov006_SetModelCard Ov006_SetModelSecondView deck/Ov006_DrawDraggedCard
deck_details += deck/Ov006_DrawListCounts deck/Ov006_DrawListRows deck/Ov006_DrawModelView
deck_details += deck/Ov006_DrawPopupSections deck/Ov006_FindCardModel deck/Ov006_FinishCardInfo
deck_details += deck/Ov006_FinishModelView deck/Ov006_HasMoreCardText deck/Ov006_InitDialog
deck_details += deck/Ov006_InitDrag deck/Ov006_LoadListIcons deck/Ov006_LoadModelBackground
deck_details += deck/Ov006_ShowCardInfo deck/Ov006_ShowModelBackground deck/Ov006_TurnCardTextPage
deck_details += gOv006_GlyphPaths gOv006_KindCounts gOv006_KindCountsHidden
deck_details += gOv006_ListCountsDeckEdit gOv006_ListCountsRecipe gOv006_ListCountsSideExchange
deck_details += gOv006_ListCountsTradeList gOv006_NewLineText gOv006_PointsJumpNumbers
deck_details += gOv006_TouchAreasCardList gOv006_TouchAreasDeckEdit gOv006_TouchAreasLimitList
deck_details += gOv006_TouchAreasRecipe gOv006_TouchAreasRelated gOv006_TouchAreasSideExchange
deck_details += gOv006_TouchAreasTradeList deck/page_storage deck/page_services
main_pc += $(deck_details)
$(call creation_objects,$(deck_details)): CPPFLAGS += -iquote pc/deck -include pc/deck/game/ov006_core.h -include pc/display_regs.h
deck_edit := Ov006_PressListButton Ov006_RunListRequest Ov006_UpdateCardInfo
deck_edit += Ov006_UpdateDrag Ov006_UpdateListButtons Ov006_UpdateListCards
deck_edit += Ov006_UpdateListCursors Ov006_UpdateListInput Ov006_UpdateListPage
deck_edit += Ov006_UpdateModel Ov006_UpdateModelScript Ov006_UpdateModelView
deck_edit += Ov006_UpdatePopup Ov006_UpdateRecipeCursor Ov006_UpdateRecipeList
deck_edit += Ov006_UpdateRecipeMenu Ov006_UpdateRecipeMenuCursor Ov006_UpdateRecipePage
deck_edit += deck/Ov006_OpenDialog deck/Ov006_OpenListMenu deck/Ov006_OpenListPage
deck_edit += deck/Ov006_OpenModelView deck/Ov006_OpenPopup deck/Ov006_OpenRecipeList
deck_edit += deck/Ov006_RunRecipeRequest deck/Ov006_UpdateRecipeCards gOv006_ButtonsCardList
deck_edit += gOv006_ButtonsDeckEdit gOv006_ButtonsLimitList gOv006_ButtonsRecipe
deck_edit += gOv006_ButtonsRelated gOv006_ButtonsSideExchange gOv006_ButtonsTradeList
deck_edit += gOv006_FontMemory gOv006_MenuItemsDeckEdit gOv006_MenuItemsOther
deck_edit += gOv006_MenuItemsTradeList gOv006_PopupPlacesDeckEdit gOv006_PopupPlacesOther
deck_edit += gOv006_PopupPlacesTradeList deck/ov006_deck_edit
deck_edit += deck/Ov006_InitStoreForDeckTune Ov006_FinishStoreForDeckTune
deck_edit += deck/ov006_deck_tune
deck_edit += Ov006_InitStoreForSideExchange Ov006_FinishStoreForSideExchange deck/ov006_side_exchange
deck_edit += deck/Ov006_InitStoreForTradeList Ov006_FinishStoreForTradeList deck/ov006_clear_save
main_pc += $(deck_edit)
$(call creation_objects,$(deck_edit)): CPPFLAGS += -iquote pc/deck -include pc/deck/game/ov006_core.h -include pc/display_regs.h
deck_lists := deck/ov006_recipe_view deck/Ov006_InitStoreForRecipes Ov006_FinishStoreForRecipes
deck_lists += deck/ov006_limit_list deck/Ov006_InitStoreForLimitList Ov006_FinishStoreForLimitList
main_pc += $(deck_lists)
$(call creation_objects,$(deck_lists)): CPPFLAGS += -iquote pc/deck -include pc/deck/game/ov006_core.h -include pc/display_regs.h
pack_lists := Ov006_BringPackIntoView Ov006_ChoosePack Ov006_CountPackCards
pack_lists += Ov006_DrawInfoPackName Ov006_DrawInfoPackText Ov006_DrawInfoPercent
pack_lists += Ov006_DrawPackInfo Ov006_DrawPackNames Ov006_DrawPackPageTitle
pack_lists += Ov006_FillTrunkFromPack Ov006_FindTouchedInPackPage Ov006_HasMorePackText
pack_lists += Ov006_InitPackInfo Ov006_InitPackInfoText Ov006_InitPackPage
pack_lists += Ov006_InitPackText Ov006_SetInfoAllCards Ov006_SetInfoOwned
pack_lists += Ov006_SetInfoPack Ov006_SetInfoPercent Ov006_SetUpPackScrollBar
pack_lists += Ov006_ShowPackCards Ov006_TurnPackTextPage Ov006_UpdatePackBackground
pack_lists += Ov006_UpdatePackButtons Ov006_UpdatePackCursor Ov006_UpdatePackInfo
pack_lists += Ov006_UpdatePackInput Ov006_UpdatePackPage Ov006_UpdatePackPercents
pack_lists += deck/Ov006_DrawPackPage deck/Ov006_FinishPackInfo deck/Ov006_FinishPackPage
pack_lists += deck/Ov006_LoadNextPageSign deck/Ov006_LoadPackBackground deck/Ov006_OpenPackPage
pack_lists += deck/Ov006_ShowPackBackground deck/Ov006_ShowPackInfo deck/Ov006_ShowPackInfoText
pack_lists += deck/Ov006_ShowPackText gOv006_PackInfo gOv006_PackNamesPalette
pack_lists += gOv006_PackPageButtons gOv006_PackPageTouchAreas gOv006_PackScrollBarAreas
pack_lists += gOv006_PackTitlePalette gOv006_PageSignFrames gOv006_StarText
pack_lists += deck/ov006_card_list
main_pc += $(pack_lists)
$(call creation_objects,$(pack_lists)): CPPFLAGS += -iquote pc/deck -include pc/deck/game/ov006_core.h -include pc/display_regs.h

vpath Ov009_%.c ../src/overlay009
vpath gOv009_%.c ../src/overlay009
password_input := Ov009_FindTouchedKey Ov009_GetKeyCode password/Ov009_IsButtonTouched password/Ov009_PulseColours
password_input += password/catalog password/Ov009_IsCardAvailable password/Ov009_GetCardPrice
password_input += password/Ov009_LayOutDialog password/Ov009_OpenDialog password/Ov009_UpdateDialog
password_input += password/Ov009_CloseDialog Ov009_GetDisplayCard gOv009_Display gOv009_Keypad
password_input += password/Ov009_CheckPassword
password_input += password/storage password/Ov009_InitPassword password/Ov009_RunPassword
password_input += password/Ov009_FinishPassword password/Ov009_DrawDisplay password/Ov009_DrawKeypad
password_input += password/Ov009_InitKeypad password/Ov009_UpdateKeypad password/Ov009_EndDisplay
password_input += password/func_ov009_021ab7b4 Ov009_InitDisplay Ov009_LoadKeypadGraphics
password_input += Ov009_RunKeypad Ov009_DrawDialogCursor Ov009_EndKeypad Ov009_SetDisplayCard
password_input += Ov009_UpdateDisplay Ov009_RunPasswordScene gOv009_Password
main_pc += $(password_input)
$(call creation_objects,$(password_input)): CPPFLAGS += -iquote pc/password -include pc/list/game/ov005_local.h -include pc/display_regs.h

vpath Ov020_%.c ../src/overlay020
quiz_units := quiz/storage quiz/Ov020_MakeQuizPath quiz/Ov020_LoadQuizIndex quiz/Ov020_ExpandNameCodes
quiz_units += Ov020_HsvToRgb555 Ov020_Rgb555ToHsv Ov020_RotateHues Ov020_RunQuizCheckScene
quiz_units += GameText_GetCardType GameText_GetCardAttribute
quiz_units += quiz/Ov020_RunQuizScene
quiz_units += SysWork_AddShipAndRarePoints
vpath gOv020_%.c ../src/overlay020
quiz_units += quiz/ov020_quiz gOv020_QuizSteps gOv020_AnimationCounts gOv020_WrongAnswerTexts
main_pc += $(quiz_units)
$(call creation_objects,$(quiz_units)): CPPFLAGS += -include pc/list/game/ov005_local.h -include pc/display_regs.h
main_pc += SysWork_SetGameCleared

vpath Ov021_%.c ../src/overlay021
vpath gOv021_%.c ../src/overlay021
credit_units := credits/storage gOv021_Credits gOv021_CreditsSteps gOv021_PairGame gOv021_RollPictures
credit_units += Ov021_ChooseCard Ov021_CloseScreens Ov021_CompareCards
credit_units += credits/Ov021_DealCards credits/Ov021_DrawCardName credits/Ov021_DrawPairGame
credit_units += Ov021_DrawScore credits/Ov021_DrawScripts credits/Ov021_DrawStaffRoll
credit_units += Ov021_DrawStaffRollLine Ov021_EndPairGame Ov021_EndStaffRoll
credit_units += Ov021_FinishCredits Ov021_FreeTexts Ov021_GetRandom
credit_units += Ov021_InitPairGame Ov021_InitPairGameLayer credits/Ov021_InitScreens
credit_units += Ov021_InitStaffRoll credits/Ov021_InitStaffRollLayer credits/Ov021_LoadTexts
credit_units += credits/Ov021_OpenStaffRoll Ov021_PickCards Ov021_RunCredits
credit_units += credits/Ov021_RunCreditsScene credits/Ov021_ScrollStaffRoll Ov021_ShowPairGame
credit_units += Ov021_ShowStaffRoll Ov021_ShuffleCards Ov021_StartCredits
credit_units += Ov021_TurnCard Ov021_UpdatePairGame Ov021_UpdateScripts
credit_units += Ov021_UpdateStaffRoll
main_pc += $(credit_units)
$(call creation_objects,$(credit_units)): CPPFLAGS += -iquote pc/credits -include pc/list/game/ov005_local.h -include pc/display_regs.h

vpath Ov022_%.c ../src/overlay022
vpath gOv022_%.c ../src/overlay022
vpath GraphicsFile_GetPaletteSize.c ../src/main
over_units := over/storage gOv022_GameOverSteps gOv022_LetterWidths
over_units += Ov022_AdjustBrightness Ov022_AdjustSaturation Ov022_HsvToRgb555
over_units += Ov022_Rgb555ToHsv Ov022_RunGameOverScene
over_units += over/Ov022_InitGameOver over/Ov022_LoadGameOverGraphics over/Ov022_VBlank
over_units += over/Ov022_SetBackgroundSaturation over/Ov022_AddCellSprites
over_units += over/Ov022_FadeInGameOver over/Ov022_FadeOutGameOver over/Ov022_AnimateGameOver
over_units += over/Ov022_LoadBackground over/Ov022_FinishGameOver
main_pc += $(over_units) GraphicsFile_GetPaletteSize
$(call creation_objects,$(over_units)): CPPFLAGS += -iquote pc/over -include pc/list/game/ov005_local.h -include pc/display_regs.h
