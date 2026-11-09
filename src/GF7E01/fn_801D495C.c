#include "types.h"

s32 fn_801B48A8(u32);                       /* extern */
u32 fn_801B46BC(u32, u32, u32);             /* extern */
M2C_UNK memcpy(M2C_UNK *, u32, s32);        /* extern */

u32 fn_801D495C(u32 arg0, u32 arg1, u32 arg2) {
    u8 sp8[4];
    u8 spC[8];
    u8 sp14[16];
    s8 *p;
    u32 result;
    s32 n4;
    s32 nC;
    s32 lenB;
    s32 i;
    s32 d;
    u32 f0;
    u32 f8v;
    u32 end;

    if (arg2 == 0) {
        return 1U;
    }
    f0 = M2C_FIELD(arg0, u32 *, 0);
    if (arg2 == f0) {
        return 1U;
    }
    if (arg2 >= f0) {
        end = f0 + M2C_FIELD(arg0, u32 *, 4);
        if (arg2 < end) {
            d = (s32)((arg2 + 4) - end);
            if (d > 0) {
                if (d > M2C_FIELD(arg0, s32 *, 0xC)) {
                    return 1U;
                }
                memcpy((M2C_UNK *)sp8, arg2, 4 - d);
                memcpy((M2C_UNK *)((u8 *)spC - d), M2C_FIELD(arg0, u32 *, 8), d);
                goto block_17;
            }
            memcpy((M2C_UNK *)sp8, arg2, 4);
            goto block_17;
        }
    }
    f8v = M2C_FIELD(arg0, u32 *, 8);
    if (arg2 >= f8v) {
        end = f8v + M2C_FIELD(arg0, s32 *, 0xC);
        if (arg2 < end) {
            if ((s32)((arg2 + 4) - end) > 0) {
                return 1U;
            }
            memcpy((M2C_UNK *)sp8, arg2, 4);
            goto block_17;
        }
    }
    return 1U;

block_17:
    switch (fn_801B48A8((u32)sp8)) {
    case 0x8:
        if ((arg1 & 0x40) == 0) {
            break;
        }
        result = fn_801B46BC(M2C_FIELD(arg0, u32 *, 0), M2C_FIELD(arg0, u32 *, 4), 8U);
        if (result != 0) {
            fn_801B48A8(result);
        } else if ((lenB = M2C_FIELD(arg0, s32 *, 0xC)) == 0) {
            result = 0;
        } else {
            n4 = M2C_FIELD(arg0, s32 *, 4);
            if (n4 >= 3) {
                n4 = 3;
            }
            if (lenB < 3) {
                nC = M2C_FIELD(arg0, u32 *, 0xC);
            } else {
                nC = 3;
            }
            memcpy((M2C_UNK *)sp14, (M2C_FIELD(arg0, u32 *, 0) + M2C_FIELD(arg0, u32 *, 4)) - n4, n4);
            memcpy((M2C_UNK *)((u8 *)sp14 + n4), M2C_FIELD(arg0, u32 *, 8), nC);
            p = (s8 *)sp14;
            for (i = 0; i < n4 + nC - 3; i++) {
                if (fn_801B48A8((u32)p) & 8) {
                    result = ((M2C_FIELD(arg0, u32 *, 0) + M2C_FIELD(arg0, u32 *, 4)) - n4) + i;
                    goto block_70;
                }
                p++;
            }
            result = fn_801B46BC(M2C_FIELD(arg0, u32 *, 8), (u32)M2C_FIELD(arg0, s32 *, 0xC), 8U);
            if (result != 0) {
                fn_801B48A8(result);
            } else {
                result = 0;
            }
        }
block_70:
        if ((result == 0) || (result == arg2)) {
            return 1U;
        }
        break;
    case 0x4:
        if ((arg1 & 0x48) == 0) {
            break;
        }
        result = fn_801B46BC(M2C_FIELD(arg0, u32 *, 0), M2C_FIELD(arg0, u32 *, 4), 4U);
        if (result != 0) {
            fn_801B48A8(result);
        } else if ((lenB = M2C_FIELD(arg0, s32 *, 0xC)) == 0) {
            result = 0;
        } else {
            n4 = M2C_FIELD(arg0, s32 *, 4);
            if (n4 >= 3) {
                n4 = 3;
            }
            if (lenB < 3) {
                nC = M2C_FIELD(arg0, u32 *, 0xC);
            } else {
                nC = 3;
            }
            memcpy((M2C_UNK *)spC, (M2C_FIELD(arg0, u32 *, 0) + M2C_FIELD(arg0, u32 *, 4)) - n4, n4);
            memcpy((M2C_UNK *)((u8 *)spC + n4), M2C_FIELD(arg0, u32 *, 8), nC);
            p = (s8 *)spC;
            for (i = 0; i < n4 + nC - 3; i++) {
                if (fn_801B48A8((u32)p) & 4) {
                    result = ((M2C_FIELD(arg0, u32 *, 0) + M2C_FIELD(arg0, u32 *, 4)) - n4) + i;
                    goto block_72;
                }
                p++;
            }
            result = fn_801B46BC(M2C_FIELD(arg0, u32 *, 8), (u32)M2C_FIELD(arg0, s32 *, 0xC), 4U);
            if (result != 0) {
                fn_801B48A8(result);
            } else {
                result = 0;
            }
        }
block_72:
        if ((result == 0) || (result == arg2)) {
            return 1U;
        }
        break;
    case 0x40:
    case 0x80:
        break;
    default:
        return 1U;
    }
    return 0U;
}
