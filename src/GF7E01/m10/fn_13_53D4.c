#include "types.h"

__declspec(section ".data") extern s16 lbl_13_data_150;

s32 fn_13_53D4(s32 unused, u8 *p) {
    s16 v = *(s16 *)(p + 0x14);
    if (v < 0 || v >= 0x14) {
        return 0;
    }
    lbl_13_data_150 = v;
    return 0;
}
