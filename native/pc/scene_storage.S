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
.globl gSharedState_DuelWinsInMatch
gSharedState_DuelWinsInMatch:
.zero 0x28
.globl gSharedState_DuelistIds
gSharedState_DuelistIds:
.zero 0xbcc-0xbbc
.globl gSharedState_NameLanguages
gSharedState_NameLanguages:
.zero 2
.globl gSharedState_PlayerNames
gSharedState_PlayerNames:
.zero 52
.globl gSharedState_DeckLanguages
gSharedState_DeckLanguages:
.zero 2
.globl gSharedState_DeckNames
gSharedState_DeckNames:
.zero 0xc40-0xc04
.globl gDuelPlayerControls
gDuelPlayerControls:
.zero 12
.globl gDuelDecks
gDuelDecks:
.zero 0xe70-0xc4c
#ifndef _WIN32
.section .note.GNU-stack,"",@progbits
#endif
