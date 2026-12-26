#include "menu.h"
#include "font.h"
#include <string.h>
extern int func_ov002_021afbc4(void), Card_IsMonster(int), Card_GetAttack(int), Card_GetDefence(int);
extern unsigned Card_GetLevel(int);
extern char *Card_GetName(int);
extern unsigned char host_obj_tiles[2][0x40000];
extern void func_ov002_022ac610(u8 *, int, int, u8 *);
void func_ov002_022ac67c(PcMenu *m) {
    int count = func_ov002_021afbc4();
    if (count > 6)
        count = 6;
    Text_InitArea(&gTextState, 4, 2);
    u8 *dst = host_obj_tiles[1] + 0xde80;
    u8 *icons = host_obj_tiles[1] + 0x10e80;
    u8 *digits = icons + 256;
    for (int i = 0; i < count; i++, dst += 512) {
        int id = func_ov002_022abf88(m, m->scroll + i);
        if (m->sort == 0 || m->sort == 1 || m->sort == 5) {
            memset(dst, 0, 512);
            char text[5] = {0};
            const char *name = Card_GetName(id);
            for (int j = 0; j < 4 && name[j]; j++)
                text[j] = name[j];
            for (int n = 4; n >= 1; n--) {
                text[n] = 0;
                func_02005188(&gTextState, text, (char *)dst, 4, 2, 12);
                if (Text_IsFinished(&gTextState))
                    break;
            }
        } else if (m->sort >= 2 && m->sort <= 4 && Card_IsMonster(id)) {
            memset(dst, 0, 512);
            int level = m->sort == 4;
            int x = level ? 20 : 26;
            func_ov002_022ac610(dst, level ? 6 : 0, 8, icons + (m->sort - 2) * 64);
            int value = level          ? (int)Card_GetLevel(id)
                        : m->sort == 2 ? Card_GetAttack(id)
                                       : Card_GetDefence(id);
            do {
                func_ov002_022ac610(dst, x, 6, digits + value % 10 * 64);
                x -= 6;
                value /= 10;
            } while (value);
        }
    }
}
