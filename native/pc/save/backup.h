#pragma once
#include <stddef.h>

enum { PC_BACKUP_SIZE = 0x40000, PC_SAVE_BYTES = 0x1b0c };
/* No implicit file selection. Only a newly created file can receive writes. */
int pc_backup_create(const char *path);
int pc_backup_open_readonly(const char *path);
int pc_backup_close(void);
int pc_backup_read(unsigned address, void *target, size_t count);
int pc_backup_write(unsigned address, const void *source, size_t count);
int pc_backup_flush(void);
int pc_backup_writable(void);
