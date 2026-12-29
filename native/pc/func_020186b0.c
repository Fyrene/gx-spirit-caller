/* Story_HandleChapter45: the last of the 45 steps that Story_DispatchChapter calls, and an empty one. The original
 * still makes the test that the other steps start with, without using the result. */
typedef struct {
    char pad0[0x8d8];
    unsigned int unk8d8 : 1;
    unsigned int rest : 31;
} SystemWork;

extern SystemWork *GetSystemWork(void);

void Story_HandleChapter45(int *unused) {
    (void)unused;
    if (GetSystemWork()->unk8d8 == 0) return;
}
