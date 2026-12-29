// All original accessors see the same task, stack, flags and instruction cursor.
#include <stdio.h>
#include <stddef.h>
#include <stdint.h>
#define func_ov000_021b1444 run_block
#include "build/vm_1444.inc"
#undef func_ov000_021b1444

_Alignas(8) unsigned char vm_ram[0x2100];
_Static_assert(offsetof(struct OverlayWork,flags)==0x1f74 &&
    offsetof(struct OverlayState,code)==0xfa0 &&
    offsetof(struct OverlayState,sp)+0xfb4==offsetof(struct OverlayWork,sp),
    "EUR VM offsets");

int (*data_ov000_021b68ec[54])(int *);
struct ArgCount gOv000_CommandNames_ArgumentCount[54];
struct Command data_ov000_021b69c4[54];
static unsigned char args[54];

int script_load(FILE *f) {
    if (fread(args,1,sizeof args,f)!=sizeof args) return 0;
    for (int i=0;i<54;i++)
        gOv000_CommandNames_ArgumentCount[i].argc=data_ov000_021b69c4[i].argc=args[i];
    return 1;
}
int script_pc(void) { return data_ov000_021c7c8c.pc; }

// Check both arms through the next yield, without invoking a handler. Reject
// unbound handlers and unsupported control flow before the VM touches memory.
static int valid_path(const struct Instruction *code,unsigned count,int pc,int sp,
                      unsigned *budget,unsigned depth) {
    const struct OverlayWork *work=&data_ov000_021c7c8c;
    int literal=0;
    if (depth>32) return 0;
    while (*budget && (unsigned)pc<count && (unsigned)sp<2000) {
        --*budget;
        struct Instruction ins=code[pc++];
        int previous_literal=literal;
        literal=0;
        switch (ins.op) {
        case 0: sp++; literal=1; break;
        case 1:
            if (ins.a==6) { // equality
                if (sp<2) return 0;
                --sp;
            } else if (ins.a || !sp || !previous_literal || code[pc-2].a==INT32_MIN) return 0;
            break;
        case 5:
#ifdef GX_MAP_QUEUE
            if (ins.b==38 && (args[38]!=2 || pc<3 || code[pc-3].op!=0 ||
                (unsigned)code[pc-3].a>=32 || !previous_literal)) return 0;
            if (ins.b==39) return 0;
#endif
            return (unsigned)ins.b<54 && data_ov000_021b68ec[ins.b] && sp>=args[ins.b];
        case 6: // Expressions consume their arguments and push one result.
#ifdef GX_MAP_QUEUE
            if (ins.b==39) {
                if (!data_ov000_021b68ec[39] || args[39]!=1 || sp<1 || !previous_literal ||
                    (unsigned)code[pc-2].a>=32) return 0;
                break;
            }
#endif
            // Command 11 reads the selection and takes no arguments.
            if (ins.b!=11 || !data_ov000_021b68ec[11] || args[11]) return 0;
            ++sp;
            break;
        case 7: // Only a root return can terminate a block.
            return !ins.a && !ins.b && sp>0 && !data_ov000_021c9bcc[0] &&
                   !work->stack[1] && pc==(int)count;
        case 8: if ((unsigned)ins.a>=2000) return 0;
            sp+=ins.a; break;
        case 9: if (!ins.a) return 0;
            pc=ins.a; break;
        case 10:
            if (!sp || ins.a<=0) return 0;
            if (!valid_path(code,count,ins.a,--sp,budget,depth+1)) return 0;
            break;
        default: return 0;
        }
    }
    return 0;
}

static int script_ready(void) {
    struct OverlayWork *work=&data_ov000_021c7c8c;
    int pc=work->pc,sp=work->sp;
    struct Instruction *code=card_handle(data_ov000_021c8c40.code);
    size_t bytes=card_length(code);
    if (!bytes || bytes%sizeof *code) return 0;
    unsigned count=bytes/sizeof *code;
    unsigned budget=count;
    return valid_path(code,count,pc,sp,&budget,0);
}

extern void event_fault(void);
void func_ov000_021b1444(void) {
    if (!script_ready()) { event_fault(); return; }
    if (script_pc()==0)
        fprintf(stderr,"VM started handle=%u\n",data_ov000_021c8c40.code);
    run_block();
}
