/* Exercise the original field symbol from a separate consumer. Within
 * a single C unit compilers may assume independent extern objects never
 * overlap. Production logic should use the typed owner in that case. */
#include <string.h>
extern unsigned char gOv002_BattleSides[];
int read_battle_side(void)
{
    int side;
    memcpy(&side,gOv002_BattleSides,sizeof side);
    return side;
}

/* The ritual controller and old slot readers share the same 128 words. */
extern unsigned short data_ov002_022ce720[];
void write_target_word(int i, unsigned short value)
{
    data_ov002_022ce720[i]=value;
}
unsigned short read_target_word(int i)
{
    return data_ov002_022ce720[i];
}
