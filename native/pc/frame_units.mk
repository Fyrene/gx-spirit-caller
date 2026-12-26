# Whole units required by the EUR frame. Kept separate from the offline
# mixed test archive until the menu and display owners have native storage.
frame_units := duel_frame board_clock gDepthBufferW sound
frame_units += func_ov002_021ae7b8 func_ov002_021ae89c func_ov002_021aea58
frame_units += func_ov002_021ba834 func_ov002_0229e5a0
frame_units += field_setup func_ov002_0229e128 func_ov002_022b2fbc
frame_units += duel_video object_pool vblank
frame_units += func_ov002_021aea7c func_ov002_021af5a0 func_ov002_021aeb00
frame_units += func_ov002_021aeb5c puzzle_line duel_start

frame_units += field_keys func_ov002_0229e010
frame_units += menu/result_draw func_ov002_022b2660 Player_GetNextLevelExp data_020b4bd4
frame_units += field_status field_caption GraphicsFile_GetBackgroundTiles
frame_units += menu/menu_input menu/slider func_ov002_0229f160 func_ov002_0229f3b4
frame_units += menu/rewards func_ov002_022b0484 func_ov002_022b13ec func_ov002_021b9b20
frame_units += func_02011780 func_ov002_0229a04c data_ov002_022ca544
frame_units += Card_Give Card_SetNew Card_SetObtained
frame_units += menu/update
frame_units += message/state_1fc message/state_428 message/state_5a4
frame_units += message/state_804 message/state_940 func_ov002_022bc2b4
frame_units += message/field_effects
frame_units += func_ov002_022aaf8c func_ov002_022aafe4 func_ov002_022ab038
frame_units += func_ov002_0229d154 func_ov002_022a85a4 func_ov002_022a8ca8
frame_units += func_ov002_022b0198 func_ov002_0229a49c func_ov002_022b50a4
frame_units += func_ov002_021b0184 func_ov002_021b01f4 func_ov002_021ca6f8
frame_units += func_ov002_0225984c board_rotation phase_names func_ov002_022a1870
frame_units += field_open field_animation func_ov002_022a8cf0 func_ov002_022a8e40
frame_units += func_ov002_022a9b6c func_ov002_022a9cac func_ov002_022aecd0
frame_units += func_ov002_022b3c5c func_ov002_022b4380 func_ov002_022b4950
frame_units += func_ov002_021b0a30 state/func_ov002_021b0930 func_ov002_021b05d0 ov002_021aeaf8
frame_units += func_ov002_021ae754 func_ov002_021ae7a8 core_table
frame_units += oam ScriptObject_Compare ScriptObject_ReadOperand
frame_units += data_020c6878 data_020c68cc card_shape card_update
frame_units += matrix22
frame_units += func_ov002_022a3918 func_ov002_022a6cc4 func_ov002_022a6d1c
frame_units += func_ov002_0229d2c8 func_ov002_0229e14c func_ov002_0229e814 func_ov002_022b3910
frame_units += func_ov002_021b085c func_ov002_021d1250 ov002_02259834 func_ov002_022598d0
# Local turn dispatch, preserving every phase and the Last Turn gate.
frame_units += func_ov002_021b08a8 turn_table turn_bindings turn_start turn_end
frame_units += end_phase last_turn func_ov002_021ae5d4
frame_units += func_ov002_022591e4 func_ov002_02259278
frame_units += Ov002_CountCardsInArea Ov002_GoesToGrave Ov002_ListCards func_ov002_02253af8 func_ov002_02254c64
frame_units += end_effects end_tables end_player end_slots
frame_units += Ov002_ScanBothBackRowEffects Ov002_ScanBothMonsterEffects Ov002_ScanPlayerMonsterEffects
frame_units += func_ov002_022633a0 func_ov002_02263c64 func_ov002_02263dec
frame_units += func_ov002_02263f04 func_ov002_02264f00
frame_units += func_ov002_02263510 func_ov002_02263648 func_ov002_022636cc
frame_units += func_ov002_02263754 func_ov002_02263858 func_ov002_02263950
frame_units += func_ov002_02263a1c func_ov002_022640f4 func_ov002_022641a8
frame_units += func_ov002_022642ac func_ov002_022643e8 func_ov002_022644e4
frame_units += func_ov002_022644fc func_ov002_02264510 func_ov002_02264528
frame_units += func_ov002_02264540 func_ov002_02264558 func_ov002_022645b4
frame_units += state/func_ov002_022647c8 state/func_ov002_022648c8 func_ov002_02264a00
frame_units += func_ov002_02264b24 func_ov002_02264b84 func_ov002_02264d54
frame_units += func_ov002_02264e14 func_ov002_02265014 func_ov002_022650c0
frame_units += func_ov002_02265130
frame_units += end_countdown Card_IsSpirit Ov002_QueueRemoveSlotEffectByKind
frame_units += Ov002_QueueSetLifePoints Ov002_ScanPlayerBackRowEffects func_0202ed04 func_ov002_0226ae0c
frame_units += data_ov002_022c834c data_ov002_022c8368
frame_units += Ov002_GetTargetSlot Ov002_GetChosenListCard Ov002_CountListableCards
frame_units += Ov002_CanSpecialSummon Ov002_CanSpecialSummonExceptSource func_ov002_02253638
frame_units += card_index list_ai open_list find_card func_ov002_021aff4c
frame_units += func_ov002_021afaf0 func_ov002_0228083c

