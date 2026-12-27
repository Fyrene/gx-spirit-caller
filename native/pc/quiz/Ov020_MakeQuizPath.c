#include "game/ov020_core.h"
#include <nitro/std.h>

#include <string.h>

extern const char *gOv020_QuizFiles[];

/* Writes the path of one of the quiz files, with the letter of the current language in place of
 * the "#". */
void Ov020_MakeQuizPath(char *path, int file) {
    char *mark;

    STD_CopyString(path, gOv020_QuizFiles[file]);
    mark = strchr(path, '#');
    *mark = "JEGFIS"[gSave.language];
}
