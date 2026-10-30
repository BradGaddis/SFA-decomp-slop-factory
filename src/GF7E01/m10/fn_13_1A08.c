#include "types.h"

__declspec(section ".data") extern s16 lbl_13_data_7C;
__declspec(section ".data") extern s16 lbl_13_data_7E;

s32 fn_13_1A08(s32 unused, u8 *p) {
    lbl_13_data_7E = *(s16 *)(p + 0x16);
    lbl_13_data_7C = *(s16 *)(p + 0x1A);
    return 0;
}
