#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_80223560;
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802A3050;

u32 fn_8001EBF4(u32 arg0) {
    s32 temp_r5;
    s32 __attribute__((aligned(16))) var_r3Arr[0];
    s32 __attribute__((aligned(16))) var_r3_2;
    s32 var_r3_3;
    s32 var_r3_4;
    s32 var_r3_5;
    s32 var_r3_6;
    s32 var_r3_7;
    s32 var_r3_8;
    s32 var_r3Arr[1];
    u32 var_ctr;

    var_r3Arr[1] = -1;
    *((s32 *) &var_ctr) = arg0;
    if (arg0 > 0U) {
        do {
            temp_r5 = var_r3Arr[1] ^ (*((u8 *)0) << 0x18);
            var_r3Arr[0] = temp_r5 * 2;
            if (temp_r5 & 0x80000000) {
                var_r3Arr[0] = var_r3Arr[0] ^ 0x04C10000 ^ 0x1DB7;
            }
            var_r3_2 = var_r3Arr[0] * 2;
            if (var_r3Arr[0] & 0x80000000) {
                var_r3_2 = var_r3_2 ^ 0x04C10000 ^ 0x1DB7;
            }
            var_r3_3 = var_r3_2 * 2;
            if (var_r3_2 & 0x80000000) {
                var_r3_3 = var_r3_3 ^ 0x04C10000 ^ 0x1DB7;
            }
            var_r3_4 = var_r3_3 * 2;
            if (var_r3_3 & 0x80000000) {
                var_r3_4 = var_r3_4 ^ 0x04C10000 ^ 0x1DB7;
            }
            var_r3_5 = var_r3_4 * 2;
            if (var_r3_4 & 0x80000000) {
                var_r3_5 = var_r3_5 ^ 0x04C10000 ^ 0x1DB7;
            }
            var_r3_6 = var_r3_5 * 2;
            if (var_r3_5 & 0x80000000) {
                var_r3_6 = var_r3_6 ^ 0x04C10000 ^ 0x1DB7;
            }
            var_r3_7 = var_r3_6 * 2;
            if (var_r3_6 & 0x80000000) {
                var_r3_7 = var_r3_7 ^ 0x04C10000 ^ 0x1DB7;
            }
            var_r3_8 = var_r3_7 * 2;
            if (var_r3_7 & 0x80000000) {
                var_r3_8 = var_r3_8 ^ 0x04C10000 ^ 0x1DB7;
            }
            *((s32 *) &var_r3Arr[1]) = var_r3_8;
            var_ctr -= 1;
        } while (var_ctr != 0);
    }
    return ~(var_r3Arr[1]) | var_r3Arr[1];
}

u32 fn_8001ECC4(u32 arg0, u32 arg1) {
    if ((s32) arg0 >= 0) {
        if ((s32) arg0 >= 0x3B) {
            /* Duplicate return node #2. Try simplifying control flow for better match */
            return 0U;
        }
        return ((1 << arg1) & M2C_FIELD(((u8 *)&lbl_80223560 + (arg0 * 0x14)), u8 *, 6)) != 0;
    }
    return 0U;
}

u32 fn_8001ED0C(u32 arg    u32 var_r3Arr[2];, u32 arg4, u32 arg5) {
    s32 var_ctr;
    u32 var_r3Arr[0];
    u32 var_r3Arr[1];
    u8 *var_r5_2;

    *((s32 *) &var_r3Arr[0]) = arg0;
    *((s32 *) &var_r3Arr[1]) = arg2;
    if (var_r3Arr[1] & 8) {
        var_r3Arr[1] |= 4;
    }
    switch ((s32) var_r3Arr[0]) {                         /* irregular */
    case 0:
        var_r3Arr[0] = 0;
        break;
    case 1:
        var_r3Arr[0] = 0x2B;
        break;
    }
    var_r5_2 = (u8 *)&lbl_80223560 + (var_r3Arr[0] * 0x14);
    var_ctr = (((s32)0) + 1) - var_r3Arr[0];
    if ((s32) var_r3Arr[0] <= (s32) ((s32)0)) {
loop_9:
        if ((s32) arg1 == (s32) M2C_FIELD(var_r5_2, u8 *, 2)) {
            if (!(var_r3Arr[1] & 7 & M2C_FIELD(var_r5_2, u8 *, 6))) {
                goto block_11;
            }
        } else {
block_11:
            var_r5_2 += 0x14;
            var_r3Arr[0] += 1;
            var_ctr -= 1;
            if (var_ctr != 0) {
                goto loop_9;
            }
        }
    }
    if ((s32) var_r3Arr[0] > (s32) ((s32)0)) {
        return -1U;
    }
}

