#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
extern u32 lbl_80385B14;
extern const f32 lbl_803871EC;
extern const f32 lbl_80387220;
extern const f32 lbl_80387244;
extern f32 lbl_80387250;

void fn_8002BF4C(u32 arg0) {
    u16 s0;
    f32 temp_f31;
    u32 var_r4;
    u8 temp_r4;

    __typeof__(fn_80070B80(M2C_ERROR(/* Read from unset register $f1 */))) __m2c_bw1;
    if (!(M2C_FIELD(&lbl_802A2B60, u16 *, 0x14A) & 4)) {
        goto block_2;
    }
    M2C_FIELD(arg0, f32 *, 0x2AC) = (f32) lbl_803871EC;
    return;
block_2:
    temp_r4 = M2C_FIELD(arg0, u8 *, 0xE6);
    if ((u32) lbl_80385B14 != temp_r4) {
        goto block_4;
    }
    fn_800335CC(arg0, arg0 + 0x100, arg0 + 0x1E8, arg0 + 0x230, (u32) (s8) M2C_FIELD(arg0, u8 *, 0x30A), M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */));
    fn_8003285C((void *) arg0);
    var_r4 = 0x43300000;
    M2C_FIELD(((u8 *)&lbl_802A2B60 + (M2C_FIELD(arg0, u8 *, 0xE6) * 0x48)), f32 *, 0x20) = (f32) ((f32) M2C_FIELD(arg0, s16 *, 0xEE) / lbl_80387250);
    goto block_5;
block_4:
    var_r4 = (u32) (u64) fn_8005DF68((u32) temp_r4, arg0 + 0x80, arg0 + 0x124, arg0, 0U, M2C_ERROR(/* Read from unset register $f1 */));
block_5:
    fn_80070C78(arg0 + 0x80, (s32) var_r4, M2C_ERROR(/* Read from unset register $r5 */));
    temp_f31 = M2C_ERROR(/* Read from unset register $f1 */);
    if (!(temp_f31 < lbl_803871EC)) {
        goto block_7;
    }
    M2C_FIELD(arg0, s8 *, 0x30E) = 3;
    M2C_FIELD(arg0, f32 *, 0x2AC) = (f32) lbl_803871EC;
    return;
block_7:
    fn_80070C78(arg0 + 0x80, M2C_ERROR(/* Read from unset register $r4 */), M2C_ERROR(/* Read from unset register $r5 */));
    __m2c_bw1 = (fn_80070B80(M2C_ERROR(/* Read from unset register $f1 */)));
    M2C_FIELD(arg0, f32 *, 0x2AC) = (*( f32 *)(void *)&__m2c_bw1);
    M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
    if (temp_f31 != lbl_80387220) {
        goto block_9;
    }
    M2C_FIELD(arg0, s8 *, 0x30E) = 2;
    goto block_12;
block_9:
    M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
    if (temp_f31 != lbl_80387244) {
        goto block_11;
    }
    M2C_FIELD(arg0, s8 *, 0x30E) = 1;
    goto block_12;
block_11:
    M2C_FIELD(arg0, s8 *, 0x30E) = 0;
block_12:
    if ((u32) lbl_80385B14 >= 4U) {
        goto block_15;
    }
    if ((s32) M2C_FIELD(((u8 *)&lbl_802A2B60 + (lbl_80385B14 * 0x48)), u8 *, 0x10) == 0x3C) {
        goto block_15;
    }
    M2C_FIELD(arg0, s8 *, 0x30E) = 0;
block_15:
    return;
}
