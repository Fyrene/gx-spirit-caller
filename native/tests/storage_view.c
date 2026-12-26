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
