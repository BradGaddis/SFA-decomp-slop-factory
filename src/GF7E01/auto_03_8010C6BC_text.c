#include "types.h"

extern u32 lbl_803863D8;

s32 fn_8010C6BC(s32 a) {
    s32 r = 0;

    if (lbl_803863D8 == 0) {
        return -1;
    }
    if (a >= 0x1F) {
        return 0;
    }
    switch (a) {
    case 0:
        r = 1;
        break;
    case 5:
        r = 2;
        break;
    case 9:
        r = 3;
        break;
    case 11:
        r = 4;
        break;
    case 15:
        r = 5;
        break;
    case 19:
        r = 6;
        break;
    case 20:
        r = 7;
        break;
    case 24:
        r = 8;
        break;
    case 27:
        r = 9;
        break;
    case 29:
        r = 10;
        break;
    }
    return r;
}
