#pragma once

/* Opaque file records defined by src/main/GraphicsFile_FindBlock.c. */
struct Header;
struct Block;
struct Block *GraphicsFile_FindBlock(struct Header *, unsigned);
unsigned short *GraphicsFile_GetPalette(void *);
