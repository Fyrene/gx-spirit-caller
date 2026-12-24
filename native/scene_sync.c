/* Cooperative scene services. Only participating host callers share this
 * exclusion domain. No CPU interrupt emulation or asynchronous IRQ source. */
#include <stdatomic.h>
#include <stdlib.h>
#include <nitro/os_irq.h>
#include <nitro/os_cache.h>
static atomic_flag gate=ATOMIC_FLAG_INIT;
static _Thread_local int masked;
int OS_DisableIrq(void) {
    if (masked) return masked;
    while (atomic_flag_test_and_set_explicit(&gate,memory_order_acquire)) {}
    masked=0x80;
    return 0;
}
int OS_RestoreIrq(int saved) {
    int old=masked;
    if (saved!=0 && saved!=0x80) abort();
    if (saved) OS_DisableIrq();
    else if (old) {
        masked=0;
        atomic_flag_clear_explicit(&gate,memory_order_release);
    }
    return old;
}
/* Coherent CPU memory only. Publication and consumption barriers replace
 * cache maintenance. These do not accept GPU or guest addresses. */
static void check_range(const void *p,unsigned size) { if (!p && size) abort(); }
void DC_FlushRange(const void *p,unsigned size) {
    check_range(p,size);
    atomic_thread_fence(memory_order_seq_cst);
}
void DC_InvalidateRange(void *p,unsigned size) {
    check_range(p,size);
    atomic_thread_fence(memory_order_acquire);
}
void DC_StoreRange(const void *p,unsigned size) {
    check_range(p,size);
    atomic_thread_fence(memory_order_release);
}
void DC_StoreAll(void) { atomic_thread_fence(memory_order_release); }
void DC_WaitWriteBufferEmpty(void) { atomic_thread_fence(memory_order_seq_cst); }
