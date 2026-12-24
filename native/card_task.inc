/* Run a blocking foreground call on its own native stack. Yield at each
 * crossed display boundary, preserving locals and caller-owned buffers.
 * Only the foreground owns the card clock. VBlank runs on the host stack. */
enum { CARD_STACK = 2*1024*1024 };
static int (*foreground)(void);
static int complete,inside;
static uint64_t boundary;
void card_begin_batch(void),card_finish_frame(void);
#ifdef _WIN32
#include <windows.h>
static void *display_stack,*loader_stack;
static int converted;
static void suspend_read(void) { SwitchToFiber(display_stack); }
static VOID WINAPI run_read(void *arg) {
    (void)arg;
    foreground();
    complete=1;
    suspend_read();
}
static int prepare_read(void) {
    converted=!IsThreadAFiber();
    display_stack=converted?ConvertThreadToFiber(NULL):GetCurrentFiber();
    if (!display_stack) return 0;
    loader_stack=CreateFiber(CARD_STACK,run_read,NULL);
    if (!loader_stack && converted) ConvertFiberToThread();
    return loader_stack!=NULL;
}
static int resume_read(void) { SwitchToFiber(loader_stack); return 1; }
static int release_read(void) {
    DeleteFiber(loader_stack);
    return !converted || ConvertFiberToThread();
}
#else
#include <ucontext.h>
#include <stdlib.h>
static ucontext_t display_stack,loader_stack;
static void suspend_read(void) {
    if (swapcontext(&loader_stack,&display_stack)<0) { perror("card yield"); abort(); }
}
static void run_read(void) { foreground(); complete=1; }
static int prepare_read(void) {
    if (getcontext(&loader_stack)<0) return 0;
    loader_stack.uc_stack.ss_sp=malloc(CARD_STACK);
    if (!loader_stack.uc_stack.ss_sp) return 0;
    loader_stack.uc_stack.ss_size=CARD_STACK;
    loader_stack.uc_stack.ss_flags=0;
    loader_stack.uc_link=&display_stack;
    makecontext(&loader_stack,run_read,0);
    return 1;
}
static int resume_read(void) { return swapcontext(&display_stack,&loader_stack)==0; }
static int release_read(void) { free(loader_stack.uc_stack.ss_sp); return 1; }
#endif
static void card_progress(void) {
    while (inside && elapsed>=boundary) {
        boundary+=FRAME;
        active=0;
        suspend_read();
        active=1;
    }
}
int card_task_running(void) { return foreground!=NULL; }
int card_resume(int (*call)(void)) {
    if (!foreground) {
        if (!prepare_read()) { fprintf(stderr,"Cannot allocate card task\n"); return -1; }
        foreground=call;
        complete=0;
        boundary=FRAME;
        card_begin_batch();
    }
    if (foreground!=call || inside) return -1;
    inside=1;
    int ok=resume_read();
    inside=0;
    if (ok && !complete) return 0;
    foreground=NULL;
    if (!release_read() || !ok) { fprintf(stderr,"Card context failure\n"); return -1; }
    elapsed%=FRAME; /* crossed intervals were already scanned out */
    card_finish_frame();
    return 1;
}
