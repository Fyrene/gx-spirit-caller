#pragma once
typedef struct FsFileId { struct FSArchive *archive; unsigned fileId; } FsFileId;
void FS_InitFile(void *file);
int FS_OpenFile(void *file,const void *name);
int LocalizedFile_Open(void *file,const char *name);
int FS_CloseFile(void *file);
int FS_SeekFile(void *file,int offset,int origin);
int card_open_localized(void *file,const char *path);
