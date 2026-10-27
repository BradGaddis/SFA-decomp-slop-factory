#include "types.h"
extern u32 lbl_802D1CA0[];
u32 fn_800A8E6C(s32 arg0, s32 arg1) {
    u32 *p = lbl_802D1CA0;
    if (arg0 >= 0) {
        p[1] = (u16) arg0;
    }
    if (arg1 >= 0) {
        p[2] = (u16) arg1;
    }
    return arg0;
}
