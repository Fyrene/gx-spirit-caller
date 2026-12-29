#include "game/alarm_ops.h"
#include "game/system_start.h"
#include "game/thread_ops.h"
#include <nitro/fs.h>
#include "game/file_system.h"

extern int File_ReadInTimedChunks(int *pos, void *buf, int len, int wait);

#ifdef GX_DIRECT
/* The host SDK stores an opaque, possibly unaligned Nitro handle. */
extern int card_file_position(const void *file);
int File_Read(void *file, void *dst, int length) {
#else
int File_Read(FsFile *file, void *dst, int length) {
#endif
    int pos;
    int wrap;
    int n;
    int flag = 1;

    if (!OS_IsThreadAvailable() || !Os_IsTickInitialised() || !OS_IsAlarmAvailable()) {
        flag = 0;
    }

#ifdef GX_DIRECT
    pos = card_file_position(file);
#else
    pos = file->open.file.position;
#endif
    wrap = pos & 0x1ff;
    if (wrap != 0) {
        wrap = 0x200 - wrap;
        if (length <= wrap) {
            return File_ReadInTimedChunks(&pos, dst, length, flag);
        }
        n = File_ReadInTimedChunks(&pos, dst, wrap, flag);
        if (wrap != n) {
            return wrap;
        }
        pos = pos + wrap;
        dst = (char *)dst + wrap;
        length = length - wrap;
    }
    return wrap + File_ReadInTimedChunks(&pos, dst, length, flag);
}
