#pragma once
/* EUR readers borrow one buffer. A subsequent uncached text lookup can
 * overwrite the returned string, including a Japanese card reading. */
extern int gTextReadBuffer[256];
