# Whole units required by the EUR frame. Kept separate from the offline
# mixed test archive until the menu and display owners have native storage.
frame_units := duel_frame board_clock gDepthBufferW Sound_GetCurrentMusic
frame_units += func_ov002_0229d154 func_ov002_022a85a4 func_ov002_022a8ca8
frame_units += func_ov002_022b0198 func_ov002_0229a49c func_ov002_022b50a4
frame_units += func_ov002_021b0184 func_ov002_021b01f4 func_ov002_021ca6f8
frame_units += func_ov002_0225984c func_ov002_0229d258 func_ov002_022a1870
frame_units += func_ov002_022a5984 func_ov002_022a8cf0 func_ov002_022a8e40
frame_units += func_ov002_022a9b6c func_ov002_022a9cac func_ov002_022aecd0
frame_units += func_ov002_022b36f0 func_ov002_022b3c5c func_ov002_022b4380 func_ov002_022b4950
frame_units += func_ov002_021b0a30 func_ov002_021b0930 func_ov002_021b05d0 ov002_021aeaf8
frame_units += func_ov002_021ae754 func_ov002_021ae7a8 core_table
frame_units += oam ScriptObject_Compare ScriptObject_ReadOperand
frame_units += data_020c6878
frame_units += matrix22
frame_units += func_ov002_022a3918 func_ov002_022a6cc4 func_ov002_022a6d1c
frame_units += func_ov002_0229d2c8 func_ov002_0229e14c func_ov002_0229e814 func_ov002_022b3910
frame_units += func_ov002_021b085c func_ov002_021d1250 ov002_02259834 func_ov002_022598d0
# Local turn dispatch, preserving every phase and the Last Turn gate.
frame_units += func_ov002_021b08a8 turn_table turn_bindings turn_start turn_end
frame_units += end_phase last_turn func_ov002_021ae5d4
frame_units += func_ov002_022591e4 func_ov002_02259278
frame_units += Ov002_CountCardsInArea Ov002_GoesToGrave Ov002_ListCards func_ov002_02253af8 func_ov002_02254c64
