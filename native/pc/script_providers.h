#pragma once
/* Native ABI of the original seven script families. Each creator takes
 * a decoded command pointer. Update/draw/release take the created object.
 * Kind zero uses the command interpreter directly and has no draw call. */
#include "card_pool.h"
int func_02023274(int), func_02023f7c(int), func_02026fd8(int), func_020285bc(int), func_0202a1cc(int);
int func_02021bac(void), func_02023478(void), func_02023fec(void), func_02027048(void),
    func_020286a0(void), func_0202a240(void);
int func_02023188(void);
void *func_02021c30(const void *), *func_020234f8(const void *), *func_02024024(const void *),
    *func_020270d0(const void *), *func_02028790(const void *), *func_0202a27c(const void *);
int func_02021cbc(void *), func_02023574(void *), func_020240a0(void *), func_02027144(void *),
    func_02028804(void *), func_0202a2f8(void *);
int func_0202359c(void *), func_020240bc(void *), func_02024630(void *), func_02027180(void *),
    func_0202884c(void *), func_0202a320(void *);
int func_02023a68(void *), func_020242d4(void *), func_02025678(void *), func_02027738(void *),
    func_02029204(void *), func_0202a718(void *);
