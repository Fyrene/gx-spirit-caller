#include "game/ov006_core.h"

int Ov006_HasMoreCardText(CardInfo *info) {
    (void)info;
    return CardText_HasMore();
}
