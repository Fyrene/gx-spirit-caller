#include "backup.h"
#include "game_save.h"
#include <fcntl.h>
#include <stdio.h>
#include <string.h>
#include <sys/stat.h>
#ifdef _WIN32
#include <io.h>
#else
#include <unistd.h>
#endif

static int device = -1;
static int writable;

int pc_backup_close(void) {
    if (device < 0)
        return 0;
    int fd = device;
    device = -1;
    writable = 0;
    pc_save_detach();
    return close(fd) == 0;
}

static int position(unsigned address, size_t count) {
    return device >= 0 && address <= PC_BACKUP_SIZE && count <= PC_BACKUP_SIZE - address &&
           lseek(device, address, SEEK_SET) == (long)address;
}
int pc_backup_read(unsigned address, void *target, size_t count) {
    return position(address, count) && read(device, target, count) == (long)count;
}
int pc_backup_write(unsigned address, const void *source, size_t count) {
    return writable && position(address, count) && write(device, source, count) == (long)count;
}
int pc_backup_flush(void) {
    if (!writable)
        return 0;
#ifdef _WIN32
    return _commit(device) == 0;
#else
    return fsync(device) == 0;
#endif
}

int pc_backup_open_readonly(const char *path) {
    if (device >= 0 || !path)
        return 0;
    int flags = O_RDONLY;
#ifdef _WIN32
    flags |= O_BINARY;
#endif
    device = open(path, flags);
    if (device < 0)
        return 0;
    if (lseek(device, 0, SEEK_END) == PC_BACKUP_SIZE)
        return 1;
    pc_backup_close();
    return 0;
}

int pc_backup_create(const char *path) {
    if (device >= 0 || !path)
        return 0;
    int flags = O_RDWR | O_CREAT | O_EXCL;
#ifdef _WIN32
    flags |= O_BINARY;
#endif
    device = open(path, flags, 0600);
    if (device < 0)
        return 0;
    writable = 1;
    unsigned char erased[4096];
    memset(erased, 0xff, sizeof erased);
    for (unsigned pos = 0; pos < PC_BACKUP_SIZE; pos += sizeof erased) {
        if (!pc_backup_write(pos, erased, sizeof erased)) {
            pc_backup_close();
            return 0;
        }
    }
    return 1;
}

int pc_backup_writable(void) { return writable; }
