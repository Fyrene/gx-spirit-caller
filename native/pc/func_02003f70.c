#include "font.h"
#include <stdlib.h>
static inline int charWidth(unsigned char *widths, int ch) {
    return (widths[ch >> 1] >> ((ch & 1) << 2)) & 15;
}

void Text_LayoutSingleByte(TextState *ctx, char *text, char *a2, int x, int y, int size, PcDrawGlyph draw) {
    unsigned char *widths;
    char *p;
    char *end;
    int sum;
    char *q;
    int pos;
    int advance;
    int once;
    int line;
    int c;
    int cw;
    unsigned right;
    unsigned bottom;
    if (ctx->delay != 255)
        pos = ctx->cursor;
    else
        pos = 0;
    once = ctx->delay != 255;
    advance = ctx->advance;
    if (advance == 0) {
        if (ctx->fixed)
            advance = size / 2;
        else
            advance = 0;
    }
    line = ctx->lineHeight ? ctx->lineHeight : size;
    right = ctx->marginRight;
    bottom = ctx->marginBottom;
    switch (size) {
    case 8:
        widths = gTextSettings.widths[0];
        break;
    case 10:
        widths = gTextSettings.widths[1];
        break;
    case 12:
        widths = gTextSettings.widths[2];
        break;
    case 14:
        widths = gTextSettings.widths[3];
        break;
    case 16:
        widths = gTextSettings.widths[4];
        break;
    default:
        abort();
    }
    if (!widths && !advance)
        abort();
    ctx->rest = 0;
    ctx->full = 0;
    while ((c = *text) != 0) {
        sum = 0;
        p = text + 1;
        end = 0;
        if (c == 10) {
            pos = 0;
            y += line;
            text = p;
            if (!(ctx->flags & TEXT_ONE_LINE))
                continue;
            break;
        }
        if (c == 32) {
            if (pos > 0) {
                pos += (ctx->flags & PC_TEXT_CUSTOM_SPACE) ? ctx->space : advance ? advance : size >> 1;
                if (x + pos + right > ctx->width * 8) {
                    pos = 0;
                    y += line;
                    if ((ctx->flags & TEXT_ONE_LINE))
                        break;
                }
            }
            text++;
            continue;
        }
        if (c == 64) {
            c = *p;
            text = p;
            if (c >= 48 && c <= 57) {
                int col = (15 - (c - 48)) & 15;
                text = p + 1;
                gTextSettings.colour = col;
                ctx->colour = col;
                continue;
            }
        }
        switch (c) {
        case 44:
        case 45:
        case 46:
        case 47:
        case 133:
            end = p;
            break;
        }
        if (end == 0) {
            do {
                switch ((unsigned char)*p) {
                case 44:
                case 45:
                case 46:
                case 47:
                case 133:
                    p++;
                    end = p;
                    break;
                case 32:
                    switch ((unsigned char)p[1]) {
                    case 33:
                    case 58:
                    case 59:
                    case 63:
                        p += 2;
                        break;
                    default:
                        end = p;
                        break;
                    }
                    break;
                case 0:
                case 10:
                case 40:
                case 64:
                    end = p;
                    break;
                default:
                    p++;
                    break;
                }
            } while (end == 0);
        }
        {
            char *q = text;
            while (q != p) {
                int w;
                if (advance != 0)
                    w = advance;
                else {
                    int ch = (unsigned char)*q;
                    w = charWidth(widths, ch);
                }
                sum += w;
                q++;
            }
        }
        if ((unsigned char)*p == 64 && (unsigned char)p[1] >= 48 && (unsigned char)p[1] <= 57) {
            char *q = p + 2;
            while (q != 0 && (c = (unsigned char)*q) != 0) {
                switch (c) {
                case 44:
                case 45:
                case 46:
                case 47:
                case 133:
                    sum += advance ? advance : charWidth(widths, c);
                    q = 0;
                    break;
                case 32:
                    switch ((unsigned char)q[1]) {
                    case 33:
                    case 58:
                    case 59:
                    case 63:
                        sum += (ctx->flags & PC_TEXT_CUSTOM_SPACE) ? ctx->space
                               : advance                           ? advance
                                                                   : size >> 1;
                        sum += advance ? advance : charWidth(widths, *(unsigned char *)(q + 1));
                        q += 2;
                        break;
                    default:
                        q = 0;
                        break;
                    }
                    break;
                case 64:
                    q += 2;
                    break;
                case 0:
                case 10:
                case 40:
                    q = 0;
                    break;
                default:
                    sum += advance ? advance : charWidth(widths, c);
                    q++;
                    break;
                }
            }
        }
        if (x + pos + sum + right > ctx->width * 8) {
            if (pos > 0) {
                pos = 0;
                y += line;
                if ((ctx->flags & TEXT_ONE_LINE))
                    break;
            }
            if (x + pos + sum + right > ctx->width * 8) {
                if (y + line * 2 + bottom > ctx->height * 8) {
                    ctx->full = 1;
                    break;
                }
            }
        }
        if (y + line + bottom > ctx->height * 8) {
            ctx->full = 1;
            break;
        }
        {
            q = text;
            while (q != p) {
                if (advance != 0)
                    cw = advance;
                else {
                    int ch = (unsigned char)*q;
                    cw = charWidth(widths, ch);
                }
                if (x + pos + cw + right > ctx->width * 8) {
                    pos = 0;
                    y += line;
                    if ((ctx->flags & TEXT_ONE_LINE)) {
                        text = q;
                        goto finish;
                    }
                }
                draw(ctx, (unsigned char)*q, a2, x + pos, y, size);
                pos += cw;
                if (once) {
                    text = q + 1;
                    break;
                }
                q++;
            }
        }
        if (once)
            break;
        text = end;
    }
finish:
    ctx->rest = text;
    ctx->x = x + pos;
    ctx->y = y;
}
