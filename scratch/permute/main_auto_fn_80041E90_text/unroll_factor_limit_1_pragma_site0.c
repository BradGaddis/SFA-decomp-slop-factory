#pragma ppc_unroll_factor_limit 1
#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_8029A8B0;
extern f32 lbl_80385B08;
extern const f32 lbl_803875C0;
extern const f32 lbl_803875E8;
extern f32 lbl_80387610;
extern f32 lbl_80387614;
extern const f32 lbl_80387618;

u32 fn_80041E90(u32 arg0) {
    M2C_UNK sp8;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f1;
    f32 var_f1;
    s32 var_r3;
    u32 temp_ret;
    u32 var_r4;
    void *__restrict temp_r31;

    var_r3 = fn_80040EE0((void *) arg0);
    if ((u32) var_r3 != 0U) {
        temp_r31 = M2C_FIELD(arg0, void **, 0x80);
        if ((u32) M2C_FIELD(arg0, u32 *, 0x74) != 0U) {
            M2C_FIELD(arg0, u32 *, 0x110) = 0U;
            M2C_FIELD(arg0, f32 *, 0x114) = (f32) lbl_803875C0;
            M2C_FIELD(arg0, u32 *, 0x74) = 0U;
        }
        if ((M2C_FIELD(((u8 *)&lbl_8029A8B0 + (M2C_FIELD(arg0, s32 *, 0x78) * 0x98)), s32 *, 0x10) & 0x40) && ((temp_f1 = M2C_FIELD(arg0, f32 *, 0x114), M2C_ERROR(/* unknown instruction: cror eq, lt, eq */), ((temp_f1 == lbl_803875C0) != 0)) || (M2C_ERROR(/* unknown instruction: cror eq, gt, eq */), ((temp_f1 == lbl_803875E8) != 0)))) {
            var_r4 = 0xB8;
            M2C_FIELD(arg0, u32 *, 0x110) = (u32) (1 - M2C_FIELD(arg0, u32 *, 0x110));
            if ((u32) M2C_FIELD(arg0, u32 *, 0x110) != 0U) {
                var_r4 = 0xB7;
            }
            fn_80091A44((u32) (s8) M2C_FIELD(temp_r31, u8 *, 0x1FA), var_r4, 0U, 0U, 0U, lbl_803875E8, lbl_803875C0, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */));
        }
        if ((u32) M2C_FIELD(arg0, u32 *, 0x110) != 0U) {
            var_f1 = lbl_803875E8;
            M2C_FIELD(arg0, f32 *, 0x114) = (f32) (M2C_FIELD(arg0, f32 *, 0x114) + (lbl_80385B08 / lbl_80387610));
            temp_f0 = M2C_FIELD(arg0, f32 *, 0x114);
            if (temp_f0 > var_f1) {

            } else {
                var_f1 = temp_f0;
            }
            M2C_FIELD(arg0, f32 *, 0x114) = var_f1;
        } else {
            var_f1 = lbl_803875C0;
            M2C_FIELD(arg0, f32 *, 0x114) = (f32) (M2C_FIELD(arg0, f32 *, 0x114) - (lbl_80385B08 / lbl_80387610));
            temp_f0_2 = M2C_FIELD(arg0, f32 *, 0x114);
            if (var_f1 > temp_f0_2) {

            } else {
                var_f1 = temp_f0_2;
            }
            M2C_FIELD(arg0, f32 *, 0x114) = var_f1;
        }
        fn_80013454(M2C_BITWISE(f32, fn_80013454(var_f1, M2C_FIELD(arg0, f32 *, 0x114), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */))), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */));
        M2C_FIELD(arg0, s32 *, 0x50) = (s32) -(M2C_FIELD(temp_r31, s16 *, 0x154) + M2C_FIELD(temp_r31, s16 *, 0x1E6));
        M2C_FIELD(arg0, s32 *, 0x54) = (s32) (M2C_FIELD(temp_r31, s16 *, 0x156) + (M2C_FIELD(temp_r31, s16 *, 0x1E8) + 0x8000));
        M2C_FIELD(arg0, s32 *, 0x58) = 0;
        temp_ret = fn_8003C180(2U, lbl_80387614, lbl_80387618, lbl_803875E8 - M2C_FIELD(arg0, f32 *, 0x114));
        var_r3 = temp_ret;
        M2C_FIELD(arg0, f32 *, 0x60) = M2C_BITWISE(f32, temp_ret);
    }
    return (u32) var_r3;
}
