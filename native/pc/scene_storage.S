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
.zero 0xe70-0xbbc
#ifndef _WIN32
.section .note.GNU-stack,"",@progbits
#endif
