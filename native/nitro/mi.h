#pragma once
#include <string.h>
#include <stddef.h>
#include <stdint.h>
void *MI_CpuFill8(void *dst,int value,int bytes);
void MIi_CpuClearFast(uint32_t value,void *dst,size_t bytes);
void MIi_CpuClear16(uint16_t value,void *dst,size_t bytes);
void MIi_CpuCopyFast(const void *src,void *dst,size_t bytes);
#define Fill32 MIi_CpuClearFast
#define Copy32 MIi_CpuCopyFast
#define MIi_CpuCopy16 MIi_CpuCopyFast
