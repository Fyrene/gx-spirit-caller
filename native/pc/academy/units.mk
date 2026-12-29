# Overlay 13 shares its scene, window and script state with the other overlays.
academy_scene := Ov013_FinishAcademy academy/Ov013_FreeAcademy Ov013_GetPageCount Ov013_GetPlacePicture
academy_scene += Ov013_GoToPlace Ov013_LoadNewBackground Ov013_OnVBlank Ov013_RunAcademyScene
academy_scene += Ov013_ScrollBackgrounds Ov013_StartAcademy Ov013_StartPlaceScript
academy_scene += Ov013_FreeOptionalWorkBlock gOv013_AcademySteps gOv013_LineBreak
academy_scene += academy/Ov013_InitAcademy academy/Ov013_LoadBackgrounds
academy_scene += academy/Ov013_OpenPlaceMenu academy/Ov013_UpdateAcademy
main_pc += $(academy_scene) academy/paths gOv013_AcademyFiles gOv013_RoomMenus
main_pc += Scene_LeaveAcademy Scene_FollowStoryFromAcademy Academy_GetOpenPlaces Academy_GetScriptPath
main_pc += Ov000_CountBits Ov000_SetCursorSounds Ov000_SetScriptMenuBack
main_pc += ReferenceRoom_ChooseScripts ReferenceRoom_GiveCard ReferenceRoom_IsOpen Store_TakeNewPackMarks
main_pc += Save_IsGameCleared SysWork_IsGameCleared
main_pc += academy/Store_ChooseScripts academy/Store_GetClerk academy/Store_GetPresentCount
main_pc += academy/Pack_GetPercent academy/Pack_TakeNewMark academy/Store_GetCollectedPacks
main_pc += academy/Store_GetScriptPath academy/ReferenceRoom_GetScriptPath
main_pc += academy/Puzzle_ListShown academy/Puzzle_UpdateShown academy/Puzzle_TakeCompleted
main_pc += academy/Tutorial_ListShown academy/Tutorial_UpdateShown academy/Tutorial_TakeCompleted
academy_data := gTutorialTreePathString gPuzzleTreePath gStoreCommonScriptPathFormat gStoreScriptPathFormat gKabayamaScriptPathFormat gReferenceRoomScriptFormat
main_pc += $(academy_data)
$(foreach unit,$(academy_data),$(eval vpath $(unit).c ../src/main/data))
vpath Ov013_%.c ../src/overlay013
vpath gOv013_%.c ../src/overlay013 ../src/overlay013/data
vpath func_ov013_%.c ../src/overlay013
vpath data_ov013_%.c ../src/overlay013
$(foreach t,host win64,$(addprefix $(OUT)/$(t)/,$(addsuffix .o,$(academy_scene)))): CPPFLAGS += -iquote pc/academy
