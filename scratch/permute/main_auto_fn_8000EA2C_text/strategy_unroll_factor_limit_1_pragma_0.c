#pragma ppc_unroll_factor_limit 1
#include "types.h"

extern volatile u32 lbl_80385B58;
extern u32 lbl_80385B5C;
extern volatile u32 lbl_80385B60;
extern f32 lbl_80385B64;
extern f32 lbl_80385B68;
extern f32 lbl_80385B6C;
extern const f32 lbl_80386C24;
extern f32 lbl_80386C30;

void fn_8000EA2C(u32 arg0, u32 arg1, u32 arg2) {
    f32 temp_f5;
    s32 temp_r3;

    temp_r3 = fn_800A16AC();
    *((s32 *) &lbl_80385B58) = arg0;
    *((s32 *) &lbl_80385B5C) = arg1;
    *((s32 *) &lbl_80385B60) = arg2;
    fn_800A16B4(1);
    if ((s32) lbl_80385B58 != 0) {
        lbl_80385B68 = lbl_80385B6C;
        lbl_80385B64 = (f32) lbl_80385B58;
    } else if ((s32) lbl_80385B5C) {
        lbl_80385B68 = lbl_80386C30;
        lbl_80385B6C = lbl_80386C30;
        lbl_80385B64 = (f32) lbl_80385B5C;
        fn_800A0EEC(0U, 0U, 0x280U, 0x1C0U, M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), lbl_80386C24, lbl_80386C24, lbl_80386C24, lbl_80386C30, M2C_ERROR(/* Read from unset register $f5 */));
    } else if ((s32) lbl_80385B60) {
        temp_f5 = (f32) lbl_80385B60;
        lbl_80385B6C = lbl_80385B68;
        lbl_80385B64 = temp_f5;
        fn_800A0EEC(0U, 0U, 0x280U, 0x1C0U, M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), lbl_80386C24, lbl_80386C24, lbl_80386C24, lbl_80386C30, temp_f5);
    } else {
        lbl_80385B6C = lbl_80386C24;
    }
    fn_800A16B4((s32) (s8) temp_r3);
}
