#include "types.h"

s32 fn_801DB27C(u8 *arg0, u8 *arg1);
void fn_801D950C();

s32 fn_801DB3FC(u8 *arg0, u8 *arg1) {
    if (*(u32 *)(arg1 + 0x4)) {
        *(u32 *)(arg0 + 0x1F3C) = 0;
        *(u32 *)(arg0 + 0x1354) = 0;
        fn_801DB27C(arg0, arg1);
    }
    else if (*(u32 *)(arg1 + 0x8)) {
        *(u32 *)(arg0 + 0x1F3C) = 1;
        *(u32 *)(arg0 + 0x13C8) = 0;
        *(u32 *)(arg0 + 0x13CC) = 2;
        *(u32 *)(arg0 + 0x1FC0) = 1;
        *(u32 *)(arg0 + 0x1FC4) = 3;
        *(u32 *)(arg0 + 0x14B0) = 2;
        if (*(u32 *)(arg1 + 0x10)) {
            *(u32 *)(arg0 + 0x14B4) = 4;
            *(u32 *)(arg0 + 0x2048) = 3;
            *(u32 *)(arg0 + 0x204C) = 5;
            *(u32 *)(arg0 + 0x1598) = 4;
            *(u32 *)(arg0 + 0x159C) = 6;
            *(u32 *)(arg0 + 0x20D0) = 5;
        } else {
            *(u32 *)(arg0 + 0x14B4) = 6;
            *(u32 *)(arg0 + 0x20D0) = 3;
        }
        fn_801D950C(arg0, 6, 0);
        *(u32 *)(arg0 + 0xBAC) = 0;
    }
    else if (*(u32 *)(arg1 + 0xC)) {
        *(u32 *)(arg0 + 0x1F3C) = 2;
        *(u32 *)(arg0 + 0x143C) = 0;
        *(u32 *)(arg0 + 0x1440) = 3;
        *(u32 *)(arg0 + 0x2004) = 2;
        *(u32 *)(arg0 + 0x2008) = 4;
        *(u32 *)(arg0 + 0x1524) = 3;
        if (*(u32 *)(arg1 + 0x14)) {
            *(u32 *)(arg0 + 0x1528) = 5;
            *(u32 *)(arg0 + 0x208C) = 4;
            *(u32 *)(arg0 + 0x2090) = 6;
            *(u32 *)(arg0 + 0x160C) = 5;
            *(u32 *)(arg0 + 0x1610) = 7;
            *(u32 *)(arg0 + 0x2114) = 6;
        } else {
            *(u32 *)(arg0 + 0x1528) = 7;
            *(u32 *)(arg0 + 0x2114) = 4;
        }
        fn_801D950C(arg0, 5, 0);
        *(u32 *)(arg0 + 0xBA8) = 0;
    }
    else if (*(u32 *)(arg1 + 0x20)) {
        *(u32 *)(arg0 + 0x1F3C) = 7;
        *(u32 *)(arg0 + 0x1680) = 0;
        *(u32 *)(arg0 + 0x1684) = 8;
        *(u32 *)(arg0 + 0x2158) = 7;
        fn_801D950C(arg0, 6, 0);
        fn_801D950C(arg0, 5, 0);
        *(u32 *)(arg0 + 0xBAC) = 0;
        *(u32 *)(arg0 + 0xBA8) = 0;
    }
    else {
        return -1;
    }
    return 0;
}