u32 fn_8001EDAC(u32 arg0) {
    u32 var_r3Arr[0];

    var_r3Arr[0] = arg0;
    if ((s32) var_r3Arr[0] >= 0) {
        if ((s32) var_r3Arr[0] >= 0x3B) {
            goto block_2;
        }
    } else {
block_2:
        var_r3Arr[0] = 0;
    }
    return (u32) *((u8 *)&lbl_80223560 + (var_r3Arr[0] * 0x14));
}

u32 fn_8001EDD4(u32 arg0) {
    u32 var_r3Arr[0];

    var_r3Arr[0] = arg0;
    if ((s32) var_r3Arr[0] >= 0) {
        if ((s32) var_r3Arr[0] >= 0x3B) {
            goto block_2;
        }
    } else {
block_2:
        var_r3Arr[0] = 0;
    }
    return (u32) M2C_FIELD(((u8 *)&lbl_80223560 + (var_r3Arr[0] * 0x14)), u8 *, 2);
}

u32 fn_8001EE00(u32 arg0) {
    if ((s32) arg0 >= 0) {
        if ((s32) arg0 >= 0x3B) {
            /* Duplicate return node #2. Try simplifying control flow for better match */
            return 0U;
        }
        return (u32) M2C_FIELD(((u8 *)&lbl_80223560 + (arg0 * 0x14)), u8 *, 4);
    }
    return 0U;
}

u32 fn_8001EE30(u32 arg0, u32 arg1, u32 arg2, u32 arg3) {
    s16 var_r4;
    u16 var_r0;
    u8 temp_r0;
    void *temp_r4;

    var_r0 = M2C_FIELD(arg0, u16 *, 0x28);
    if (var_r0 >= 0xA8U) {
        var_r0 = 0;
    }
    temp_r4 = (u8 *)&lbl_802A3050 + (var_r0 * 0x28);
    if (M2C_FIELD(&lbl_802A2B60, u16 *, 0x14A) & 0x40) {
        return 0U;
    }
    if ((u8) M2C_FIELD(arg0, u8 *, 0x20) == 3) {
        var_r4 = M2C_FIELD(temp_r4, s16 *, 0x12);
    } else {
        var_r4 = -M2C_FIELD(temp_r4, s16 *, 0x18);
    }
    temp_r0 = M2C_FIELD(arg0, u8 *, 0x2A);
    if (temp_r0 < 4U) {
        if ((u8) M2C_FIELD(((u8 *)&lbl_802A2B60 + (temp_r0 * 7)), u8 *, 0x126) >= 2U) {
            var_r4 *= 2;
        }
    }
    return (u32) var_r4;
}

u32 fn_8001EEC0(u32 arg0, u32 arg1) {
    u16 var_r0;
    void *temp_r3;

    var_r0 = M2C_FIELD(arg0, u16 *, 0x28);
    if (var_r0 >= 0xA8U) {
        var_r0 = 0;
    }
    temp_r3 = (u8 *)&lbl_802A3050 + (var_r0 * 0x28);
    if ((u8) M2C_FIELD(arg0, u8 *, 0x20) == 3) {
        return (u32) M2C_FIELD(temp_r3, s16 *, 0xE);
    }
    return (u32) M2C_FIELD(temp_r3, s16 *, 0x14);
}

u32 fn_8001EF00(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4) {
    s16 var_r6;
    u16 var_r0;
    u8 temp_r5_2;
    void *temp_r5;

    var_r0 = M2C_FIELD(arg0, u16 *, 0x28);
    if (var_r0 >= 0xA8U) {
        var_r0 = 0;
    }
    temp_r5 = (u8 *)&lbl_802A3050 + (var_r0 * 0x28);
    if (M2C_FIELD(&lbl_802A2B60, u16 *, 0x14A) & 0x40) {
        return 0U;
    }
    if ((u8) M2C_FIELD(arg0, u8 *, 0x20) == 3) {
        var_r6 = M2C_FIELD(temp_r5, s16 *, 0x12);
    } else {
        var_r6 = M2C_FIELD(temp_r5, s16 *, 0x18);
    }
    temp_r5_2 = M2C_FIELD(arg0, u8 *, 0x2A);
    if (temp_r5_2 < 4U) {
        if ((u8) M2C_FIELD(((u8 *)&lbl_802A2B60 + (temp_r5_2 * 7)), u8 *, 0x126) >= 2U) {
            if (temp_r5_2 != (u8) arg1) {
                var_r6 *= 2;
            }
        }
    }
    if ((u8) arg1 >= 4U) {
        var_r6 = (s16) (var_r6 / 5);
    }
    return (u32) var_r6;
}

