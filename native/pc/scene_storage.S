/* EUR main. These are interior symbols, not independent allocations.
   The C shape and the consumers are checked in scene_owner.c and tests. */
.bss
.balign 16
.globl gSharedState
gSharedState:
.zero 0xb00
.globl gKeys
gKeys:
.zero 0x94
.globl data_02104c40
data_02104c40:
.zero 0x28
.globl data_02104c68
data_02104c68:
.zero 0xbcc-0xbbc
.globl data_02104c78
data_02104c78:
.zero 2
.globl data_02104c7a
data_02104c7a:
.zero 52
.globl data_02104cae
data_02104cae:
.zero 2
.globl data_02104cb0
data_02104cb0:
.zero 0xc40-0xc04
.globl data_02104cec
data_02104cec:
.zero 12
.globl data_02104cf8
data_02104cf8:
.zero 0xe70-0xc4c
#ifndef _WIN32
.section .note.GNU-stack,"",@progbits
#endif
