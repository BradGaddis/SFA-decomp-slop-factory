#include "types.h"

u32 fn_8017C5A8(u8 *arg0, s32 *arg1, s32 *arg2, s32 *arg3, s32 *arg4,
                s32 *arg5, s32 *arg6, s32 *arg7, s32 *arg8) {
    u32 v;

    *arg3 = *(u16 *)(arg0 + 0x14);
    *arg4 = *(u16 *)(arg0 + 0x16);
    *arg7 = *(u32 *)(arg0 + 0x8);
    *arg8 = *(u32 *)(arg0 + 0x4);
    v = *(u32 *)(arg0 + 0x20);
    if ((v & 0xFF000000) != 0) {
        *arg5 = 0x90;
        *arg6 = *(u32 *)(arg0 + 0x24);
    } else {
        *arg5 = v;
        *arg6 = *(u32 *)(arg0 + 0x24);
    }
    switch (arg0[0x13]) {
    case 1:
        *arg1 = 4;
        break;
    case 2:
        *arg1 = 5;
        break;
    case 3:
        *arg1 = 6;
        break;
    case 4:
        *arg1 = 14;
        break;
    case 5:
        *arg1 = 8;
        break;
    case 6:
        *arg1 = 9;
        break;
    case 7:
        *arg1 = 10;
        break;
    case 10:
        *arg1 = 1;
        break;
    case 11:
        *arg1 = 3;
        break;
    case 12:
        *arg1 = 14;
        *arg2 = 1;
    default:
        return 0;
    }
    return 1;
}
