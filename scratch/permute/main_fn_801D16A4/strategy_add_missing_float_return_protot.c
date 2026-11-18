#include "types.h"

void *fn_801B788C();                                /* extern */
__declspec(section ".data") extern M2C_UNK lbl_8036CE28;

    extern M2C_UNK __attribute__((aligned(16))) fn_801D12D8;
u32 fn_801D16A4(u32 arg0) {
    s32 temp_r3;
    s32 temp_r6;
    s32 var_r0;
    s32 var_r4;
    s32 var_r5;
    u32 temp_r30;
    u32 temp_r3_3;
    u32 b0;
    void *temp_r3_2;
    u8 *var_r8;

    if (fn_801D946C((void *) arg0, 5) == 0) {
        return 0U;
    }
    temp_r30 = arg0 + 0x23A0;
    M2C_FIELD(arg0, u32 *, 0x1FB8) = temp_r30;
    temp_r3 = fn_801D131C(arg0, temp_r30);
    if (temp_r3 != 0) {
        return (u32) temp_r3;
    }
    /* add `extern f32 fn_801B788C(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_r3_2 = fn_801B788C();
    if (temp_r3_2 == NULL) {
        return fn_801CEB3C(0, -0xFFF0F6);
    }
    if (fn_801B504C(temp_r3_2, (s32) fn_801D12D8, (s32) arg0) != 0) {
        fn_801B7584((u32) temp_r3_2);
        return fn_801CEB3C(0, -0xFFF0F5);
    }
    fn_801B749C((u32) temp_r3_2, 1U, fn_801D946C((void *) arg0, 0));
    fn_801B749C((u32) temp_r3_2, 2U, fn_801D946C((void *) arg0, 1));
    fn_801B749C((u32) temp_r3_2, 6U, M2C_FIELD(arg0, u32 *, 0x38));
    M2C_FIELD(arg0, void **, 0x23A0) = temp_r3_2;
    if (fn_801D7024() != 0) {
        temp_r3_3 = M2C_FIELD(arg0, u32 *, 0x1FB8);
        var_r8 = (unsigned char *) (temp_r3_3 + 0xF80);
        if ((u32) M2C_FIELD(&lbl_8036CE28, u32 *, 0xC) != 0U) {
            if ((s32) M2C_FIELD(&lbl_8036CE28, s32 *, 8) != 0) {
                if ((s32) M2C_FIELD(&lbl_8036CE28, s32 *, 4) == 0) {
                    goto block_12;
                }
                if ((s32) M2C_FIELD(&lbl_8036CE28, s32 *, 8) < (s32) (M2C_FIELD(arg0, s32 *, 0x2C) + 3)) {
                    fn_801CEB3C((s32) arg0, -0xFFF0E3);
                } else {
                    M2C_FIELD(temp_r3_3, u32 *, 0xF80) = (u32) M2C_FIELD(&lbl_8036CE28, u32 *, 0xC);
                    var_r5 = 0;
                    M2C_FIELD(var_r8, s32 *, 4) = (s32) M2C_FIELD(&lbl_8036CE28, s32 *, 8);
                    temp_r6 = M2C_FIELD(&lbl_8036CE28, s32 *, 8) - 1;
                    M2C_FIELD(var_r8, s32 *, 8) = (s32) M2C_FIELD(&lbl_8036CE28, s32 *, 4);
                    M2C_FIELD(var_r8, u32 *, 0xC) = (u32) M2C_FIELD(&lbl_8036CE28, u32 *, 0xC);
                    var_r4 = M2C_FIELD(&lbl_8036CE28, u32 *, 0xC) + M2C_FIELD(&lbl_8036CE28, s32 *, 4);
                    M2C_FIELD(var_r8, s32 *, 0x10) = 0;
loop_17:
                    var_r0 = 0x10;
                    if ((temp_r6 < 0x10) != 0) {
                        var_r0 = temp_r6;
                    }
                    if (var_r5 < var_r0) {
                        M2C_FIELD(var_r8, s32 *, 0x14) = var_r4;
                        var_r4 += M2C_FIELD(&lbl_8036CE28, s32 *, 4);
                        var_r5 += 1;
                        M2C_FIELD(var_r8, s32 *, 0x18) = 0;
                        var_r8 += 8;
                        goto loop_17;
                    }
                }
            } else {
                goto block_12;
            }
        } else {
block_12:
            M2C_FIELD(temp_r3_3, u32 *, 0xF80) = 0U;
            M2C_FIELD(var_r8, s32 *, 4) = 0;
            M2C_FIELD(var_r8, s32 *, 8) = 0;
            M2C_FIELD(var_r8, u32 *, 0xC) = 0U;
            M2C_FIELD(var_r8, s32 *, 0x10) = 0;
            M2C_FIELD(var_r8, s32 *, 0x14) = 0;
            M2C_FIELD(var_r8, s32 *, 0x18) = 0;
            M2C_FIELD(var_r8, s32 *, 0x1C) = 0;
            M2C_FIELD(var_r8, s32 *, 0x20) = 0;
            M2C_FIELD(var_r8, s32 *, 0x24) = 0;
            M2C_FIELD(var_r8, s32 *, 0x28) = 0;
            M2C_FIELD(var_r8, s32 *, 0x2C) = 0;
            M2C_FIELD(var_r8, s32 *, 0x30) = 0;
            M2C_FIELD(var_r8, s32 *, 0x34) = 0;
            M2C_FIELD(var_r8, s32 *, 0x38) = 0;
            M2C_FIELD(var_r8, s32 *, 0x3C) = 0;
            M2C_FIELD(var_r8, s32 *, 0x40) = 0;
            M2C_FIELD(var_r8, s32 *, 0x44) = 0;
            M2C_FIELD(var_r8, s32 *, 0x48) = 0;
            M2C_FIELD(var_r8, s32 *, 0x4C) = 0;
            M2C_FIELD(var_r8, s32 *, 0x50) = 0;
            M2C_FIELD(var_r8, s32 *, 0x54) = 0;
            M2C_FIELD(var_r8, s32 *, 0x58) = 0;
            M2C_FIELD(var_r8, s32 *, 0x5C) = 0;
            M2C_FIELD(var_r8, s32 *, 0x60) = 0;
            M2C_FIELD(var_r8, s32 *, 0x64) = 0;
            M2C_FIELD(var_r8, s32 *, 0x68) = 0;
            M2C_FIELD(var_r8, s32 *, 0x6C) = 0;
            M2C_FIELD(var_r8, s32 *, 0x70) = 0;
            M2C_FIELD(var_r8, s32 *, 0x74) = 0;
            M2C_FIELD(var_r8, s32 *, 0x78) = 0;
            M2C_FIELD(var_r8, s32 *, 0x7C) = 0;
            M2C_FIELD(var_r8, s32 *, 0x80) = 0;
            M2C_FIELD(var_r8, s32 *, 0x84) = 0;
            M2C_FIELD(var_r8, s32 *, 0x88) = 0;
            M2C_FIELD(var_r8, s32 *, 0x8C) = 0;
            M2C_FIELD(var_r8, s32 *, 0x90) = 0;
        }
    }
    return 0U;
}
