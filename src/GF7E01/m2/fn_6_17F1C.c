#include "types.h"

extern s8 lbl_80222EE0[];
extern s8 lbl_8029E460[];

s32 fn_6_17F1C(s32 arg0) {
    s32 c = lbl_80222EE0[arg0 * 0x16];

    switch (c) {
    case 8:
        if (!lbl_8029E460[0xC2])
            return -1;
        break;
    case 9:
        if (!lbl_8029E460[0xC3])
            return -1;
        break;
    case 48:
        if (!lbl_8029E460[0xC1])
            return -1;
        break;
    case 16:
        if (!lbl_8029E460[0x93])
            return -1;
        break;
    case 19:
        if (!lbl_8029E460[0x95])
            return -1;
        break;
    case 20:
        if (!lbl_8029E460[0x92])
            return -1;
        break;
    case 22:
        if (!lbl_8029E460[0x94])
            return -1;
        break;
    case 25:
        if (!lbl_8029E460[0x91])
            return -1;
        break;
    case 33:
        if (!lbl_8029E460[0x9F])
            return -1;
        break;
    case 41:
        if (!lbl_8029E460[0x97])
            return -1;
        break;
    case 29:
    case 30:
    case 31:
        if (!lbl_8029E460[0xC4])
            return -1;
        break;
    }
    return arg0;
}
