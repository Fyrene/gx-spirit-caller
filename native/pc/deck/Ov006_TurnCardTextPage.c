#include "game/ov006_core.h"

int Ov006_TurnCardTextPage(CardInfo *info) {
    (void)info;
    CardText_TurnPage();
    return 1;
}
