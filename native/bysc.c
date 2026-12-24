#include <stdio.h>
#include "bysc.h"
#include <string.h>

// The chapter scripts use a single frame and only comparisons and negation.
// Reject unsupported operations before the original evaluator touches its stack.
static int arity(int command) {
    switch (command) {
    case 2: case 10: case 16: case 25: case 29: case 31: case 42:
    case 44: case 48: case 50: return 0;
    case 6: case 13: case 17: case 30: case 32: case 33: case 34: case 35:
    case 43: case 45: case 46: case 49: case 53: return 1;
    case 1: case 3: case 4: case 7: case 8: case 28: case 47: return 2;
    case 9: case 21: case 22: case 40: case 51: return 3;
    case 5: case 20: return 4;
    default: return -1;
    }
}

int bysc_step(ScriptVM *work,const Script *script,int answer,int saved,Event *event) {
    int *stack=work->stack,*base=work->base,*lhs;
    int sp=work->sp,pc=work->pc;
    unsigned *flags=&work->flags;
    *event=(Event){0};
    for (int budget=4096;budget;budget--) {
        if ((unsigned)pc>=script->count || (unsigned)sp>=32) return -1;
        Instruction ins=story.code[script->start+pc++];
        int argc=0;
        switch (ins.op) {
        case 0: break;
        case 1:
            if (ins.a==0) {
                if (sp<=5 || stack[sp-1]==INT32_MIN) return -1;
            } else if ((ins.a!=6 && ins.a!=9) || sp<7) return -1;
            break;
        case 2: case 3:
            if (ins.a || ins.b<2 || ins.b>=5 || (ins.op==3 && sp<=5)) return -1;
            break;
        case 5:
            argc=arity(ins.b);
            // CH16_1_3 omits the argument on its trailing transition.
            if (ins.b==49 && sp==5 && script->chapter==16 && script->variant==3) argc=0;
            if (argc<0 || sp!=5+argc) return -1;
            break;
        case 6:
            if (ins.b!=11 && ins.b!=18 && ins.b!=52) return -1;
            break;
        case 7:
            if (sp<5 || ins.a || ins.b || base[0]!=0 || stack[1]!=0) return -1;
            break;
        case 8:
            if (sp || ins.a!=5) return -1;
            break;
        case 9: case 10:
            if ((unsigned)ins.a>=script->count || (ins.op==10 && sp<=5)) return -1;
            break;
        default: return -1;
        }
#include "build/bysc.inc"
        if (!pc) goto done;
    }
    return -1;
done:
    work->sp=sp;
    work->pc=pc;
    return (*flags&0x80000)?0:1;
}

// Exercise the dialogue programs independently of their map conditions.
// Feed alternate answers once, then accept repeated prompts.
int bysc_test(void) {
    unsigned messages=0,duels=0,offers=0;
    for (int i=0;i<SCRIPT_COUNT;i++) {
        const Script *script=&story.scripts[i];
        for (int alternate=0;alternate<=1;alternate++) {
            ScriptVM vm={0};
            int answer=1,choices=0,played=0;
            for (int steps=0;;steps++) {
                Event event;
                int status=bysc_step(&vm,script,answer,alternate,&event);
                if (steps>=1024 || status<0) {
                    fprintf(stderr,"CH%02u_%u_%u pc=%d sp=%d\n",script->chapter,
                            script->part,script->variant,vm.pc,vm.sp);
                    return 39;
                }
                if (!status) break;
                if (event.command==1) {
                    if (event.args[0]<1 || event.args[0]>LINE_COUNT) return 40;
                    messages++;
                }
                if (event.command==9) answer=alternate && !choices++?2:1;
                if (event.command==20) {
                    if (route_next(i,1)<0 || route_next(i,2)<0) return 41;
                    played=1;
                    duels++;
                }
            }
            if (!alternate && played) offers++;
            if (!played && route_next(i,0)==ROUTE_RETRY && !script->variant && !alternate)
                return 42;
        }
    }
    printf("BYSC scripts=%d runs=%d messages=%u duel requests=%u\n",
           SCRIPT_COUNT,2*SCRIPT_COUNT,messages,duels);
    // Four offers may be declined without a second prompt.
    return offers==42 && duels==80?0:41;
}
