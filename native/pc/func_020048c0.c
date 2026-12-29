#include "font.h"
#include <stdlib.h>
extern int Text_IsForbiddenLineStart(unsigned char *p);
/* A terminal NUL has no second byte. The punctuation reader requires a full pair. */

/* Wrap to the next line, then draw there or stop. A plain `if (stopLine) break;`
   compiles to the opposite branch order, so the jump to drawGlyph is needed. */
#define NEW_LINE()                                                                                     \
    x = ctx->margin;                                                                                   \
    y += line;                                                                                         \
    if (!(ctx->flags & TEXT_ONE_LINE))                                                                 \
        goto drawGlyph;                                                                                \
    break
#define SKIP_CHAR(p)                                                                                   \
    do {                                                                                               \
        p += 2;                                                                                        \
    } while (*p == '@' && p[1])

void Text_LayoutMixedWidth(TextState *ctx, signed char *text, char *arg, int baseX, int y, int size,
                   PcDrawGlyph draw) {
    int x;
    int line;
    int advance, one;
    unsigned int padX, padY;
    unsigned char *widths;
    int ch, step, code;
    int right;
    signed char *next, *scan;

    x = ctx->delay != 255 ? ctx->cursor : 0;
    one = ctx->delay != 255;
    advance = ctx->advance != 0 ? ctx->advance : size;
    line = ctx->lineHeight != 0 ? ctx->lineHeight : size;
    padX = ctx->marginRight;
    padY = ctx->marginBottom;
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
    if (!widths && !ctx->fixed)
        abort();
    ctx->rest = 0;
    ctx->full = 0;
    while ((ch = *text) != 0) {
        switch (ch) {
        case 10:
            x = ctx->margin;
            y += line;
            text++;
            if (!(ctx->flags & TEXT_ONE_LINE))
                continue;
            goto done;
        case 32:
            if (x > ctx->margin) {
                x += (ctx->flags & PC_TEXT_CUSTOM_SPACE) ? ctx->space
                                                         : (ctx->advance ? ctx->advance : size >> 1);
                if (baseX + x + padX > ctx->width * 8) {
                    x = ctx->margin;
                    y += line;
                    if ((ctx->flags & TEXT_ONE_LINE))
                        goto done;
                }
            }
            text++;
            continue;
        case 64:
            ch = *++text;
            if (ch >= '0' && ch <= '9') {
                int color = (15 - (ch - '0')) & 15;
                gTextSettings.colour = color;
                text++;
                ctx->colour = color;
                continue;
            }
            break;
        case 9:
            ctx->margin = x & 255;
            text++;
            continue;
        case 13:
            ctx->margin = 0;
            text++;
            continue;
        default:
            break;
        }
        if (ch >= 0) {
            code = (unsigned char)ch;
            if (ctx->fixed)
                step = advance >> 1;
            else
                step = (widths[code >> 1] >> ((code & 1) * 4)) & 15;
            next = text + 1;
            if (baseX + x + step + padX > ctx->width * 8) {
                NEW_LINE();
            }
        } else {
            if (!text[1])
                abort();
            code = ((unsigned char)ch << 8) | (unsigned char)text[1];
            step = advance;
            next = text + 2;
            right = baseX + x;
            if (size + right + padX > ctx->width * 8) {
                NEW_LINE();
            } else if (x + size + size + baseX + padX > ctx->width * 8) {
                scan = text;
                SKIP_CHAR(scan);
                if (*scan < 0 && Text_IsForbiddenLineStart((unsigned char *)scan)) {
                    NEW_LINE();
                } else if (code == 0x8169 || code == 0x8175) {
                    NEW_LINE();
                }
            } else if (right + size * 3 + padX > ctx->width * 8) {
                scan = text;
                if (code == 0x8169 || code == 0x8175) {
                    SKIP_CHAR(scan);
                    if (*scan != 0) {
                        SKIP_CHAR(scan);
                        if (*scan < 0 && Text_IsForbiddenLineStart((unsigned char *)scan)) {
                            NEW_LINE();
                        }
                    }
                } else {
                    SKIP_CHAR(scan);
                    if (*scan < 0 && Text_IsForbiddenLineStart((unsigned char *)scan)) {
                        SKIP_CHAR(scan);
                        if (*scan < 0 && Text_IsForbiddenLineStart((unsigned char *)scan)) {
                            NEW_LINE();
                        }
                    }
                }
            } else if (right + size * 4 + padX > ctx->width * 8) {
                scan = text;
                if (code == 0x8169 || code == 0x8175) {
                    SKIP_CHAR(scan);
                    if (*scan != 0) {
                        SKIP_CHAR(scan);
                        if (*scan < 0 && Text_IsForbiddenLineStart((unsigned char *)scan)) {
                            SKIP_CHAR(scan);
                            if (*scan < 0 && Text_IsForbiddenLineStart((unsigned char *)scan)) {
                                NEW_LINE();
                            }
                        }
                    }
                }
            }
        }
    drawGlyph:
        if (y + line + padY > ctx->height * 8) {
            ctx->full = 1;
            break;
        }
        draw(ctx, code, arg, baseX + x, y, size);
        x += step;
        text = next;
        if (one)
            break;
    }
done:
    ctx->rest = (char *)text;
    ctx->x = baseX + x;
    ctx->y = y;
}
