#pragma ppc_unroll_factor_limit 1
#include "types.h"

extern u32 lbl_80386AA4;

extern u32 fn_8017C434(u32, u32);
extern u32 fn_8017D7F8(u32, u32, u32, u32, u32, u32, u32, u32, u32, u32);

u32 fn_8017A708(u32 arg0, u32 arg1, u32 arg2, u32 arg3) {
    u32 base;
    u32 res;
    u32 desc;
    u32 fmt;
    u32 flag;
    u32 extra;
    u32 size;

    base = lbl_80386AA4;
    flag = 0xFFFFFFFFU;
    if (arg0 >= 0xFFFFFFF0U) {
        res = fn_8017C434(M2C_FIELD(base, u32 *, 0x10) + 0x90, arg0);
    } else {
        res = fn_8017C434(M2C_FIELD(base, u32 *, 8) + 0x90, arg0);
    }
    if (res == 0) {
        res = base + 0x14;
    }
    desc = ((u32 (*)(u32)) M2C_FIELD(M2C_FIELD(res, u32 *, 0), u32 *, 0x24))(res);
    if (desc == 0) {
        return 0;
    }
    if (arg1 >= 0x10000000U) {
        fmt = arg1 + 0xF0000000;
    } else {
        switch (arg1 & 0xFFFEFFFF) {
        case 1:
            fmt = 4;
            break;
        case 2:
            fmt = 5;
            break;
        case 3:
            fmt = 6;
            break;
        case 4:
            fmt = 14;
            break;
        case 5:
            fmt = 8;
            break;
        case 6:
            fmt = 9;
            break;
        case 7:
            fmt = 10;
            break;
        case 10:
            fmt = 1;
            break;
        case 11:
            fmt = 3;
            break;
        case 12:
            fmt = 14;
            flag = 1;
            break;
        }
    }
    if (fmt == 9) {
        extra = 0x200;
    } else if (fmt == 8) {
        extra = 0x20;
    } else {
        extra = (fmt == 10) ? 0x8000 : 0;
    }
    switch (fmt) {
    case 3:
    case 4:
    case 5:
        size = (((arg2 + 3) >> 2) * ((arg3 + 3) >> 2)) << 5;
        break;
    case 6:
        size = (((arg2 + 3) >> 2) * ((arg3 + 3) >> 2)) << 6;
        break;
    case 14:
        size = (((arg2 + 7) >> 3) * ((arg3 + 7) >> 3)) << 5;
        break;
    case 0:
    case 8:
        size = (((arg2 + 7) >> 3) * ((arg3 + 7) >> 3)) << 5;
        break;
    case 1:
    case 2:
    case 9:
        size = (((arg2 + 7) >> 3) * ((arg3 + 3) >> 2)) << 5;
        break;
    case 10:
        size = (((arg2 + 3) >> 2) * ((arg3 + 3) >> 2)) << 5;
        break;
    default:
        size = 0xFFFFFFFFU;
        break;
    }
    res = fn_8017D7F8(lbl_80386AA4, arg0, fmt, flag, arg2, arg3, 0, 0, size, extra);
    M2C_FIELD(res, u32 *, 8) = arg1;
    if (flag + 0x10000 != 0xFFFF) {
        M2C_FIELD(res, u32 *, 0x30) = flag;
    }
    M2C_FIELD(res, u16 *, 0x22) = (u16) ((arg1 >> 16) & 1);
    return 1;
}
