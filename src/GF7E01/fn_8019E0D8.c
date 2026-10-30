#include "types.h"

s32 fn_8019E0D8(u8 *buf, s32 size, s16 *arg2, u8 *arg3, u8 *arg4, u8 *arg5, u8 *arg6,
                u32 *arg7, u32 *arg8, s32 *arg9) {
    if (size < 0x10) {
        return -1;
    }
    if ((u16) ((buf[0] << 8) | buf[1]) != 0x8000) {
        return -2;
    }
    *arg2 = ((buf[2] << 8) | buf[3]) + 4;
    *arg3 = buf[4];
    *arg5 = buf[5];
    *arg4 = buf[6];
    *arg6 = buf[7];
    *arg7 = (buf[8] << 24) | (buf[9] << 16) | (buf[10] << 8) | buf[11];
    *arg8 = (buf[0xC] << 24) | (buf[0xD] << 16) | (buf[0xE] << 8) | buf[0xF];
    if ((s8) *arg4 == 0) {
        *arg9 = 0;
    } else {
        *arg9 = (((s8) *arg5 - 2) * 8) / (s8) *arg4;
    }
    return 0;
}
