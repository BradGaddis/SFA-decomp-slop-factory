#include "types.h"

__declspec(section ".data") extern u8 lbl_8021A488[];
__declspec(section ".data") extern s32 lbl_8036C610;

u32 fn_801CFFC4(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4) {
    s32 sp18;
    s32 sp10;
    s32 sp8;
    u32 sp3C;
    u32 sp28;
    u32 sp14;
    u32 spC;
    u32 sp2C;
    M2C_UNK (*temp_r31_2)(s32, s32);
    s32 temp_r0;
    s32 temp_r22;
    s32 temp_r30;
    s32 var_r23;
    u32 var_r29;
    void **temp_r26;
    u8 *temp_r31;
    void *temp_r5;
    void *temp_r6;
    void *temp_r6_2;

    var_r29 = 0;
    M2C_FIELD(arg3, M2C_UNK *, 0) = 0;
    M2C_FIELD(arg4, M2C_UNK *, 0) = 0;
    temp_r31 = M2C_FIELD(arg0, void **, 0x1F74);
    if (fn_801B1F84(M2C_FIELD(temp_r31, s32 *, 0), (s32) &sp18) != 0) {
        /* add `extern f32 fn_801CEB3C(s32);` at file scope if retail shows a bare `bl` with no conversion */
        var_r29 = fn_801CEB3C((s32) arg0, -0xFFF2FA);
    }
    if (sp3C < 0) {
        return fn_801CEB3C((s32) arg0, -0xFFF2F2);
    }
    if (sp3C == 0) {
        M2C_FIELD(arg3, M2C_UNK *, 0) = 0;
        M2C_FIELD(arg4, M2C_UNK *, 0) = 1;
        return 0U;
    }
    if ((s32) arg2 < sp3C) {
        if (fn_801CC9E8((void *) arg0, M2C_FIELD(arg0, s32 *, 0x1F7C)) == 1) {
            fn_801CC9F8(arg0, M2C_FIELD(arg0, u32 *, 0x1F84));
            fn_801CC9F8(arg0, M2C_FIELD(arg0, u32 *, 0x1F80));
            fn_801CC9F8(arg0, M2C_FIELD(arg0, u32 *, 0x1F88));
        }
        return 0U;
    }
    temp_r26 = M2C_FIELD((temp_r31 + (sp28 * 4)), void ***, -0x2B0);
    if (temp_r26 != NULL) {
        temp_r5 = *temp_r26;
        temp_r30 = M2C_FIELD(temp_r31, s32 *, 0x154);
        temp_r31_2 = M2C_FIELD(temp_r31, M2C_UNK (*)(s32, s32), 0x150);
        if (M2C_FIELD(temp_r5, s32 (*)(void **, M2C_UNK, void *), 0x24)(temp_r26, 0, temp_r5) < sp3C) {
            var_r23 = 0;
        } else {
            M2C_FIELD(*temp_r26, M2C_UNK (*)(void **, M2C_UNK, s32, s32 *), 0x18)(temp_r26, 0, sp3C, &sp10);
            fn_801B0C68();
            temp_r6 = *temp_r26;
            M2C_FIELD(temp_r6, M2C_UNK (*)(void **, M2C_UNK, s32 *, void *), 0x20)(temp_r26, 1, &sp10, temp_r6);
            if (!sp14) {
                var_r23 = 0;
            } else {
                temp_r22 = sp3C - sp14;
                if (temp_r22 > 0) {
                    M2C_FIELD(temp_r26[0], M2C_UNK (*)(void **, M2C_UNK, s32, s32 *), 0x18)(temp_r26, 0, temp_r22, &sp8);
                    fn_801B0C68();
                    temp_r6_2 = *temp_r26;
                    M2C_FIELD(temp_r6_2, M2C_UNK (*)(void **, M2C_UNK, s32 *, void *), 0x20)(temp_r26, 1, &sp8, temp_r6_2);
                    if (spC != temp_r22) {
                        lbl_8036C610 += 1;
                    }
                }
                var_r23 = 1;
            }
        }
        if ((var_r23 == 1) && (temp_r31_2 != NULL)) {
            temp_r31_2(temp_r30, sp28);
        }
        M2C_FIELD(arg4, M2C_UNK *, 0) = var_r23;
    } else {
        M2C_FIELD(arg4, M2C_UNK *, 0) = ((u32 (*)()) *((u8 *)&lbl_8021A488 + (sp2C * 4)))(arg0, arg1, sp3C);
    }
    temp_r0 = M2C_FIELD(arg4, M2C_UNK *, 0);
    if (temp_r0 != 1) {
        if (temp_r0 < 1) {
            if (temp_r0 < 0) {
                goto block_29;
            }
        } else {
block_29:
            var_r29 = (u32) temp_r0;
        }
    } else {
        M2C_FIELD(arg3, M2C_UNK *, 0) = sp3C;
    }
    return var_r29;
}
