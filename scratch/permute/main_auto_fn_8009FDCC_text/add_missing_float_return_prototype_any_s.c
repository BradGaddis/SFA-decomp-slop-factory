#include "types.h"

M2C_UNK fn_800A8D5C(M2C_UNK);                       /* extern */
M2C_UNK fn_800A8D94(M2C_UNK, M2C_UNK);              /* extern */
__declspec(section ".data") extern M2C_UNK lbl_802350C0;
__declspec(section ".data") extern M2C_UNK lbl_802A2D0C;
extern s32 lbl_80385AF4;
extern u32 lbl_80385FEC;
extern const f32 lbl_80388AB4;
extern f32 lbl_80388AB8;
extern f32 lbl_80388AC0;
extern f32 lbl_80388AC4;
extern M2C_UNK lbl_80388AC8;
extern f32 lbl_80388AD0;
extern f32 lbl_80388AD4;
extern const M2C_UNK lbl_80388AD8;
extern const M2C_UNK lbl_80388AE0;
extern const f32 lbl_80388AE8;
extern f64 lbl_80388AF0;

u32 fn_8009FDCC(u32 arg0, u32 arg1, u32 arg2, f32 farg0) {
    f32 temp_f2;
    f32 temp_f30;
    f32 temp_f31;
    s32 temp_r24;
    s32 temp_r28;
    s32 temp_r29;
    s32 temp_r29_2;
    u8 var_r28;
    u32 temp_r3;
    u32 temp_r3_2;
    u32 temp_r3_3;
    u32 temp_r4;
    u32 temp_ret;
    u32 var_r4;
    u32 temp_ret_2;

    fn_8015D1C4();
    *((s32 *) &temp_r4) = lbl_80385FEC;
    temp_r3 = temp_r4 + ((0x10000 / (s32) lbl_80385AF4) * 2);
    *((s32 *) &lbl_80385FEC) = temp_r3;
    temp_f31 = (lbl_80388AC0 * M2C_BITWISE(f32, fn_8015EFD0(temp_r3, temp_r4, M2C_ERROR(/* Read from unset register $f1 */)))) + lbl_80388AC0;
    fn_800A90E0(0);
    if ((s32) M2C_FIELD(&lbl_802A2D0C, u8 *, 6) != 1) {
        var_r28 = 0x18;
        fn_800A8D94(0, 0);
    } else {
        var_r28 = 0x24;
        fn_800A8D94(0, 0);
    }
    temp_f30 = (f32) var_r28 * lbl_80388AC4;
    fn_800A8DA8((u32) var_r28);
    temp_r3_2 = fn_800A8E98((u32) &lbl_802350C0, (u32) &lbl_80388AC8, (u32) ((1 - M2C_FIELD(&lbl_802A2D0C, u8 *, 6)) | (M2C_FIELD(&lbl_802A2D0C, u8 *, 6) - 1)) >> 0x1FU);
    temp_r3_3 = fn_800A9068(temp_r3_2);
    temp_r29 = var_r28 * (temp_r3_3 + 1);
    temp_f2 = lbl_80388AB4 - (f32) (temp_r29 + 0x28);
    temp_r24 = (s32) (temp_f2 * lbl_80388AC0);
    fn_800A1160(0x10003A0FU, 0x38U, (u32) temp_r24, M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), lbl_80388AB8, temp_f2, (f32) lbl_80388AF0, lbl_80388AB4, M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */));
    fn_800A0FF0(0x10003A10U, 0x38U, temp_r24 + 0x28, M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), lbl_80388AB8, lbl_80388AB8, (temp_f30 * (f32) (temp_r3_3 + 1)) + lbl_80388AD0, (f32) lbl_80388AF0, M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */));
    fn_800A1160(0x10003A11U, 0x38U, (u32) (s32) (lbl_80388AD4 + (f32) (temp_r24 + temp_r29 + 0x28)), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), lbl_80388AB8, (f32) lbl_80388AF0, lbl_80388AD4, M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */));
    temp_r29_2 = temp_r24 + 0x30;
    fn_800A8E6C(0x46, temp_r29_2 - 0x18);
    fn_800A8DF0(lbl_80388AB8, lbl_80388AB8);
    fn_800A8E04(lbl_80388AB8, lbl_80388AB8, lbl_80388AB8, lbl_80388AB8, M2C_ERROR(/* Read from unset register $f5 */));
    temp_r28 = temp_r29_2 + ((var_r28 * temp_r3_3) + 0xC);
    fn_800A8E6C(0xF6, temp_r28);
    temp_ret = fn_800A8E98((u32) &lbl_802350C0, (u32) &lbl_80388AD8, (u32) ((1 - M2C_FIELD(&lbl_802A2D0C, u8 *, 6)) | (M2C_FIELD(&lbl_802A2D0C, u8 *, 6) - 1)) >> 0x1FU);
    fn_800A8774(temp_ret, 1U, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_BITWISE(f32, temp_ret), M2C_ERROR(/* Read from unset register $f2 */));
    if ((s32) M2C_FIELD(&lbl_802A2D0C, u8 *, 6) != 1) {
        fn_800A8E6C(0x171, temp_r28);
    } else {
        fn_800A8E6C(0x164, temp_r28);
    }
    /* add `extern f32 fn_800A8E98(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_ret_2 = fn_800A8E98((u32) &lbl_802350C0, (u32) &lbl_80388AE0, (u32) ((1 - M2C_FIELD(&lbl_802A2D0C, u8 *, 6)) | (M2C_FIELD(&lbl_802A2D0C, u8 *, 6) - 1)) >> 0x1FU);
    fn_800A8774(temp_ret_2, 1U, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_BITWISE(f32, temp_ret_2), M2C_ERROR(/* Read from unset register $f2 */));
    if ((s32) arg0 != 0) {
        var_r4 = 0xD8;
    } else if ((s32) M2C_FIELD(&lbl_802A2D0C, u8 *, 6) != 1) {
        var_r4 = 0x149;
    } else {
        var_r4 = 0x152;
    }
    fn_800A1160(0x10003A17U, var_r4, temp_r28 - 4, M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), temp_f31, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */));
    fn_800A8DF0(lbl_80388AE8, lbl_80388AB8);
    fn_800A8E04(lbl_80388AB8, lbl_80388AB8, lbl_80388AB8, lbl_80388AB8, M2C_ERROR(/* Read from unset register $f5 */));
    fn_800A8E6C(0x46, temp_r29_2);
    fn_800A8D5C(1);
    fn_8017BC00();
    fn_800A8278(0x1F4U, temp_r3_2, temp_r3_3 + 1, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */));
    return fn_800A8DF0(lbl_80388AB8, lbl_80388AB8);
}
