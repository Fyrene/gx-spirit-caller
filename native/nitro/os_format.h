#pragma once
#include <stdio.h>
#define OS_SPrintf(out,fmt,...) sprintf((char *)(out),(const char *)(fmt), ##__VA_ARGS__)
