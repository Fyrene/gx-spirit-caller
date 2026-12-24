#pragma once
void FS_InitFile(void *file);
int FS_OpenFile(void *file,const void *name);
int FS_CloseFile(void *file);
int FS_SeekFile(void *file,int offset,int origin);
