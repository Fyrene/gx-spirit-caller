shop_scene := Ov008_FindPacksOnSale Ov008_CountBits Ov008_GetOrderedCount Ov008_CountCollected
shop_scene += Ov008_GetTotalPrice Ov008_UpdateTotalPrice Ov008_OrderNone Ov008_RemoveBoughtCopies
shop_scene += Ov008_GetBoughtPack Ov008_GetBoughtCopy Ov008_ListPackCards Ov008_Rand
shop_scene += shop/Ov008_DealCards shop/Ov008_OrderAll shop/Ov008_LoadPacks shop/Ov008_TakeCopyRarity
main_pc += $(shop_scene) shop/state
vpath Ov008_%.c ../src/overlay008
$(foreach t,host win64,$(addprefix $(OUT)/$(t)/,$(addsuffix .o,$(shop_scene)))): CPPFLAGS += -iquote pc/shop
