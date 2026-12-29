/* SysWork_GetDuelistThunk: minimal pass-through thunk to SysWork_GetDuelist. */

extern int SysWork_GetDuelist(void);

int SysWork_GetDuelistThunk(void *p) {
    (void)p;
    return SysWork_GetDuelist();
}