# Battle and AI dispatch
frame_units += battle/Ov002_ChooseAttackTarget battle/Ov002_ChooseAttacker
frame_units += Ov002_ClearFairyBoxLinks battle/Ov002_EndBattlePhase
frame_units += Ov002_FinishAttack battle/Ov002_PayMonsterAttackCost
frame_units += Ov002_PaySpellAttackCosts battle/Ov002_ResolveAttackDeclaration
frame_units += Ov002_ResolveBattleDamage Ov002_ResolveBattleDestruction
frame_units += Ov002_ResolveDamageCalculation battle/Ov002_StartBattlePhase
frame_units += battle/Ov002_StartDamageStep Ov002_TriggerAfterDamageEffects
frame_units += battle/func_ov002_02297b34 battle/func_ov002_022989bc
frame_units += func_ov002_02299388 func_ov002_0229968c
frame_units += battle/func_ov002_02299984 battle/func_ov002_02299a98
frame_units += battle/func_ov002_02299b5c battle/func_ov002_02285dd0
frame_units += battle/func_ov002_02297c80 battle/steps
frame_units += battle/target Ov002_FilterAttackTarget
frame_units += Ov002_FilterAttackTribute Ov002_RunBattleStep
frame_units += func_ov002_02299c9c func_ov002_022592ec
frame_units += func_ov002_02259324 battle/data_ov002_022c8ff0
frame_units += battle/data_ov002_022c9010

# Original helpers with complete provider chains
frame_units += Ov002_CanDeclineAttackReplay Ov002_CanTributeForSummon Ov002_CancelAttackSelection
frame_units += Ov002_ClearMonsterLinksToSlot Ov002_CountAttackTargets Ov002_CountCounters1439
frame_units += Ov002_CountCounters1A90 Ov002_CountFreeMonsterZonesUncapped Ov002_CountFreeSpellZones
frame_units += Ov002_CountMonstersIncludingBattle Ov002_CountRemovedMonstersExceptValue80 Ov002_CountSlotMatches
frame_units += Ov002_CountSpellsAndTraps Ov002_GetBattleStatModifier Ov002_GetRemoveInsteadMask
frame_units += Ov002_IsLastTurnBattle Ov002_IsSlotFaceUpWithoutFlags1Or2 Ov002_QueueChangeCountersByEffect
frame_units += Ov002_QueueDeckShuffle Ov002_QueueLinkSlots Ov002_QueueMoveCopyToSlot
frame_units += func_ov002_021b00e8 func_ov002_021b0b0c func_ov002_021b0b54
frame_units += func_ov002_021b1fe8 func_ov002_021b20cc
frame_units += func_ov002_021b218c func_ov002_021b27f8 func_ov002_021b29c0
frame_units += func_ov002_021b2ab4 func_ov002_021b2be8 func_ov002_021b2e04
frame_units += func_ov002_021b3014
frame_units += func_ov002_021b41a4 func_ov002_021b422c func_ov002_021ba7c4
frame_units += func_ov002_021c31d4 func_ov002_021c38c4 func_ov002_021c9be8
frame_units += func_ov002_021cb174 func_ov002_021cb1c0 func_ov002_021df7cc
frame_units += func_ov002_022628e4 func_ov002_02264ce4
frame_units += func_ov002_02266220 func_ov002_022662e4 func_ov002_02266358
frame_units += func_ov002_0226b034 func_ov002_0226b22c
frame_units += func_ov002_022718f4 func_ov002_02271a78 func_ov002_0227c630
frame_units += func_ov002_02281994 func_ov002_022819d4
frame_units += func_ov002_02298f78

