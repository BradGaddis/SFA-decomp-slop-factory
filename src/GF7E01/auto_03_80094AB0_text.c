#include "types.h"

__declspec(section ".data") extern u32 lbl_802C9640[];
extern const f32 lbl_8038864C;
extern const f32 lbl_80388658;

u32 fn_80094AB0(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5) {
    s32 temp_r8;
    u32 var_r7;

    if (arg0 == 0) {
        return -1U;
    }
    if ((u32) M2C_FIELD(arg0, u32 *, 0) == 0U) {
        var_r7 = -1U;
    } else {
        var_r7 = 0;
        M2C_FIELD(arg0, s16 *, 6) = 0;
        M2C_FIELD(arg0, s16 *, 8) = 0;
        M2C_FIELD(arg0, s16 *, 0xA) = 0;
        M2C_FIELD(arg0, s16 *, 0xC) = 0;
        M2C_FIELD(arg0, f32 *, 0x18) = (f32) lbl_80388658;
        M2C_FIELD(arg0, f32 *, 0x1C) = (f32) lbl_80388658;
        M2C_FIELD(arg0, f32 *, 0x10) = (f32) lbl_8038864C;
        M2C_FIELD(arg0, f32 *, 0x14) = (f32) lbl_80388658;
        M2C_FIELD(arg0, s8 *, 0x20) = 0;
        M2C_FIELD(arg0, s8 *, 0x21) = 0;
        M2C_FIELD(arg0, s8 *, 0x22) = 0;
        M2C_FIELD(arg0, s8 *, 0x23) = 0;
        temp_r8 = M2C_FIELD(M2C_FIELD(arg0, u32 *, 0) + (arg1 * 0xC), s16 *, 0);
        if ((temp_r8 < 0) || (temp_r8 >= 0x610)) {
            var_r7 = -1U;
        } else {
            M2C_FIELD(arg0, s8 *, 0x20) = 0;
            M2C_FIELD(arg0, s8 *, 0x21) = 1;
            M2C_FIELD(arg0, s16 *, 6) = (s16) arg1;
            M2C_FIELD(arg0, s16 *, 8) = 0;
            M2C_FIELD(arg0, s16 *, 0xA) = temp_r8;
            M2C_FIELD(arg0, s16 *, 0xC) = temp_r8;
            M2C_FIELD(arg0, f32 *, 0x18) = (f32) lbl_80388658;
            M2C_FIELD(arg0, f32 *, 0x1C) = (f32) lbl_80388658;
            var_r7 = 0;
            if (lbl_802C9640[temp_r8] == 0U) {
                var_r7 = -1U;
            }
        }
    }
    return var_r7;
}

