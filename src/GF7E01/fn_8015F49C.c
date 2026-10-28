#include "types.h"

__declspec(section ".data") extern s16 lbl_802FA310[];

s32 fn_8015F49C(s32 arg0, s32 arg1) {
    s16 *p = lbl_802FA310;

    if (arg0 >= 0) {
        p[0] = (s16) arg0;
    }
    if (arg1 >= 0) {
        p[1] = (s16) arg1;
    }
    return arg0;
}
