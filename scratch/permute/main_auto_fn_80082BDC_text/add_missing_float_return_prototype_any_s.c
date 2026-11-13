#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_8022C1E0;
__declspec(section ".data") extern M2C_UNK lbl_802C031C;
extern const f32 lbl_803882D0;
extern const f32 lbl_8038833C;
extern const f32 lbl_8038834C;
extern const f32 lbl_80388350;

u32 fn_80082BDC(u32 arg0) {
    s32 temp_r30_2;
    s32 temp_r30_3;
    u32 temp_r31;
    s32 temp_r4;
    u8 temp_r0_3;
    u32 temp_r30;
    s32 temp_r31_2;
    u32 temp_r31_3;
    u32 var_r3;
    u8 temp_r0;
    u8 temp_r0_2;
    u8 temp_r29;
    u32 b0;

    var_r3 = arg0;
    M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
    if (M2C_FIELD(M2C_FIELD(var_r3, void **, 0x32C), f32 *, 0x10) != lbl_803882D0) {
    return var_r3;
    }
    if (!(M2C_FIELD(&lbl_802C031C, f32 *, 4) > lbl_8038834C)) {
        goto block_6;
    }
    M2C_FIELD(var_r3, u8 *, 0x1FE) = 8U;
    temp_r30 = var_r3 + 0x330;
    temp_r0 = M2C_FIELD(var_r3, u8 *, 0x1FE);
    var_r3 = (u32) M2C_FIELD(var_r3, void **, 0x32C);
    temp_r31_2 = M2C_FIELD(((u8 *)&lbl_8022C1E0 + ((s8) temp_r0 * 0xC)), s16 *, 8);
    if (temp_r31_2 == 1) {
        goto block_15;
    }
    if ((s16) M2C_FIELD(var_r3, s16 *, 6) == 4) {
        goto block_15;
    }
    var_r3 = fn_80094B80(var_r3, 4U, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), __fres(lbl_8038833C));
    if (temp_r31_2 != 0) {
        goto block_15;
    }
    return fn_80094B80(temp_r30, 4U, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), __fres(lbl_8038833C));
block_6:
    if (!(M2C_FIELD(&lbl_802C031C, f32 *, 4) < lbl_80388350)) {
        goto block_11;
    }
    M2C_FIELD(var_r3, u8 *, 0x1FE) = 8U;
    temp_r31 = var_r3 + 0x330;
    temp_r0_2 = M2C_FIELD(var_r3, u8 *, 0x1FE);
    var_r3 = (u32) M2C_FIELD(var_r3, void **, 0x32C);
    temp_r30_2 = M2C_FIELD(((u8 *)&lbl_8022C1E0 + ((s8) temp_r0_2 * 0xC)), s16 *, 8);
    if (temp_r30_2 == 1) {
        goto block_15;
    }
    if ((s16) M2C_FIELD(var_r3, s16 *, 6) == 3) {
        goto block_15;
    }
    var_r3 = fn_80094B80(var_r3, 3U, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), __fres(lbl_8038833C));
    if (temp_r30_2 != 0) {
        goto block_15;
    }
    return fn_80094B80(temp_r31, 3U, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), __fres(lbl_8038833C));
block_11:
    M2C_FIELD(var_r3, u8 *, 0x1FE) = 7U;
    temp_r31_3 = var_r3 + 0x330;
    temp_r29 = M2C_FIELD(var_r3, u8 *, 0x200);
    temp_r0_3 = (s8) M2C_FIELD(var_r3, u8 *, 0x1FE);
    var_r3 = (u32) M2C_FIELD(var_r3, void **, 0x32C);
    temp_r30_3 = M2C_FIELD(((u8 *)&lbl_8022C1E0 + (temp_r0_3 * 0xC)), s16 *, 8);
    if (temp_r30_3 == 1) {
        goto block_15;
    }
    temp_r4 = (s8) temp_r29 + 0x21;
    if ((s16) M2C_FIELD(var_r3, s16 *, 6) == temp_r4) {
        goto block_15;
    }
    var_r3 = fn_80094B80(var_r3, (u32) temp_r4, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), __fres(lbl_8038833C));
    if (temp_r30_3 != 0) {
        goto block_15;
    }
    /* add `extern f32 fn_80094B80(s32);` at file scope if retail shows a bare `bl` with no conversion */
    var_r3 = fn_80094B80(temp_r31_3, (s8) temp_r29 + 0x21, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), __fres(lbl_8038833C));
block_15:
        goto block_15;
}