u32 fn_80094B80(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5, f32 farg0) {
    s16 temp_r5_2;
    s32 temp_r7;
    s32 temp_r8;
    s32 temp_r6;
    u32 temp_r5;
    u32 var_r7;

    temp_r5 = M2C_FIELD(arg0, u32 *, 0);
    if (temp_r5 == 0U) {
        return -1U;
    }
    temp_r6 = arg1 * 0xC;
    temp_r7 = M2C_FIELD(temp_r5 + temp_r6, s16 *, 0);
    if ((temp_r7 < 0) || (temp_r7 >= 0x610)) {
        return -1U;
    }
    ((s32)0);
    if (M2C_FIELD(arg0, f32 *, 0x10) >= lbl_8038864C) {
        M2C_FIELD(arg0, s16 *, 8) = (s16) M2C_FIELD(arg0, s16 *, 6);
        M2C_FIELD(arg0, s16 *, 0xC) = (s16) M2C_FIELD(arg0, s16 *, 0xA);
        M2C_FIELD(arg0, s16 *, 6) = (s16) arg1;
        M2C_FIELD(arg0, s16 *, 0xA) = temp_r7;
        M2C_FIELD(arg0, f32 *, 0x1C) = (f32) M2C_FIELD(arg0, f32 *, 0x18);
        M2C_FIELD(arg0, f32 *, 0x18) = (f32) lbl_80388658;
        M2C_FIELD(arg0, f32 *, 0x10) = (f32) lbl_80388658;
        M2C_FIELD(arg0, f32 *, 0x14) = farg0;
    } else {
        M2C_FIELD(arg0, s16 *, 6) = (s16) arg1;
        M2C_FIELD(arg0, s16 *, 0xA) = temp_r7;
        M2C_FIELD(arg0, f32 *, 0x18) = (f32) lbl_80388658;
        M2C_FIELD(arg0, f32 *, 0x14) = farg0;
    }
    M2C_FIELD(arg0, s8 *, 0x20) = 0;
    M2C_FIELD(arg0, s8 *, 0x21) = 1;
    M2C_FIELD(arg0, s8 *, 0x22) = 0;
    M2C_FIELD(arg0, s8 *, 0x23) = 0;
    temp_r5_2 = M2C_FIELD(arg0, s16 *, 0xC);
    if ((temp_r5_2 < 0) || (temp_r5_2 >= 0x610)) {
        if ((u32) M2C_FIELD(arg0, u32 *, 0) == 0U) {
            var_r7 = -1U;
        } else {
            var_r7 = 0;
            M2C_FIELD(arg0, s16 *, 6) = 0;
            M2C_FIELD(arg0, s16 *, 8) = 0;
            M2C_FIELD(arg0, s16 *, 0xA) = 0;
            M2C_FIELD(arg0, s16 *, 0xC) = 0;
            M2C_FIELD(arg0, f32 *, 0x18) = (f32) lbl_80388658;
            M2C_FIELD(arg0, f32 *, 0x1C) = (f32) lbl_80388658;
            M2C_FIELD(arg0, f32 *, 0x10) = (f32) lbl_8038864C;
            M2C_FIELD(arg0, f32 *, 0x14) = (f32) lbl_80388658;
            M2C_FIELD(arg0, s8 *, 0x20) = 0;
            M2C_FIELD(arg0, s8 *, 0x21) = 0;
            M2C_FIELD(arg0, s8 *, 0x22) = 0;
            M2C_FIELD(arg0, s8 *, 0x23) = 0;
            temp_r8 = M2C_FIELD(M2C_FIELD(arg0, u32 *, 0) + temp_r6, s16 *, 0);
            if ((temp_r8 < 0) || (temp_r8 >= 0x610)) {
                var_r7 = -1U;
            } else {
                M2C_FIELD(arg0, s8 *, 0x20) = 0;
                M2C_FIELD(arg0, s8 *, 0x21) = 1;
                M2C_FIELD(arg0, s16 *, 6) = (s16) arg1;
                M2C_FIELD(arg0, s16 *, 8) = 0;
                M2C_FIELD(arg0, s16 *, 0xA) = temp_r8;
                M2C_FIELD(arg0, s16 *, 0xC) = temp_r8;
                M2C_FIELD(arg0, f32 *, 0x18) = (f32) lbl_80388658;
                M2C_FIELD(arg0, f32 *, 0x1C) = (f32) lbl_80388658;
                var_r7 = 0;
                if (lbl_802C9640[temp_r8] == 0U) {
                    var_r7 = -1U;
                }
            }
        }
        return var_r7;
    }
    return (u32) -((lbl_802C9640[temp_r7] == 0) & 1);
}

u32 fn_80094D18(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5) {
    s32 temp_r8;

    if ((u32) M2C_FIELD(arg0, u32 *, 0) == 0U) {
        return -1U;
    }
    M2C_FIELD(arg0, s16 *, 6) = 0;
    M2C_FIELD(arg0, s16 *, 8) = 0;
    M2C_FIELD(arg0, s16 *, 0xA) = 0;
    M2C_FIELD(arg0, s16 *, 0xC) = 0;
    M2C_FIELD(arg0, f32 *, 0x18) = (f32) lbl_80388658;
    M2C_FIELD(arg0, f32 *, 0x1C) = (f32) lbl_80388658;
    M2C_FIELD(arg0, f32 *, 0x10) = (f32) lbl_8038864C;
    M2C_FIELD(arg0, f32 *, 0x14) = (f32) lbl_80388658;
    M2C_FIELD(arg0, s8 *, 0x20) = 0;
    M2C_FIELD(arg0, s8 *, 0x21) = 0;
    M2C_FIELD(arg0, s8 *, 0x22) = 0;
    M2C_FIELD(arg0, s8 *, 0x23) = 0;
    temp_r8 = M2C_FIELD(M2C_FIELD(arg0, u32 *, 0) + (arg1 * 0xC), s16 *, 0);
    if ((temp_r8 < 0) || (temp_r8 >= 0x610)) {
        return -1U;
    }
    M2C_FIELD(arg0, s8 *, 0x20) = 0;
    M2C_FIELD(arg0, s8 *, 0x21) = 1;
    M2C_FIELD(arg0, s16 *, 6) = (s16) arg1;
    M2C_FIELD(arg0, s16 *, 8) = 0;
    M2C_FIELD(arg0, s16 *, 0xA) = temp_r8;
    M2C_FIELD(arg0, s16 *, 0xC) = temp_r8;
    M2C_FIELD(arg0, f32 *, 0x18) = (f32) lbl_80388658;
    M2C_FIELD(arg0, f32 *, 0x1C) = (f32) lbl_80388658;
    return (u32) -((lbl_802C9640[temp_r8] == 0) & 1);
}

u32 fn_80094DD0(u32 arg0) {
    if (arg0 != 0) {
        M2C_FIELD(arg0, s8 *, 0x1488) = 0;
    }
    return 0U;
}
