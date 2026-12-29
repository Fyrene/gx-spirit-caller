/* Ov002_StartDarkMagicianOfChaos: return -1 if 021ff500(arg0, arg1) fails, else forward
 * to 021f4a84. */
extern int check_Ov002_CanActivateWithListableCard(void *arg0, void *arg1);
extern int Ov002_StartOptionalActivation(void *arg0, void *arg1);

int Ov002_StartDarkMagicianOfChaos(void *arg0, void *arg1) {
    if (check_Ov002_CanActivateWithListableCard(arg0, arg1) == 0)
        return -1;
    return Ov002_StartOptionalActivation(arg0, arg1);
}

#include "adapter.h"
GX_RECORDS(Ov002_StartDarkMagicianOfChaos, 0)
