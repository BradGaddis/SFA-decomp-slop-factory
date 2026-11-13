#include "types.h"

M2C_UNK memset(u32 *, M2C_UNK, M2C_UNK);            /* extern */
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802A3050;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern const f32 lbl_803870B8;
extern const f64 lbl_803870C0;
extern f32 lbl_803870C8;
extern const f32 lbl_803870D8;

extern M2C_UNK fn_800264B8;
u32 fn_80027C58(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4) {
    u16 s0;
    u8 sp3A;
    s16 sp38;
    s32 sp34;
    u8 sp30;
    f32 sp20;
    f32 sp1C;
    f32 sp18;
    f32 sp14;
    u32 sp10;
    M2C_UNK sp8;
    u32 temp_r26;
    u32 temp_r3;
    u32 temp_r3_2;
    u32 temp_ret;
    u32 var_r3;
    void *temp_r28;
    u32 b0;

    var_r3 = arg0;
    *((s32 *) &temp_r26) = var_r3;
    if ((arg2 >= 0) != 0) {
        if ((s32) arg2 >= 0xA8) {
            return var_r3;
        }
        if (((s32) arg2 == 0x17) || ((s32) arg2 == 0x20)) {
            temp_ret = fn_8003D1D4((u32) &lbl_802B2900, M2C_FIELD(&lbl_802A2B60, u32 *, 0x18C), -1U, 0x400U);
            temp_r3 = temp_ret;
            if (temp_r3 != 0) {
                /* add `extern f32 fn_8001F194(s32);` at file scope if retail shows a bare `bl` with no conversion */
                temp_r3_2 = fn_8001F194((u32) (u16) arg2, (u32) (u64) temp_ret);
                M2C_FIELD(temp_r3, u32 (**)(u32), 0x20) = (unsigned int (*)(unsigned int)) (fn_800264B8);
                M2C_FIELD(temp_r3, s32 *, 0x2C) = 0;
                M2C_FIELD(temp_r3, u32 *, 0xC0) = arg2;
                M2C_FIELD(temp_r3, s16 *, 0xD4) = (s16) arg4;
                M2C_FIELD(temp_r3, f32 *, 0xC4) = (f32) lbl_803870B8;
                M2C_FIELD(temp_r3, f32 *, 0xC8) = (f32) lbl_803870D8;
                M2C_FIELD(temp_r3, f32 *, 0xCC) = (f32) lbl_803870B8;
                M2C_FIELD(temp_r3, f32 *, 0xD0) = (f32) M2C_FIELD(temp_r3_2, s16 *, 6);
                M2C_FIELD(temp_r3, f32 *, 0x80) = (f32) M2C_FIELD(arg1, f32 *, 0);
                M2C_FIELD(temp_r3, f32 *, 0x84) = (f32) M2C_FIELD(arg1, f32 *, 4);
                M2C_FIELD(temp_r3, f32 *, 0x88) = (f32) M2C_FIELD(arg1, f32 *, 8);
                M2C_FIELD(temp_r3, u16 *, 6) = (u16) (M2C_FIELD(temp_r3, u16 *, 6) | 1);
                fn_800D335C((u32) &sp8, temp_r3 + 0xD8, 0U, 0x2A2U, arg1, 0U, 0U, 1U, lbl_803870C8);
            }
            return fn_8009145C(0x85U, arg1, 0U, 0U, M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */), lbl_803870C8, lbl_803870B8);
        }
        var_r3 = (unsigned int) ((void *) ((u32) &lbl_802A3050));
        temp_r28 = (void *) ((u32) (u8 *)&lbl_802A3050 + (arg2 * 0x28));
        if ((s16) M2C_FIELD(temp_r28, s16 *, 6) >= 0) {
            fn_8009145C(0x82U, arg1, 0U, 0U, arg4, M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */), lbl_803870C8, lbl_803870B8);
            fn_800CDEF4(0U, arg2, (u32) (u16) arg3, arg1, 0U, 1U, lbl_803870C8, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */));
            memset(&sp10, 0, 0x2C);
            sp10 = temp_r26;
            sp34 = 0xF70;
            sp30 = 1;
            sp14 = M2C_FIELD(arg1, f32 *, 0);
            sp18 = M2C_FIELD(arg1, f32 *, 4);
            sp1C = M2C_FIELD(arg1, f32 *, 8);
            sp20 = (f32) M2C_FIELD(temp_r28, s16 *, 6);
            sp38 = (s16) arg2;
            sp3A = (s8) arg4;
            var_r3 = fn_80025264((u32) &sp10, (f32) lbl_803870C0);
        }
        /* Duplicate return node #10. Try simplifying control flow for better match */
        return var_r3;
    }
    return var_r3;
}
