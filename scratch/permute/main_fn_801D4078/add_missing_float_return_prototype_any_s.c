#include "types.h"

extern s32 fn_801B48A8();                               /* extern */
__declspec(section ".data") extern M2C_UNK lbl_8021A328;
__declspec(section ".data") extern M2C_UNK lbl_8021A4D0;

u32 fn_801D4078(u32 arg0, u32 arg1) {
    s16 sp3E;
    s32 sp38;
    s32 sp34;
    s32 sp30;
    s32 sp2C;
    s32 sp28;
    s32 sp24;
    s32 sp20;
    s32 sp18;
    M2C_UNK sp14;
    s32 sp10;
    s32 spC;
    s32 sp8;
    s32 temp_r0;
    s32 temp_r26;
    s32 temp_r3;
    s32 temp_r5;
    s32 temp_r7;
    s32 temp_r8;
    s32 temp_r8_2;
    s32 temp_r9;
    s32 var_r3;
    s32 var_r4;
    s32 var_r7;
    u32 temp_r10;
    u32 temp_r12;
    u32 temp_r5_2;
    void *temp_r31;
    void *temp_r4;
    void *temp_r6_2;
    void *temp_r6;

    u8 *sp1C;
    temp_r31 = M2C_FIELD(arg0, void **, 0x1FB8);
    if (fn_801D946C((void *) arg0, 6) == 0) {
        temp_r4 = (void *) (arg0 + 0xD90);
        if ((s32) M2C_FIELD(arg0, s32 *, 0xD90) == 0) {
            var_r4 = 0;
        } else {
            temp_r3 = M2C_FIELD(temp_r4, s32 *, 4);
            temp_r10 = M2C_FIELD(temp_r4, s16 *, 0x20) + M2C_FIELD(temp_r4, s16 *, 0x22);
            temp_r12 = temp_r10 >> 0x1FU;
            temp_r0 = *((u8 *)&lbl_8021A4D0 + (temp_r3 * 4));
            temp_r7 = M2C_FIELD(temp_r4, s32 *, 0x18) + (M2C_FIELD(temp_r4, s32 *, 0x1C) + 1);
            temp_r5 = (s32) (temp_r12 + temp_r10) >> 1;
            temp_r26 = (s32) (temp_r7 + temp_r5) / temp_r0;
            temp_r8 = M2C_FIELD(temp_r4, s32 *, 0x14);
            temp_r9 = M2C_FIELD(temp_r4, s32 *, 0x10);
            temp_r5_2 = (temp_r8 + temp_r26) / 60;
  temp_r8_2 = (temp_r8 + temp_r26) % 60;
             var_r7 = (temp_r7 + temp_r5) % temp_r0;
            if ((s32) M2C_FIELD(temp_r4, s32 *, 8) != 0) {
                if (temp_r8_2 == 0) {
                    if ((((temp_r9 + temp_r5_2) % 60) % 10) != 0) {
                        if (var_r7 != 0) {
                            if (var_r7 == 1) {
                                goto block_8;
                            }
                        } else {
block_8:
                            var_r7 = 2;
                        }
                    }
                }
            }
            *((s32 *) &sp20) = temp_r3;
            sp24 = M2C_FIELD(temp_r4, s32 *, 8);
            sp28 = M2C_FIELD(temp_r4, s32 *, 0xC) + ((temp_r9 + temp_r5_2) / 60);
            sp2C = (temp_r9 + temp_r5_2) % 60;
            *((s32 *) &sp30) = temp_r8_2;
            *((s32 *) &sp34) = var_r7;
            sp3E = ((temp_r10 & 1) ^ temp_r12) - temp_r12;
            sp38 = 0;
            fn_801DA1CC((s32) &sp20, (s32) &sp10, (s32) &sp14);
            var_r4 = sp10 - M2C_FIELD((arg0 + 0xD64), s32 *, 0x24);
        }
        goto block_18;
    }
    if ((u32) M2C_FIELD(M2C_FIELD(arg0, void **, 0), u32 *, 0xC) != (u32) &lbl_8021A328) {
        sp8 = 0;
        spC = 0xAC44;
        goto block_14;
    }
    if (fn_801CDC9C((void *) arg0, &sp8, &spC) == 0) {
        var_r4 = -1;
    } else {
block_14:
        M2C_FIELD(arg0, s32 *, 0xF18) = (s32) (M2C_FIELD(arg0, s32 *, 0xF18) + sp8);
        /* add `extern f32 fn_801DF5FC(s32);` at file scope if retail shows a bare `bl` with no conversion */
        var_r4 = fn_801DF5FC(M2C_FIELD(arg0, s32 *, 0xF18), M2C_FIELD(arg0, s32 *, 0xD8C), spC) - M2C_FIELD(arg0, s32 *, 0xE8C);
        if (var_r4 < 0) {
            var_r4 = 0;
        }
    }
    if (var_r4 < 0) {
        var_r3 = -1;
    } else {
block_18:
        if (var_r4 > 0) {
            fn_801CDE00((void *) arg0, var_r4);
            M2C_FIELD(temp_r31, s32 *, 0x88) = (s32) (M2C_FIELD(temp_r31, s32 *, 0x88) + 1);
        }
        fn_801DAD58(arg0 + 0xD64, 0x7FFFFFFF);
        fn_801DAD58(arg0 + 0xD90, -1);
        var_r3 = 0;
        M2C_FIELD(temp_r31, s32 *, 0x78) = 0xC0;
    }
    if (var_r3 == -1) {
        return -1U;
    }
loop_23:
    M2C_FIELD(M2C_FIELD(arg1, M2C_UNK *, 0), M2C_UNK (**)(u32, M2C_UNK, M2C_UNK, s32 *), 0x18)(arg1, 1, 4, &sp18);
    if ((u32) sp1C == 4) {
        if (fn_801B48A8(sp18) == 0x80) {
            temp_r6 = (void *) (M2C_FIELD(arg1, M2C_UNK *, 0));
            M2C_FIELD(temp_r6, M2C_UNK (**)(u32, M2C_UNK, s32 *, void *), 0x20)(arg1, 0, &sp18, temp_r6);
            fn_801CCAD8((s32) arg0, M2C_FIELD(arg0, s32 *, 0x1FC0), 4);
            M2C_FIELD(arg0, s32 *, 0x9A4) = (s32) (M2C_FIELD(arg0, s32 *, 0x9A4) + 4);
            M2C_FIELD(arg0, s32 *, 0x9A0) = (s32) (M2C_FIELD(arg0, s32 *, 0x9A0) + M2C_CARRY);
            goto loop_23;
        }
    }
    temp_r6_2 = (void *) (M2C_FIELD(arg1, M2C_UNK *, 0));
    M2C_FIELD(temp_r6_2, M2C_UNK (**)(u32, M2C_UNK, s32 *, void *), 0x1C)(arg1, 1, &sp18, temp_r6_2);
    return 0U;
}