# Stats and decisions
frame_units += battle/Ov002_ComputeSlotLevel battle/Ov002_GetSlotAttributeWithPriority
frame_units += battle/Ov002_ComputeCardStats battle/func_ov002_022979bc
frame_units += battle/func_ov002_022974bc battle/func_ov002_02297c3c
frame_units += battle/func_ov002_02297d68 battle/func_ov002_02297158
frame_units += func_ov002_021afb90 func_ov002_02297050
frame_units += func_ov002_02298768 func_ov002_0229979c

# Attack target providers
frame_units += func_ov002_021c2f90 func_ov002_021bd4ec
frame_units += func_ov002_021bd274 func_ov002_021bc07c
frame_units += func_0202f500 func_0202f4cc
frame_units += Ov002_GetStatChangesFromSlots0To9 Card_IsAncientGear
frame_units += Ov002_GetFieldSpellStatChanges data_ov002_022bdfec
frame_units += Card_IsGravekeeper Ov002_CountMonstersInGrave
frame_units += Ov002_CountFaceUpMonstersWhere Ov002_ComputeBaseCardStats
frame_units += func_ov002_021bd57c Card_GetDefence
frame_units += Card_IsGadget Card_IsDestinyHero
frame_units += Ov002_GetSlotBaseAttack.legacy_sp3 battle/Ov002_CountInGraveWhere

# Battle snapshots and screen commands
frame_units += battle/Ov002_SaveAttackChoices battle/Ov002_HaveBattleParticipantsChanged
frame_units += Ov002_RecheckAttackChoices Ov002_AskYesNo screen_dispatch field_menu
frame_units += battle/Ov002_ApplyBattleDamage Card_IsUnion Card_IsPlacedByEffectOnly func_0202effc

# Damage and related commands
frame_units += Ov002_CountMagicReflectorCounters Ov002_CountMonstersByFace Ov002_CountMonstersByPosition
frame_units += Ov002_FindLastInGraveById func_ov002_021ae664 func_ov002_021afbc4
frame_units += func_ov002_021afbd4 func_ov002_021b0c34 func_ov002_021b1254
frame_units += func_ov002_021b2240 func_ov002_021b33b0 func_ov002_021b3958
frame_units += func_ov002_021b39c4 func_ov002_021b9e48 func_ov002_021bb65c
frame_units += func_ov002_021bb7b0 func_ov002_021cb0ac func_ov002_021cb270
frame_units += func_ov002_021d0028 func_ov002_021d15b0 func_ov002_021d1690
frame_units += func_ov002_021d1888 func_ov002_021d1ce8 func_ov002_021d22c8
frame_units += func_ov002_021d2a18 func_ov002_021d2d18 func_ov002_021d30c8
frame_units += func_ov002_021d3420 func_ov002_021d35fc func_ov002_021fdd9c
frame_units += func_ov002_0226e46c func_ov002_022812ac func_ov002_0229e0bc
frame_units += func_ov002_0229e64c func_ov002_0229ed30 func_ov002_022a63d0
frame_units += func_ov002_022a68ec func_ov002_022b3720 func_ov002_022b3760
frame_units += battle/func_ov002_021aa558 battle/func_ov002_021aba60
frame_units += battle/func_ov002_021b0bdc battle/Ov002_GetCardWordByCopy func_ov002_021ab864
frame_units += func_ov002_021ae3f0 battle/func_ov002_021ab874 func_ov002_022a6480
frame_units += func_ov002_022a6500 func_ov002_022a6860

# Movement filters
frame_units += battle/func_ov002_021fe3d4 battle/Ov002_SetSlotEffectsDisabled
frame_units += battle/Ov002_CanMoveSlotByEffect battle/Ov002_FilterMovableSlots
frame_units += battle/Ov002_MoveSlotsByEffect Ov002_HasPiercingDamage
frame_units += Ov002_CountActiveMonstersWithFlag18Of Ov002_GetSlotCardIdBeforeAliases
frame_units += func_ov002_021c2568 func_0202f46c
frame_units += func_ov002_021aa4a0 Ov002_CountInHandByType
frame_units += state/Ov002_QueueSlotDeparture battle/Ov002_MarkLeavingSlots

# Typed callbacks for the two short AI tables
frame_units += battle/func_ov002_02291810 ov002_0229110c
frame_units += battle/Ov002_AiUsesBeastSoulSwap battle/Ov002_AiUsesWildNaturesRelease
frame_units += battle/Ov002_AiUsesSpiritualEarthArtKurogane battle/Ov002_AiUsesDeFusion

