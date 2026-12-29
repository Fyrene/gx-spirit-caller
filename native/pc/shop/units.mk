# Prefer the reviewed native copies only where an ABI or SDK adaptation is needed.
shop_original := $(basename $(notdir $(wildcard ../src/overlay008/*.c)))
shop_adapted := $(filter $(shop_original),$(basename $(notdir $(wildcard pc/shop/*.c))))
shop_scene := $(filter-out $(shop_adapted),$(shop_original)) $(addprefix shop/,$(shop_adapted))
main_pc += $(shop_scene) shop/state Card_SetPackMark
$(foreach u,$(shop_original),$(eval vpath $(u).c ../src/overlay008))
$(foreach t,host win64,$(addprefix $(OUT)/$(t)/,$(addsuffix .o,$(shop_scene)))): CPPFLAGS += -iquote pc/shop
