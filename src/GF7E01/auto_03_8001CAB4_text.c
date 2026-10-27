#include "types.h"

extern s32 lbl_80385C80;
extern s32 lbl_80385C84;

s32 fn_8001CAB4(s32 arg0) {
    if ((arg0 < -2) || (arg0 >= 0x14)) {
        return 0;
    }
    if (arg0 < 0) {
        return (lbl_80385C84 - 0x1B4) - (arg0 * 0x1B4);
    }
    return lbl_80385C80 + (arg0 * 0x1B4);
}
