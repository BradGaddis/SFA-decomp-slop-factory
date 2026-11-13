#include "types.h"

M2C_UNK fn_8015EAE8(s32, M2C_UNK *);                /* extern */
__declspec(section ".data") extern M2C_UNK lbl_80223480;
extern f32 lbl_80385B08;
extern f32 lbl_80385CB8;
extern u8 lbl_80385CBC;
extern const f32 lbl_80386F38;
extern const f32 lbl_80386F4C;
extern f32 lbl_80386F50;
extern f32 lbl_80386F54;
extern const f32 lbl_80386F58;
extern const f32 lbl_80386F5C;
extern const f32 lbl_80386F60;

u32 fn_800208FC(u32 arg0, u32 arg1, u32 arg2, u32 arg3, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4) {
    M2C_UNK sp30;
    f32 sp20;
    s32 sp14;
    s32 sp10;
    f32 temp_f1;
    f32 temp_f30;
    f32 temp_f4;
    f32 temp_f5;
    f32 temp_f5_2;
    f32 temp_ret_2;
    f32 var_f30;
    f32 var_f4;
    s32 temp_r3;
    s32 temp_r3_2;
    s32 temp_r5;
    u16 var_r28;
    u32 temp_ret;
    u32 var_r3;

    u32 saved_reg_f30;
    u32 saved_reg_r31;
    u32 saved_reg_r30;
    u32 saved_reg_r29;
    u32 saved_reg_r28;
    u32 sp24;
    u32 sp28;
    u32 saved_reg_lr;
    u32 saved_reg_f31;
    M2C_FIELD(M2C_ERROR(/* Read from unset register $r12 */), s32 *, 4) = (s32) saved_reg_lr;
    M2C_FIELD(M2C_ERROR(/* Read from unset register $r12 */), f64 *, -0x10) = (f64) saved_reg_f31;
    M2C_FIELD(M2C_ERROR(/* Read from unset register $r12 */), f64 *, -0x20) = (f64) saved_reg_f30;
    M2C_FIELD(M2C_ERROR(/* Read from unset register $r12 */), s32 *, -0x24) = (s32) saved_reg_r31;
    M2C_FIELD(M2C_ERROR(/* Read from unset register $r12 */), s32 *, -0x28) = (s32) saved_reg_r30;
    M2C_FIELD(M2C_ERROR(/* Read from unset register $r12 */), s32 *, -0x2C) = (s32) saved_reg_r29;
    M2C_FIELD(M2C_ERROR(/* Read from unset register $r12 */), s32 *, -0x30) = (s32) saved_reg_r28;
    temp_f1 = M2C_BITWISE(f32, fn_80020510(M2C_BITWISE(f32, fn_8015E8A8(farg0, farg1, farg2, farg3)), M2C_ERROR(/* Read from unset register $f2 */)));
    fn_800319F0((u32) &sp14, (u32) &sp10, (u32) &sp30, temp_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */));
    temp_r3 = M2C_FIELD(arg2, s32 *, 0x38);
    if (!(sp14 > temp_r3)) {
        return var_r3;
    }
        sp14 = temp_r3;
        }
        temp_r3_2 = M2C_FIELD(arg2, s32 *, 0x3C);
        if (sp14 < temp_r3_2) {
        sp14 = temp_r3_2;
        }
        M2C_FIELD(arg0, u32 *, 0x90) = fn_80031934(M2C_FIELD(arg0, u32 *, 0x90), (u32) sp14, (u32) M2C_FIELD(arg2, s16 *, 0x40), 0U);
        var_r28 = sp10 - M2C_FIELD(arg0, u32 *, 0x94);
        if ((s32) var_r28 >= 0x8000) {
        var_r28 += 0xFFFF0000;
        }
        if ((s8) lbl_80385CBC == 0) {
        lbl_80385CBC = 1;
        lbl_80385CB8 = lbl_80386F4C;
        }
        temp_f5 = temp_f1 / lbl_80385CB8;
        var_f4 = temp_f5;
        temp_f30 = lbl_80386F54 - (f32) fabs((f32) var_r28 / lbl_80386F50);
        if (temp_f5 > lbl_80386F58) {
        var_f4 = lbl_80386F58;
        }
        temp_f5_2 = M2C_FIELD(arg2, f32 *, 0x18);
        temp_f4 = (temp_f30 * (var_f4 - lbl_80386F54)) + lbl_80386F54;
        M2C_FIELD(arg2, f32 *, 0x10) = M2C_BITWISE(f32, fn_800317AC(0x96U, M2C_FIELD(arg2, f32 *, 0x10), (temp_f4 * lbl_80386F5C * (M2C_FIELD(arg2, f32 *, 0x14) - temp_f5_2)) + temp_f5_2, lbl_80386F38, temp_f4, temp_f5_2, M2C_ERROR(/* Read from unset register $f6 */)));
        temp_r5 = M2C_FIELD(arg2, s32 *, 0x30);
        var_f30 = ((f32) fabs(temp_f30) * (f32) (M2C_FIELD(arg2, s32 *, 0x34) - temp_r5)) + (f32) temp_r5;
        if ((s32) var_r28 < 0) {
        var_f30 = -var_f30;
        }
        M2C_FIELD(arg0, u32 *, 0x98) = fn_80031934(M2C_FIELD(arg0, u32 *, 0x98), (u32) (s32) (lbl_80386F60 * var_f30), 0x1AEU, 0U);
        M2C_FIELD(arg0, u32 *, 0x94) = (u32) (M2C_FIELD(arg0, u32 *, 0x94) + (s32) var_f30);
        fn_8015D1C4();
        temp_ret = fn_8015D484(M2C_FIELD(arg0, u32 *, 0x94), M2C_ERROR(/* Read from unset register $r4 */), M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
        fn_8015D2A4(M2C_FIELD(arg0, u32 *, 0x90), (u32) (u64) temp_ret, M2C_ERROR(/* Read from unset register $r5 */), M2C_BITWISE(f32, temp_ret), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
        fn_8015EAE8(arg2 + 0x20, &lbl_80223480);
        var_r3 = fn_8015E8DC(M2C_FIELD(arg2, f32 *, 0x10) * lbl_80385B08, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */));
        M2C_FIELD(arg0, f32 *, 0x80) = (f32) (M2C_FIELD(arg0, f32 *, 0x80) + sp20);
        M2C_FIELD(arg0, f32 *, 0x84) = (f32) (M2C_FIELD(arg0, f32 *, 0x84) + sp24);
        M2C_FIELD(arg0, f32 *, 0x88) = (f32) (M2C_FIELD(arg0, f32 *, 0x88) + sp28);
        if (arg3 != 0) {
        M2C_FIELD(arg3, f32 *, 0) = temp_f1;
        temp_ret_2 = fn_8015ECBC(&sp30, arg2 + 0x20);
        var_r3 = M2C_BITWISE(u32, temp_ret_2);
        M2C_FIELD(arg3, f32 *, 4) = temp_ret_2;
}
