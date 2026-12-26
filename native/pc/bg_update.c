#include "script_bg.h"
#include "script_command.h"
#include "script_data.h"
#include "resources.h"
#include "nitro/mi.h"
#include <stdlib.h>
#include <stdio.h>
#include <limits.h>
extern void *func_02022290(int);
extern int ScriptObject_ReadOperand(void *, int, int);
static int operand(PcScriptState *s, unsigned mode, unsigned value) {
    return ScriptObject_ReadOperand(s, mode, (unsigned short)value);
}
static unsigned adjust(unsigned base, unsigned offset) {
    return offset == 0x80000000u ? base : base + offset;
}
int pc_update_bg(PcScriptBg *o, const PcScriptPools *pools) {
    PcScriptState *s = &o->state;
    unsigned *initial = s->pc;
    int stop = 0;
    while (!stop && !pc_run_command(s, pools)) {
        unsigned *p = s->pc, word = *p, mode = (word >> 16) & 255;
        switch (word >> 24) {
        case 0x70:
        case 0x71: {
            const unsigned *r = duel_bg_at(p + 1, operand(s, mode, word));
            if (!r) {
                fputs("Invalid background record reference\n", stderr);
                abort();
            }
            PcBgInput in = {.name = duel_command_ref(r),
                            .colors = r[1],
                            .size = r[1] >> 8,
                            .offset = r[2],
                            .palette = (int)r[3],
                            .position = {.x = (int)r[4], .y = (int)r[5], .z = (int)r[6]},
                            .flags = r[7]};
            if (word >> 24 == 0x71) {
                in.offset = adjust(r[2], p[2]);
                in.palette = (int)adjust(r[3], p[3]);
            }
            func_020278dc(o, &in);
            o->record = r;
            s->pc += word >> 24 == 0x71 ? 4 : 2;
            break;
        }
        case 0x72:
            if (!o->record)
                abort();
            if (p[1] != 0x80000000u)
                o->input.offset = o->record[2] + p[1];
            if (p[2] != 0x80000000u)
                o->input.palette = (int)(o->record[3] + p[2]);
            s->pc += 3;
            break;
        case 0x73:
            if (o->busy) {
                Query q = {0, o, 0};
                func_02022d54(&q);
            }
            func_02027ddc(o);
            s->pc++;
            break;
        case 0x74:
            o->layer = operand(s, mode, word);
            s->pc++;
            break;
        case 0x75:
            o->visible = operand(s, mode, word);
            func_02027ee4(o);
            s->pc++;
            break;
        case 0x76:
            o->position.x = (short)operand(s, mode, p[1]) * 16;
            o->position.y = (short)operand(s, mode, p[1] >> 16) * 16;
            o->motion.vector = o->position;
            s->pc += 3;
            break;
        case 0x77:
            stop = func_02022644(s, &o->motion, &o->position);
            break;
        case 0x78:
            o->priority = operand(s, mode, word);
            func_02028024(o);
            s->pc++;
            break;
        case 0x4e:
            switch (mode & 15) {
            case 0:
                o->input.name = duel_command_ref(p + 1);
                if (p[1] && !o->input.name)
                    abort();
                s->pc += 2;
                break;
            case 1:
                o->input.name = duel_path_ref(p + 1, operand(s, mode >> 4, word));
                s->pc += 2;
                break;
            case 2:
                o->input.name = func_02022290(operand(s, mode >> 4, word));
                s->pc++;
                break;
            default:
                abort();
            }
            func_02027e44(o);
            break;
        case 0x6b:
            s->pc += 4;
            break;
        case 0x6c: {
            if (o->busy) {
                stop = 1;
                break;
            }
            unsigned size = p[2];
            if (size > 0x8000 || (size & 1))
                abort();
            unsigned a = operand(s, mode, p[3]), b = operand(s, mode, p[3] >> 16),
                     c = operand(s, mode, p[4]);
            void *buf = Task_PostLocked(size, 4, 0);
            MIi_CpuClear16((unsigned short)(a | (b << 5) | (c << 10)), buf, size);
            func_0202813c(o, buf, o->input.palette + p[1], size);
            Task_InvokeLocked(buf);
            s->pc += 5;
            break;
        }
        case 0x6d: {
            int value = operand(s, mode >> 4, p[1]);
            int duration = (short)operand(s, mode & 15, p[1] >> 16);
            func_02028238(o, value, duration);
            s->pc += 2;
            break;
        }
        case 0x6e:
            if (o->busy)
                stop = 1;
            else
                s->pc++;
            break;
        default:
            fprintf(stderr, "Invalid BG command %08x\n", word);
            abort();
        }
        if (s->pc != initial)
            s->timer = 0;
    }
    if (o->active && o->motion.active)
        func_0202290c(s, &o->motion, &o->position);
    s->timer++;
    return 1;
}
