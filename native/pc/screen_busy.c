#include "field_draw.h"
#include "board_message.h"
#include "life_hud.h"
extern int func_ov002_022a1870(int *p);
extern int func_ov002_022a3918(int *p);
extern int func_ov002_022a6cc4(char *self);
extern int func_ov002_022a6d1c(char *self);
extern int func_ov002_022b3910(void *arg0);
extern char data_ov002_022d1410[];
extern BoardMessage data_ov002_022d1b7c;
extern unsigned short data_ov002_022d1a9c;
extern int data_ov002_022d11bc[];

int Ov002_IsScreenCommandBusy(int arg) {
    switch (arg) {
    case 0: case 18: case 21: case 25:
        return func_ov002_022a6d1c(data_ov002_022d1410);
    case 16:
        return func_ov002_022a6d1c(data_ov002_022d1410) || data_ov002_022d1b7c.mode == 0x15;
    case 3:
        return data_ov002_022d1a9c;
    case 49: case 50:
        return func_ov002_022a1870(data_ov002_022d11bc);
    case 13: case 14:
        return func_ov002_022b3910(&data_ov002_022d1af8);
    case 4: case 5:
        return func_ov002_022a3918(&data_ov002_022d1400.state) || func_ov002_022b3910(&data_ov002_022d1af8);
    case 1:
        return func_ov002_022a3918(&data_ov002_022d1400.state) || data_ov002_022d1b7c.mode == 0x1a;
    case 2:
        return func_ov002_022b3910(&data_ov002_022d1af8) || data_ov002_022d1b7c.mode == 0x1b;
    case 32:
        return func_ov002_022a3918(&data_ov002_022d1400.state) || data_ov002_022d1b7c.mode == 5;
    case 29:
        return data_ov002_022d1b7c.mode == 0xa;
    case 30:
        return data_ov002_022d1b7c.mode == 3;
    case 28:
        return data_ov002_022d1b7c.mode == 4;
    case 34:
        return data_ov002_022d1b7c.mode == 6;
    case 33:
        return data_ov002_022d1b7c.mode == 8;
    case 31:
        return data_ov002_022d1b7c.mode == 9;
    case 26:
        return func_ov002_022a6d1c(data_ov002_022d1410) || data_ov002_022d1b7c.mode == 0xb;
    case 24:
        return func_ov002_022a6d1c(data_ov002_022d1410) || data_ov002_022d1b7c.mode == 0xc;
    case 35:
        return data_ov002_022d1b7c.mode == 0xe;
    case 37:
        return data_ov002_022d1b7c.mode == 0xd;
    case 19:
        return data_ov002_022d1b7c.mode == 0x14;
    case 39:
        return data_ov002_022d1b7c.mode == 0x16;
    case 12:
        return func_ov002_022a3918(&data_ov002_022d1400.state) || data_ov002_022d1b7c.mode == 2;
    case 51: case 52:
        return func_ov002_022a3918(&data_ov002_022d1400.state) || data_ov002_022d1b7c.mode == 1;
    case 53:
        return data_ov002_022d1b7c.mode == 0x10;
    case 48: case 61:
        return func_ov002_022a3918(&data_ov002_022d1400.state);
    case 55:
        return data_ov002_022d1b7c.mode == 0x18;
    case 56:
        return data_ov002_022d1b7c.mode == 0x17;
    case 57:
        return data_ov002_022d1b7c.mode == 0x19;
    case 58:
        return data_ov002_022d1b7c.mode == 0x11;
    case 59:
        return data_ov002_022d1b7c.mode == 0x12;
    case 60:
        return data_ov002_022d1b7c.mode == 0x13;
    case 6:
        return data_ov002_022d1b7c.mode == 0xf;
    case 47:
        return func_ov002_022a3918(&data_ov002_022d1400.state) || func_ov002_022a6cc4(data_ov002_022d1410);
    case 42: case 45:
        return data_ov002_022d1b7c.mode == 7;
    default:
        return func_ov002_022a6cc4(data_ov002_022d1410);
    }
}