# Original field and battle departures with a shared 32-bit event layout.
frame_units += data_ov002_022cbe10 Ov002_QueueReverseDecks Ov002_QueueSetFieldSpell
frame_units += state/Ov002_QueueSetDuelFlag state/Ov002_QueueSetPlayerFlag
frame_units += state/func_ov002_021b2d4c state/func_ov002_021b3864 state/func_ov002_021fbf30
frame_units += state/func_ov002_02256108 state/func_ov002_022537f8 state/func_ov002_02254efc
frame_units += state/func_ov002_0228dbe4 state/func_ov002_021b0df8
frame_units += Ov002_CanOpposingCardDestroySlot state/Ov002_QueueDependentDepartures state/func_ov002_021d9828 state/Ov002_SendBattleDestroyedMonster state/Ov002_QueueDestroyCardInBattleBuffer
frame_units += func_ov002_02253928 func_ov002_021b36bc
frame_units += state/func_ov002_021b4354 state/func_ov002_021d9778
frame_units += runtime_div func_ov002_0227b174 func_ov002_0227d5dc func_ov002_0227d5f8 func_ov002_0228cba8
frame_units += $(addprefix attack/func_ov002_022,7b37c 7d660 7d684 8cb48 8c584 8cdc0 8d0ac 8387c)
frame_units += attack/Ov002_AiChooseAttackTarget
frame_units += $(addprefix attack/func_ov002_022,83908 83bc8 83c70 84324 848e0 84b3c 7d6f8 7d850)
frame_units += func_ov002_0227dce4
frame_units += pick/Ov002_AiPickTarget pick/scores pick/func_ov002_0228c924 pick/func_ov002_0228c9bc
frame_units += func_ov002_0229049c func_ov002_0228dd28 func_ov002_0228deec func_ov002_0228cf94
frame_units += func_ov002_0226b2b8
frame_units += state/node_counts func_ov002_021b3dd0
frame_units += graphics portraits
frame_units += sprite_list duel_oam affine func_0202bb40
frame_units += field_motion
frame_units += hud_load Layer_SetSpriteMapping Layer_GetSpriteMapping data_ov002_022ca790
frame_units += func_0201174c func_020196d8 character_params Story_GetChapter SysWork_GetStoryEvent MTX_ScaleApply22.legacy
frame_units += script_data
frame_units += card_visible gTextPalette Layer_GetPlaneBit Layer_IsOnSubEngine data/data_020c6ca8 data/data_020c6cc0 data/data_020c6cdc
frame_units += text_palette
frame_units += focus_layers focus_switch g3_init camera_ports
frame_units += card_pool data_020be754
frame_units += script_command script_calculate script_dispatch
frame_units += texture_queue
frame_units += object_update object_modes
frame_units += geometry_state
frame_units += object_camera object_draw object_rotation object_fade object_nodes ortho host_fx func_020110c4 func_02011178 func_020111e4 func_020115a8.legacy func_020115e0 MTX_Concat43.legacy
frame_units += script_providers
frame_units += script_light
vpath func_0208e29c.legacy.c ../libs/nitro
frame_units += script_screen script_motion Vector_Interpolate script_shake func_0208e29c.legacy
frame_units += camera_projection camera_lookat VEC_CrossProduct.legacy VEC_DotProduct.legacy func_0208bfa8.legacy
frame_units += script_camera
frame_units += frame_vram NNS_GfdFreeFrmPlttVram NNS_GfdFreeFrmTexVram
frame_units += geometry_global MTX_Inverse43.legacy matrix_copy
frame_units += geometry_init duel_gx_io
frame_units += model_archive model_loader func_0200b35c
frame_units += animation_loader func_0200af08 func_0200b124 func_0200b140 func_0200b15c func_0200b178
frame_units += model_material func_0200bef4 func_0200bf4c func_0200bfa4 func_0200bfcc
frame_units += model_lists model_instance model_controls data_020b4908 data/gGxDmaChannel
frame_units += geometry_buffer texel mesh raster scanout
frame_units += duel_host
frame_units += card_model
# Hand window, pile sprites, thumbnail geometry and focus texture addresses.
frame_units += func_ov002_0229da84 func_ov002_0229db44 func_ov002_0229ec04
frame_units += func_ov002_0229d5c0 func_ov002_0229e85c func_ov002_022b84c0
frame_units += field_marks
frame_units += field_map data_ov002_022cc154
frame_units += FX_Atan2Idx.legacy data_020c3084 attack_arrow
frame_units += field_cursor func_ov002_0229d9f8 func_ov002_022a6afc func_ov002_022a6bdc
frame_units += font func_02003f70 func_020048c0 func_02004684
frame_units += glyph
frame_units += card_details Card_GetIconName data_020be9e8 data_020bead0 data_020be9ac data_020be9c4
frame_units += card_name card_ruby data_020b4680 data/data_020c6a24 data/data_020c6a38
frame_units += life_draw func_020a991c data/data_02102aa0
frame_units += card_description LocalizedFile_Open Card_GetKindName
frame_units += data/data_020c6a4c data/data_020c6b58 data/data_020c6d6c data/data_020c6d70
frame_units += focus_draw func_020216bc
frame_units += script_bg
frame_units += bg_draw
frame_units += bg_input
frame_units += bg_update
# Original four-byte return hook, checked against the EUR main image.
vpath func_0201e7e0.legacy.c ../libs/nitro
frame_units += script_sprite func_0201e7e0.legacy
frame_units += phase_buttons menu/close
frame_units += battle/flip
frame_units += menu/panels
frame_units += menu/heading
frame_units += menu/sort menu/markers func_ov002_022ac610 Card_WasObtained func_0202bb30 gCardTableLength
frame_units += menu/selection func_ov002_022a0f8c
frame_units += game_text menu/result Palette_MakeGradient data_ov002_022ca528
frame_units += menu/open
frame_units += menu/list menu/list_focus
frame_units += sprite_image data/data_020c68f8 data/data_020c68fc
frame_units += sprite_palette sprite_data data/data_020c6958
frame_units += cell_player sprite_draw SequenceEdgeHandle_.legacy_sp3 NNS_G2dResetAnimCtrlState.legacy func_020a6d48 Layer_GetSpriteLayer
frame_units += sprite_update
frame_units += board_start func_0201ab80 Story_GetPart Texture_Load
frame_units += load_queue data/data_020c689c data/data_020c68a8 data/data_020c68b4
frame_units += data/data_020c68c0 data/data_020c6ab4 data/data_020c6ac8 data/data_020c6b74

