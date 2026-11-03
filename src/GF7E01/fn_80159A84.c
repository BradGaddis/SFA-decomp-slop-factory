#include "types.h"

void fn_80159A84(s32 mode, u16 w, u16 h, s32* outA, s32* outB, s32* outC) {
    u32 sx;
    u32 sy;

    switch (mode) {
    case 0:
    case 8:
    case 14:
    case 32:
    case 48:
        sx = 3;
        sy = 3;
        break;
    case 1:
    case 2:
    case 9:
    case 17:
    case 34:
    case 39:
    case 40:
    case 41:
    case 42:
    case 57:
    case 58:
        sx = 3;
        sy = 2;
        break;
    case 3:
    case 4:
    case 5:
    case 6:
    case 10:
    case 19:
    case 22:
    case 35:
    case 43:
    case 44:
    case 60:
        sx = 2;
        sy = 2;
        break;
    default:
        sy = 0;
        sx = 0;
        break;
    }

    if (w == 0) {
        w = 1;
    }
    if (h == 0) {
        h = 1;
    }

    *outA = (w + (1 << sx) - 1) >> sx;
    *outB = (h + (1 << sy) - 1) >> sy;
    *outC = (mode == 6 || mode == 22) ? 2 : 1;
}