u32 fn_8001EFBC(u32 arg0, u32 arg1, u32 arg2, u32 arg3) {
    s16 var_r6;
    u16 temp_r7;
    u16 var_r0;
    u8 temp_r5;
    void *temp_r6;

    temp_r7 = M2C_FIELD(arg0, u16 *, 0x28);
    if ((s32) temp_r7 >= 0) {
        if ((s32) temp_r7 >= 0xA8) {
            /* Duplicate return node #2. Try simplifying control flow for better match */
            return 0U;
        }
        if (M2C_FIELD(&lbl_802A2B60, u16 *, 0x14A) & 0x40) {
            return 0U;
        }
        var_r0 = temp_r7;
        if (temp_r7 >= 0xA8U) {
            var_r0 = 0;
        }
        temp_r6 = (u8 *)&lbl_802A3050 + (var_r0 * 0x28);
        if ((u8) M2C_FIELD(arg0, u8 *, 0x20) == 3) {
            var_r6 = M2C_FIELD(temp_r6, s16 *, 0x10);
            goto block_14;
        }
        if ((s32) temp_r7 != 0x17) {
            if ((s32) temp_r7 == 0x20) {
                goto block_11;
            }
            goto block_13;
        }
block_11:
        if ((u8) arg1 == (u8) M2C_FIELD(arg0, u8 *, 0x2A)) {
            return 0U;
        }
block_13:
        var_r6 = M2C_FIELD(temp_r6, s16 *, 0x16);
block_14:
        temp_r5 = M2C_FIELD(arg0, u8 *, 0x2A);
        if (temp_r5 < 4U) {
            if ((u8) M2C_FIELD(((u8 *)&lbl_802A2B60 + (temp_r5 * 7)), u8 *, 0x126) >= 2U) {
                if (temp_r5 != (u8) arg1) {
                    var_r6 *= 2;
                }
            }
        }
        if ((u8) arg1 >= 4U) {
            var_r6 = (s16) (var_r6 / 5);
        }
        return (u32) var_r6;
    }
    return 0U;
}

u32 fn_8001F0BC(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4) {
    s16 var_r6;
    u16 var_r0;
    u8 temp_r5_2;
    void *temp_r5;

    var_r0 = M2C_FIELD(arg0, u16 *, 0x28);
    if (var_r0 >= 0xA8U) {
        var_r0 = 0;
    }
    temp_r5 = (u8 *)&lbl_802A3050 + (var_r0 * 0x28);
    if (M2C_FIELD(&lbl_802A2B60, u16 *, 0x14A) & 0x40) {
        return 0U;
    }
    if ((u8) M2C_FIELD(arg0, u8 *, 0x20) == 3) {
        var_r6 = M2C_FIELD(temp_r5, s16 *, 0xE);
    } else {
        var_r6 = M2C_FIELD(temp_r5, s16 *, 0x14);
    }
    if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13D) == 0) {
        if ((u8) M2C_FIELD(arg0, u8 *, 0x2A) == (u8) arg1) {
            var_r6 = (s16) (var_r6 / 10);
        } else {
            goto block_10;
        }
    } else {
block_10:
        temp_r5_2 = M2C_FIELD(arg0, u8 *, 0x2A);
        if (temp_r5_2 < 4U) {
            if ((u8) M2C_FIELD(((u8 *)&lbl_802A2B60 + (temp_r5_2 * 7)), u8 *, 0x126) >= 2U) {
                if (temp_r5_2 != (u8) arg1) {
                    var_r6 *= 2;
                }
            }
        }
    }
    return (u32) var_r6;
}

u32 fn_8001F194(u32 arg0, u32 arg1) {
    u32 var_r3Arr[0];

    var_r3Arr[0] = arg0;
    if ((u16) var_r3Arr[0] >= 0xA8U) {
        var_r3Arr[0] = 0;
    }
    return (u32) ((u8 *)&lbl_802A3050 + ((u16) var_r3Arr[0] * 0x28));
}
