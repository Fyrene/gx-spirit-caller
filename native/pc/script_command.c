/* Main ScriptObject_RunCommand. Branch targets are pointers only after
 * lookup at a known operand site. Execution stays in the original C loop. */
#include "script_command.h"
#include "script_objects.h"
#include "script_data.h"
extern int ScriptObject_ReadOperand(void *, int, int);
extern int ScriptObject_Compare(void *, unsigned, int, int);
extern int Script_SetSharedValue(unsigned, unsigned);
static unsigned *target(const unsigned *operand) {
    unsigned *address = (unsigned *)duel_command_ref(operand);
    if (!address) {
        fputs("Invalid script target\n", stderr);
        abort();
    }
    return address;
}

/* 020214ac replaces a slot in place. It does not close the whole player,
 * notify a close callback, or add a new user. */
int pc_replace_script(PcScriptSlot *slot, unsigned *script, const PcScriptPools *pools) {
    if (!slot)
        slot = Script_GetCurrent();
    unsigned index = 0, count = 0;
    while (index < PC_SCRIPT_COUNT && script != duel_script_header(index))
        index++;
    const PcScriptPart *parts = duel_script_parts(index, &count);
    if (!script || !parts || count > 128 || (*script >> 24) != 0xf1)
        return 0;
    pc_release_parts(slot, pools);
    *slot = (PcScriptSlot){.script = script};
    pc_create_parts(slot, parts, count, pools);
    slot->unk8 |= 8;
    return 1;
}
int pc_run_command(PcScriptState *s, const PcScriptPools *pools) {
    int stop = 0;
    int done = 0;
    unsigned *start = s->pc;
    int mode5, mode6, mode9;
    unsigned word;
    int i;

    while (!stop && !done) {
        word = *s->pc;
        switch (word >> 24) {
        case 0x12:
            s->pc++;
            break;
        case 0xf0:
            stop = 1;
            break;
        case 0x10:
            for (i = 0; i < 4; i++) {
                if (!s->stack[i])
                    break;
            }
            if (i == 4)
                abort();
            s->stack[i] = s->pc + 2;
            s->pc = target(s->pc + 1);
            break;
        case 0x11:
            for (i = 3; i >= 0; i--) {
                if (s->stack[i])
                    break;
            }
            if (i < 0)
                abort();
            s->pc = s->stack[i];
            s->stack[i] = 0;
            break;
        case 0xf2:
            if (s->timer < ScriptObject_ReadOperand(s, (word >> 16) & 0xff, (unsigned short)word))
                stop = 1;
            else
                s->pc++;
            break;
        case 0xf5: {
            mode5 = (word >> 16) & 0xff;
            if (mode5 >= 0x20)
                ScriptObject_WriteLocalValue(s, mode5 - 0x20, (unsigned short)word);
            else if (mode5 < 0x1c)
                Script_SetSharedValue(mode5, (unsigned short)word);
            s->pc++;
            break;
        }
        case 0xf6: {
            int val;
            mode6 = (word >> 16) & 0xff;
            val = word & 0xff;
            if (mode6 >= 0x20)
                ScriptObject_WriteLocalValue(s, mode6 - 0x20, ScriptObject_ReadOperand(s, 1, val));
            else if (mode6 < 0x1c)
                Script_SetSharedValue(mode6, ScriptObject_ReadOperand(s, 1, val));
            s->pc++;
            break;
        }
        case 0xf7: {
            int val;
            val = (short)ScriptObject_ReadOperand(s, (word >> 16) & 0xff, (unsigned short)s->pc[1]);
            ScriptObject_Calculate(s, (word >> 8) & 0xff, word & 0xff, val);
            s->pc += 2;
            break;
        }
        case 0xf8:
            s->pc = target(s->pc + 1);
            break;
        case 0xf9: {
            int count, val;
            mode9 = (word >> 16) & 0xff;
            count = word & 0xff;
            val = (short)ScriptObject_ReadOperand(s, 1, (word >> 8) & 0xff);
            if (val < 0)
                stop = 1;
            else if (val >= count)
                s->pc += count + 1;
            else
                switch (mode9) {
                case 0:
                    s->pc = target(s->pc + val + 1);
                    break;
                case 1:
                    for (i = 0; i < 4; i++) {
                        if (!s->stack[i])
                            break;
                    }
                    if (i == 4)
                        abort();
                    s->stack[i] = s->pc + count + 1;
                    s->pc = target(s->pc + val + 1);
                    break;
                case 2:
                    if (!pc_replace_script(NULL, target(s->pc + val + 1), pools))
                        abort();
                    Script_SetRequestFlags(8);
                    stop = 1;
                    break;
                }
            break;
        }
        case 0xfa: {
            int val;
            val = (short)ScriptObject_ReadOperand(s, (word >> 16) & 0xff, (unsigned short)s->pc[1]);
            if (!ScriptObject_Compare(s, (word >> 8) & 0xff, word & 0xff, val))
                stop = 1;
            else
                s->pc += 2;
            break;
        }
        case 0xfb: {
            int val;
            val = (short)ScriptObject_ReadOperand(s, (word >> 16) & 0xff, (unsigned short)s->pc[1]);
            unsigned short timeout = s->pc[1] >> 16;
            if (ScriptObject_Compare(s, (word >> 8) & 0xff, word & 0xff, val))
                s->pc = target(s->pc + 2);
            else if (s->timer < timeout)
                stop = 1;
            else
                s->pc += 3;
            break;
        }
        case 0xfc:
            for (i = 0; i < 4; i++) {
                if (s->pc == s->active[i] || !s->active[i])
                    break;
            }
            if (i < 4)
                s->active[i] = s->pc;
            s->pc += 3;
            break;
        case 0xfd:
            for (i = 0; i < 4; i++)
                s->active[i] = 0;
            s->pc++;
            break;
        case 0xfe:
            s->pc++;
            if (!pc_replace_script(NULL, target(s->pc), pools))
                abort();
            Script_SetRequestFlags(8);
            stop = 1;
            break;
        case 0xff:
            switch (ScriptObject_ReadOperand(s, (word >> 16) & 0xff, (unsigned short)word)) {
            case 0:
                Script_SetRequestFlags(1);
                break;
            case 1:
                Script_SetRequestFlags(2);
                break;
            case 2:
                Script_SetRequestFlags(4);
                break;
            }
            stop = 1;
            s->pc++;
            done = 1;
            break;
        default:
            done = 1;
            break;
        }
        if (s->pc != start)
            s->timer = 0;
    }
    return stop;
}
