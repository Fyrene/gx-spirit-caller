#ifndef FIT_HANDLER_H
#define FIT_HANDLER_H
typedef struct {
    unsigned card;
    int (*fitsSlot)(void *,int,int);
} NativeFit;
const NativeFit *native_fit_handler(void *);
#endif
