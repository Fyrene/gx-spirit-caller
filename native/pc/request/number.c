#include "request.h"
#include "prompt_text.h"
#include <stdio.h>
void pc_request_number(char out[256], const char *format, int value) {
    char digits[16];
    snprintf(digits, sizeof digits, "%d", value);
    pc_expand_text(out, format, "%d", digits);
}
