extern char *GetSystemWork(void);
extern int Duelist_GetDuelCount(int);
extern int func_020197ac(int);

int func_02019820(int arg0) {
    GetSystemWork();
    if (Duelist_GetDuelCount(arg0) < 5) {
        goto ret0;
    }
    if (func_020197ac(arg0) > 0) {
        return 1;
    }
ret0:
    return 0;
}
