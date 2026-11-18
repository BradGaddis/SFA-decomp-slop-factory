#pragma ppc_unroll_factor_limit 1
#include "types.h"

s32 fn_11_34C24(s32);                               /* extern */
s32 fn_8001CFEC();                                  /* extern */
__declspec(section ".data") extern const f32 lbl_11_rodata_918;
__declspec(section ".data") extern const f32 lbl_11_rodata_92C;
extern M2C_UNK lbl_802A2D20;

s32 fn_11_B3CC(void *arg0, void *arg1, s32 arg2) {
    u16 s0;
    s32 temp_ret;
    s8 var_r5;
    u8 var_r5_2;
    u16 temp_r3_2;
    u32 temp_r3;
    u32 temp_ret_2;
    u32 var_r4;
    void *temp_r27;
    void *temp_r30;
    void *temp_r3_3;
    void *temp_r3_4;
    u32 b0;

    temp_r30 = M2C_FIELD(arg0, void **, 0x10);
    if (M2C_FIELD(arg0, s16 *, 0xDE) <= 0) {
        return 1;
    }
    if (arg1 == NULL) {
        return 0;
    }
    if ((u16) M2C_FIELD(arg1, u16 *, 0x28) >= 0x27U) {
        return 0;
    }
    temp_ret = fn_8001CFEC();
    if (temp_ret != 0) {
        return 0;
    }
    if (M2C_FIELD(temp_r30, s16 *, 0xDE) <= 0) {
        return 0;
    }
    if ((u8) M2C_FIELD(&lbl_802A2D20, u8 *, 0xA8) != 0) {
        return 0;
    }
    temp_r27 = (void *)(M2C_FIELD(arg0, s32 *, 0x160) + (M2C_FIELD(arg0, s32 *, 0x100) * 0x30));
    /* add `extern f32 fn_801F6038(s32);` at file scope if retail shows a bare `bl` with no conversion */
    /* add `extern f32 fn_801F6038(s32);` at file scope if retail shows a bare `bl` with no conversion */
    /* add `extern f32 fn_801F6038(s32);` at file scope if retail shows a bare `bl` with no conversion */
    /* add `extern f32 fn_801F6038(s32);` at file scope if retail shows a bare `bl` with no conversion */
    /* add `extern f32 fn_801F6038(s32);` at file scope if retail shows a bare `bl` with no conversion */
    /* add `extern f32 fn_801F6038(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_ret_2 = fn_801F6038(M2C_FIELD(temp_r27, s32 *, 0x20), (s32) (u32) (u64) temp_ret);
    var_r4 = (u32) (u64) temp_ret_2;
    if ((s32) M2C_FIELD(temp_r30, s32 *, 0x128) == temp_ret_2) {
        M2C_FIELD(arg0, f32 *, 0xE8) = (f32) lbl_11_rodata_918;
        var_r4 = (u32) (u64) fn_800EB088(arg2 + 8, (u32) M2C_FIELD(arg1, u8 *, 0x2A), 5U, 0U);
    }
    temp_r3 = fn_8001EEC0((u32) arg1, var_r4);
    M2C_FIELD(arg0, u16 *, 0xE2) = (u16) (M2C_FIELD(arg0, u16 *, 0xE2) + temp_r3);
    M2C_FIELD(arg0, s16 *, 0xDE) = (s16) (M2C_FIELD(arg0, s16 *, 0xDE) - temp_r3);
    if ((s32) M2C_FIELD(temp_r27, s32 *, 0x20) == (s32) M2C_FIELD(temp_r30, s32 *, 0x12C)) {
        temp_r3_2 = M2C_FIELD(arg0, u16 *, 0xE2);
        if (temp_r3_2 > (u16) M2C_FIELD(temp_r30, u16 *, 0xE2)) {
            M2C_FIELD(temp_r30, u16 *, 0xE2) = temp_r3_2;
        }
        if ((M2C_FIELD(temp_r30, s16 *, 0xDE) - M2C_FIELD(temp_r30, u16 *, 0xE2)) <= 0) {
            M2C_FIELD(temp_r30, s16 *, 0xDE) = 0;
            fn_80126D9C(fn_11_34C24(M2C_FIELD(arg1, s32 *, 0)));
            if (M2C_FIELD(arg0, s16 *, 0xF4) == 0x70) {
                temp_r3_3 = M2C_FIELD(temp_r30, void **, 0x100);
                if (temp_r3_3 == NULL) {
                    var_r5 = 0;
                } else {
                    var_r5 = (s8) M2C_FIELD(temp_r3_3, u8 *, 4);
                }
                M2C_FIELD(&lbl_802A2D20, s16 *, 0xD0) = (s16) (M2C_FIELD(&lbl_802A2D20, s16 *, 0xD0) | (1 << var_r5));
            }
            M2C_FIELD(arg0, s16 *, 0xDE) = 0;
            fn_80020FD4((u32) arg0);
            return 1;
        }
        goto block_31;
    }
    if (M2C_FIELD(arg0, s16 *, 0xDE) <= 0) {
        fn_80126D9C(fn_11_34C24(M2C_FIELD(arg1, s32 *, 0)));
        if (M2C_FIELD(arg0, s16 *, 0xF4) == 0x70) {
            temp_r3_4 = M2C_FIELD(temp_r30, void **, 0x100);
            if (temp_r3_4 == NULL) {
                var_r5_2 = 0;
            } else {
                var_r5_2 = (s8) M2C_FIELD(temp_r3_4, u8 *, 4);
            }
            M2C_FIELD(&lbl_802A2D20, s16 *, 0xD0) = (s16) (M2C_FIELD(&lbl_802A2D20, s16 *, 0xD0) | (1 << var_r5_2));
        }
        M2C_FIELD(arg0, s16 *, 0xDE) = 0;
        fn_80020FD4((u32) arg0);
        return 1;
    }
block_31:
    fn_8009145C(0x36U, arg2 + 8, 0U, 0U, M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */), lbl_11_rodata_918, lbl_11_rodata_92C);
    return 0;
}
