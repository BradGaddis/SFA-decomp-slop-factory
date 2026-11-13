#include "types.h"

u32 fn_801B1BD4(u8 *arg0, u8 *arg1, s32 arg2, u32 *arg3, u32 *arg4) {
    s32 sp8;
    s32 flag;
    s32 n;
    M2C_UNK (*fn)(s32, u8);

    while (arg2 >= 4) {
        flag = 0;
        sp8 = flag;
        n = fn_801B1F08(arg1);
        switch (n) {
        case 0x80000:
            break;
        case 0x10000:
            fn_801B1968(arg0, arg1, &sp8);
            flag = 1;
            break;
        case 0x20000:
            fn_801B1474(arg0, arg1, &sp8);
            flag = 1;
            break;
        case 0x40000:
            fn_801B0C88(arg0, arg1, &sp8, M2C_FIELD(arg0, u32 *, 0x10));
            fn = M2C_FIELD(arg0, M2C_UNK (**)(s32, u8), 0xF4);
            if (fn != NULL) {
                fn(M2C_FIELD(arg0, s32 *, 0xF8), (u8)M2C_FIELD(arg0, u32 *, 0xB8));
            }
            break;
        }
        *arg4 = *arg4 | (u32)n;
        arg1 += sp8;
        arg2 -= sp8;
        *arg3 = *arg3 + (u32)sp8;
        if (!flag) {
            break;
        }
    }
    if (*arg4 & 0x20000) {
        s32 k;

        if (M2C_FIELD(arg0, s32 *, 0x30) != 0) {
            k = 0;
        } else if (M2C_FIELD(arg0, s32 *, 0x34) != 0) {
            k = 1;
        } else {
            k = 2;
        }
        M2C_FIELD((u8 *)(arg0 + (k << 5)), s32 *, 0x48) = M2C_FIELD(arg0, s32 *, 0x28);
        M2C_FIELD((u8 *)(arg0 + (k << 5)), s32 *, 0x4C) = M2C_FIELD(arg0, s32 *, 0x2C);
        M2C_FIELD((u8 *)(arg0 + (k << 5)), s32 *, 0x50) = M2C_FIELD(arg0, s32 *, 0x30);
        M2C_FIELD((u8 *)(arg0 + (k << 5)), s32 *, 0x54) = M2C_FIELD(arg0, s32 *, 0x34);
        M2C_FIELD((u8 *)(arg0 + (k << 5)), s32 *, 0x58) = M2C_FIELD(arg0, s32 *, 0x38);
        M2C_FIELD((u8 *)(arg0 + (k << 5)), s32 *, 0x5C) = M2C_FIELD(arg0, s32 *, 0x3C);
        M2C_FIELD((u8 *)(arg0 + (k << 5)), s32 *, 0x60) = M2C_FIELD(arg0, s32 *, 0x40);
        M2C_FIELD((u8 *)(arg0 + (k << 5)), s32 *, 0x64) = M2C_FIELD(arg0, s32 *, 0x44);
    }
    return 0U;
}
