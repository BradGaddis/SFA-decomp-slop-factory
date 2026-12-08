#include "types.h"
u32 fn_8019D87C(u8 *arg0, s32 arg1, u16 *arg2, s8 *arg3, u8 *arg4, u8 *arg5,
                u8 *arg6, u32 *arg7, s32 *arg8, s32 *arg9, u16 *arg10) {
    u32 v;
    s32 s;
    *arg2 = (s16)(arg0[7] << 4);
    *arg6 = (arg0[9] & 3) + 1;
    *arg7 = *(u16 *) (arg0 + 0x2A);
    switch (arg0[8]) {
    case 0:
        *arg4 = 0x10;
        *arg5 = (s8) (((s8) *arg6) * 2);
        *arg9 = 1;
        v = *(u32 *) (arg0 + 0xC);
        s = v >> 0x1FU;
        *arg8 = (s32) (s + v) >> 1;
        *arg10 = 0;
        break;
    case 1:
        *arg4 = 8;
        *arg5 = *arg6;
        *arg9 = 1;
        *arg8 = *(u32 *) (arg0 + 0xC);
        *arg10 = 1;
        break;
    case 2:
    case 3:
        *arg4 = 4;
        *arg5 = *arg6;
        *arg9 = 2;
        *arg8 = *(u32 *) (arg0 + 0xC) * 2;
        *arg10 = 2;
        break;
    }
    *arg5 = 2;
    *arg9 = 1;
    v = *(u32 *) (arg0 + 0xC);
    s = v >> 0x1FU;
    *arg8 = (s32) (s + v) >> 1;
    *arg4 = 0x10;
    *arg3 = -1;
    return 0;
}
