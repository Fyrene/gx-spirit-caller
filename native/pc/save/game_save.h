#pragma once
#include "backup.h"
int Save_CheckBackup(void);
int Save_Exists(void);
int Save_Write(void);
int Save_Read(void);
unsigned Save_GetChecksum(unsigned char *data, unsigned length);
void pc_save_detach(void);
void Sleep_SetDisabled(int value);
int Sleep_IsDisabled(void);