frame_units += menu/actions func_ov002_022ae374
frame_units += message/views Array_FindSorted func_0202bcb0 data/data_020c9690 data/data_020c8e80
frame_units += data/data_020c7ac0 data/data_020c7ac4
frame_units += message/attack data/data_ov002_022ccbdc
frame_units += message/card_paths data/data_020c7b40 data/data_ov002_022cccbc
frame_units += message/board_update
frame_units += duel_exit func_ov002_0229ad88 SysWork_AddTime
frame_units += deck_catalog Deck_GetCount Duelist_GetForPerson data_020be6c4
frame_units += duel_scene Duelist_GetPerson Duelist_AddToRecord Duelist_CountDuel Duelist_GetDuelsToday Duelist_IsSpirit SysWork_SetDuelResult

vpath Ov003_%.c ../src/overlay003
vpath gOv003_%.c ../src/overlay003
frame_units += janken/state gOv003_Janken gOv003_Buttons Ov003_ChooseHand Ov003_ChooseOrder Ov003_ReceiveMessage
frame_units += janken/Ov003_IsTouchInRect janken/Ov003_IsReleaseInRect janken/Ov003_SendOrder
frame_units += janken/Ov003_GetDeckName janken/Ov003_GetPlayerName janken/Ov003_GetPlayerTitle
frame_units += janken/Ov003_HasSpirit janken/Ov003_WriteMap janken/Ov003_AddOrderText
frame_units += janken/paths gOv003_BustupENclrFormat gOv003_FloatOffsets Ov003_WriteSpritePaths
frame_units += janken/Ov003_AddSprite janken/Ov003_AddFigurePart janken/Ov003_LoadFigurePart
frame_units += janken/Ov003_AddCoins Ov003_AddFigure Ov003_LoadFigure Ov003_FreeSprites
frame_units += Ov003_AddOrderBars Ov003_AddSprites Ov003_AddClock Ov003_WipeIn Ov003_WipeOut
frame_units += janken/play Ov003_RunJanken Ov003_UpdateJanken Ov003_RunJankenScene gOv003_JankenSteps
frame_units += janken/Ov003_InitJanken janken/Ov003_FinishJanken janken/Ov003_LoadGraphics janken/work
frame_units += Duelist_ChooseDeck Deck_ChooseForPerson Deck_FindByName Duelist_GetStars Deck_LevelToStars
frame_units += data_020b4b1c data_020b4a0c func_02011a94 func_020aaddc
frame_units += janken/entry
frame_units += links/send_top
frame_units += story_scene Scene_LeaveMapOrRoom Scene_FollowStoryFromMapOrRoom Duel_SetUpStory
frame_units += SysWork_GetNextScene SysWork_SetNextScene
vpath Ov000_%.c pc ../src/overlay000
frame_units += story_commands Ov000_StepScript Ov000_GetScript Ov000_IsScriptPaused
frame_units += Ov000_IsScriptDone Ov000_PauseScript Ov000_CmdGetFlag Ov000_CmdSetFlag
frame_units += Ov000_CmdSetNextMode Ov000_CmdBustupMove Ov000_CmdWaitMove
frame_units += Ov000_MovePortrait Ov000_UpdatePortrait Ov000_IsPortraitMoving
frame_units += map_scene ov011_walk_grid map_bgdt GraphicsFile_FindBlock
frame_units += Ov000_InitRouteFinder Ov000_SearchRoute Ov000_InitSearch Ov000_FreeSearch
frame_units += Ov000_BuildRoute Ov000_PopOpenNode Ov000_PushOpenNode Ov000_ResortOpenNodes
frame_units += Ov000_IsOpenListEmpty Ov000_FindNode Ov000_FindOrAddNode Ov000_GetParentNode Ov000_IsGoal
frame_units += Ov000_InitPortraits Ov000_FreePortrait Ov000_InitPortrait Ov000_SetPortraitPosition
frame_units += Ov000_UpdatePortraits Ov000_IsTextRunning Ov000_DrawPortrait
frame_units += Ov000_InitScreens Ov000_UpdateScreens Ov000_WriteScreenWindow Ov000_WriteWindowMode
frame_units += Ov000_FadeIn Ov000_FadeOut Ov000_UpdateFade Ov000_IsFadeOver Ov000_SetBrightness
frame_units += Ov000_AddBrightPlanes Ov000_StopBrightnessEffect
frame_units += story_services Ov000_WriteBackgroundFilePath Ov000_AdjustBackground func_0201ab44
frame_units += Layer_GetMappingOfEngine Ov000_GetLabelTiles
vpath func_ov000_%.c ../src/overlay000
vpath gOv000_%.c ../src/overlay000
frame_units += mono_text Ov000_AddBlendPlanes Ov000_AddCursorSprite Ov000_AddButtonSprite
frame_units += Ov000_ClearButtonChosen Ov000_CopyLine Ov000_DrawButton Ov000_DrawLabel
frame_units += Ov000_DrawMenu Ov000_DrawMenuCursor Ov000_FindCentredX Ov000_GetLabelSize
frame_units += Ov000_GetTextLength Ov000_HidePlanes Ov000_HsvToRgb Ov000_IsButtonChosen
frame_units += Ov000_LoadBackground Ov000_LoadBackgroundPalette Ov000_LoadChosenBackground
frame_units += Ov000_MoveMenuCursor Ov000_PlayCursorSound Ov000_ReadMenuInput Ov000_ReadTextKeys
frame_units += Ov000_RemoveBlendPlanes Ov000_RemoveBrightPlanes Ov000_RgbToHsv Ov000_RunMenuLoader
frame_units += Ov000_SetBackgroundBlend Ov000_SetBlendWeights Ov000_ShiftColours.sp1p2 Ov000_ShowLabel
frame_units += Ov000_ShowPlanes Ov000_StartRisingEffect Ov000_StartSwingingEffect Ov000_SwingColours
frame_units += Ov000_TurnHue.sp1p2 Ov000_UpdateAmbience Ov000_UpdateBackground Ov000_UpdateButton
frame_units += Ov000_UpdateLabel Ov000_UpdateMenu Ov000_UpdateScriptFades Ov000_UpdateStory
frame_units += Ov000_UpdateWindow Ov000_WriteBackgroundPalettePath Ov000_WriteBackgroundPath
frame_units += func_ov000_021ac810 func_ov000_021ac834 gOv000_MenuLayouts
vpath gOv011_%.c ../src/overlay011
vpath ov011_%.c pc ../src/overlay011
frame_units += map_names ov011_area_paths ov011_hit_map ov011_map_tables gOv011_AreaWidths
frame_units += gOv011_MapFiles gOv011_PlaceFiles gOv011_NorthFiles gOv011_PlacePictures gOv011_SpotPictures
frame_units += Ov011_LoadPlaceSprites
frame_units += Ov011_GetPlayerPicture
vpath Ov011_%.c pc ../src/overlay011
vpath data_ov011_%.c ../src/overlay011
frame_units += map_records ov011_people ov011_draw_people ov011_person_animation
frame_units += Ov011_AddEventSprites.sp1p2 Ov011_AddPersonSprites.sp1p2 data_ov011_021d3fcc
frame_units += ov011_path gOv011_AreaDistances VEC_Add VEC_Subtract MTX_Concat44.legacy MTX_TransApply44.legacy
frame_units += Ov000_InitPath Ov000_CreatePath Ov000_ReservePathPoints Ov000_FreePath
frame_units += Ov000_AddPathPoint Ov000_AppendPathPoint Ov000_FinishPath Ov000_FindPathTangents
frame_units += Ov000_FindStartTangent Ov000_FindEndTangent Ov000_SmoothPathTangents Ov000_ScalePathTangents
frame_units += Ov000_GetPathPoint Ov000_FindPathPoint Ov000_FindCurvePoint Ov000_GetPathLength Ov000_MeasurePath
frame_units += ov011_places ov011_pen ov011_buttons Ov011_AddPlaceSprites.sp1p2 gOv011_FirstPlaces
frame_units += Ov000_IsButtonPressed Ov000_IsPenOnButton Ov000_SetButtonState
frame_units += MapPlace_GetOpenNow MapPlace_GetBit func_0201b6c4 Time_GetPartOfDay Time_GetSlot
frame_units += SysWork_GetNextMapMark SysWork_GetWeekday SysWork_GetTimeSlot StoryEvent_SetTrigger
frame_units += ov011_radar SpriteList_SetAffine SpriteList_MakeMatrix func_0208bf8c.legacy
frame_units += ov011_player ov011_scroll ov011_time_bar Ov011_GetBarY Ov000_GetTimeBarHeight
frame_units += Ov011_AnimatePeople ov011_view
frame_units += scene_allocator Ov011_InitMap Ov000_ClearBackground Ov000_ClearBlockList Ov000_FreeBlockList
frame_units += Ov011_StartMap ov011_input Ov000_InitScripts Ov000_LoadScriptTexts Ov000_FreeScriptTexts
frame_units += story_texts data/data_020c6b1c data/data_020c6b30
vpath func_ov011_021d18b0.legacy.c ../libs/nitro
frame_units += Ov000_SendPortraitColours Ov000_SendPortraits Layer_GetSpriteEngine func_ov011_021d18b0.legacy
frame_units += Ov000_LoadWindowGraphics Ov000_LoadWindowFrame Ov000_InitWindow data_020b4748
frame_units += story_window_data Ov000_DrawBackButton gOv000_TextIconFiles gOv000_CursorFiles
frame_units += Ov000_LoadMenuGraphics Ov000_LoadMenuGraphicsOnBg0 gOv000_ButtonFiles gOv000_ButtonFilesOnBg0
frame_units += gOv000_BackButtonPlaces gOv000_BackButtonPlacesOnBg0 gOv000_BackButtonSizes
frame_units += gOv000_BackButtonDraws gOv000_BackButtonAnimations gOv000_MenuPictures gOv000_MenuPicturesOnBg0
frame_units += Ov000_InitLabel Ov000_SetLabelPosition gOv000_LabelPosition gOv000_LabelPositionOnBg0
frame_units += Ov000_SetWindowOpen Ov000_ShowWindow Ov000_FreeWindow Ov000_SendGraphics
frame_units += Ov000_InitButton Ov000_SetButtonDraw Ov000_SetButtonAnimation Ov000_DrawChosenLabel Ov000_SetLabelText
frame_units += Ov000_ClearName Ov000_DrawName Ov000_ClearText Ov000_DrawText
frame_units += Ov000_FillInNames Ov000_GetTextLength2
frame_units += map_schedule story_mail func_0201a044 func_0201a0b8 func_0201a3b8 func_0201a454
frame_units += func_0201a3ec func_0201a498 func_0201ada0 Time_GetSlotBit func_020139d4
frame_units += Story_GetPhase Weekday_IsMondayToFriday Area_PickDuelists Area_PlaceDuelists
frame_units += Area_PlaceAllDuelists Area_ClearAllDuelists SysWork_SetVisitEventSeen
frame_units += func_0201ac60 data_020b5a8c func_0201b7fc func_0201be98
frame_units += story_code Ov000_LoadScriptByName Ov000_LoadChapterScript Ov000_FindChapterScript
frame_units += Ov000_FindDuelistScript Ov000_FindScript Ov000_LoadScript Ov000_HasScript
frame_units += Ov000_StartScript Ov000_FreeScript Ov000_GetBackground Ov000_CloseMenu Ov000_SetNameColour
frame_units += Ov000_RunScriptFile Story_LoadDuelistScript func_0201ad90 Story_Advance Story_AddChapters
frame_units += func_02013a50 data_020b59a0 data/data_020c5ce4 data/data_020c5cf4 data/data_020c5d08
frame_units += data/data_020c5d20 data/data_020c5d38 data/data_020c5d4c data/data_020c5d60 data/data_020c5d78
# EUR chapter dispatcher, including all 45 chapter handlers.
frame_units += chapter_state data/data_020b599c Academy_ClosePlace Duelist_GetRecord MapPlace_Close
frame_units += MapPlace_GetBits MapPlace_Open StoryEvent_GetTrigger SysWork_AddMapMark SysWork_ClearMusic
frame_units += SysWork_GetDay SysWork_GetDuelResult SysWork_GetDuelist SysWork_GetPlace SysWork_IsMondayToThursday
frame_units += SysWork_IsWeekday SysWork_MarkStoryDay SysWork_OpenPlace SysWork_RemoveMapMark SysWork_SetDuelist
frame_units += SysWork_SetMusic SysWork_SetPlace func_0201a430 func_0201ab5c func_02018a2c
frame_units += func_02013aa0 func_02013b4c func_02013c64 func_02013e4c func_0201406c func_020142b4
frame_units += func_02014478 func_02014630 func_02014814 func_02014920 func_02014b28 func_02014bf4
frame_units += func_02014c3c func_02014e6c func_02015190 func_020152ec func_02015494 func_02015638
frame_units += func_020157d4 func_02015974 func_02015b10 func_02015e00 func_02015f7c func_020161ac
frame_units += func_020162d0 func_02016400 func_0201660c func_020167c0 func_020169d0 func_02016b60
frame_units += func_02016cd8 func_02017018 func_020172a0 func_0201762c func_02017888 func_02017a98
frame_units += func_02017afc func_02017be0 func_02017d18 func_02017df0 func_02017ea8 func_0201816c
frame_units += func_020181d0 func_02018358 func_020186b0 func_020186c8
frame_units += Ov000_GetMenuChoice
frame_units += func_0201bf04 func_0201bf4c func_0201bea8 StoryEvent_Prepare
frame_units += StoryEvent_CheckGoHome StoryEvent_CheckGoToSchool SysWork_GetPointDistance
frame_units += func_0201b82c Ov000_HasDuelScript func_02019820 func_020198ec Duelist_GetDuelCount
frame_units += func_020197ac func_02019858 func_02019898 func_02018dcc func_02018d98
frame_units += func_02019f94 func_0201a0e0 Duelist_GetMissingItems Duelist_ListClosetItems
frame_units += ov011_script SysWork_IsVisitEventSeen
vpath func_02008c10.legacy.c ../libs/nitro
frame_units += story_rewards func_02008c10.legacy PlayerTitle_CheckRecipes Recipe_UnlockOfDuelist
frame_units += Mail_CheckThirtyDuels func_02018e00 func_020198bc Duelist_GiveClosetItem Closet_AddItem
frame_units += Duelist_PickCard Duelist_PickCardOfKind data_020b5e20 Duelist_IsFirstMeeting Duelist_SetMet
frame_units += Story_PrepareScript func_02013a64 func_0201bfb4 func_0201a3a0 Duelist_IsValid
frame_units += StoryEvent_HandleDuelEnd data/data_020c5d90
frame_units += Ov000_ChangeBackground Ov000_DropRestOfText Ov000_GetWindowStyle Ov000_HideTimeBar
frame_units += Ov000_HideWindow Ov000_IsBackgroundChanging Ov000_IsButtonActive Ov000_IsMenuDone
frame_units += Ov000_IsWindowMoving Ov000_IsWindowOpen Ov000_LoadBackgroundNow Ov000_OpenMenu
frame_units += Ov000_OpenWindow Ov000_PlayLoopSound Ov000_PlayPlaceMusic Ov000_RunWindowFree
frame_units += Ov000_SetAmbience Ov000_SetBackground Ov000_SetButtonActive Ov000_SetButtonChosen
frame_units += Ov000_SetMenuLoader Ov000_SetMenuPlanes Ov000_SetMenuTiles Ov000_SetPlace
frame_units += Ov000_SetPortraitTalking Ov000_SetPortraitsTalking Ov000_SetWindowStyle
frame_units += Ov000_ShowButton Ov000_ShowFinger Ov000_StopLoopSound
frame_units += Ov011_AnimateEvents Ov011_OnVBlank Ov011_ShowChoiceText gOv011_ButtonLooks
frame_units += ov011_button_state ov011_choice ov011_fields ov011_goal ov011_highlight ov011_paths
frame_units += ov011_phases ov011_picture ov011_place_people ov011_scene ov011_sound ov011_window
frame_units += Ov000_CmdDrawText Ov000_CmdWaitText Ov000_CmdBustupSet Ov000_CmdBustupExp
frame_units += Ov000_CmdName Ov000_CmdNameIdx Ov000_CmdSelect Ov000_CmdWaitSelect Ov000_CmdGetSelResult
frame_units += Ov000_LoadPortrait Ov000_SetExpression Ov000_GetScriptText Ov000_IsTextDone
frame_units += Ov000_GetDuelistName Duelist_GetShortName func_02019494 story_portrait
