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
        s32 *src;
        s32 *dst;

        if (M2C_FIELD(arg0, s32 *, 0x30) != 0) {
            k = 0;
        } else if (M2C_FIELD(arg0, s32 *, 0x34) != 0) {
            k = 1;
        } else {
            k = 2;
        }
        src = (s32 *)(arg0 + 0x28);
        dst = (s32 *)(arg0 + (k << 5) + 0x48);
        dst[0] = src[0];
        dst[1] = src[1];
        dst[2] = src[2];
        dst[3] = src[3];
        dst[4] = src[4];
        dst[5] = src[5];
        dst[6] = src[6];
        dst[7] = src[7];
    }
    return 0U;
}
