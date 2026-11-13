#include "types.h"

M2C_UNK fn_80014854(s32);                           /* extern */
extern f32 lbl_80385AF8;
extern f32 lbl_80385B00;
extern const f32 lbl_80388204;
extern f32 lbl_80388208;
extern const f32 lbl_8038820C;
extern f32 lbl_80388210;
extern const f32 lbl_80388214;
extern f32 lbl_80388218;

u32 fn_8007A8F8(u32 arg0, f32 farg0, f32 farg1) {
    M2C_UNK sp10;
    s16 spC;
    s16 spA;
    s16 sp8;
    f32 temp_f0;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f3;
    f32 temp_f4;
    s16 temp_r0;
    s16 temp_r0_2;
    s16 temp_r0_3;
    s16 temp_r0_4;
    s16 temp_r3;
    s16 temp_r5;
    s32 temp_r0_5;

    temp_f4 = M2C_FIELD(arg0, f32 *, 0x148);
    temp_f3 = M2C_FIELD(arg0, f32 *, 0x150);
    temp_f1 = (temp_f4 * temp_f4) + (temp_f3 * temp_f3);
    M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
    if (temp_f1 == (lbl_8038820C * lbl_80385B00 * lbl_80385B00)) {
        temp_f0 = (f32) __frsqrte(temp_f1);
        /* add `extern f32 fn_8015F1BC(s32);` at file scope if retail shows a bare `bl` with no conversion */
        temp_r3 = fn_8015F1BC(temp_f4 * temp_f0, temp_f3 * temp_f0, temp_f3) - M2C_FIELD(arg0, s16 *, 0x156);
        temp_r5 = (s16) -((((lbl_80388208 * (f32) M2C_FIELD(arg0, s16 *, 0x15C)) / lbl_80388210) * lbl_80385AF8) - (f32) (s16) (temp_r3 - (temp_r3 >> 2)));
        if ((temp_r5 >= -0x1800) && (temp_r5 <= 0x1800)) {
            M2C_FIELD(arg0, s16 *, 0x1F4) = (s16) ((lbl_80388214 * (f32) (s16) (temp_r5 - M2C_FIELD(arg0, s16 *, 0x1F2)) * lbl_80385B00) + (f32) M2C_FIELD(arg0, s16 *, 0x1F4));
            temp_r0 = M2C_FIELD(arg0, s16 *, 0x1F4);
            M2C_FIELD(arg0, s16 *, 0x1F4) = (s16) -((lbl_80388218 * (f32) lbl_80385B00 * temp_r0) - (f32) temp_r0);
        } else {
            M2C_FIELD(arg0, s16 *, 0x1F4) = (s16) ((lbl_80388204 * (f32) -M2C_FIELD(arg0, s16 *, 0x1F2) * lbl_80385B00) + (f32) M2C_FIELD(arg0, s16 *, 0x1F4));
            temp_r0_2 = M2C_FIELD(arg0, s16 *, 0x1F4);
            M2C_FIELD(arg0, s16 *, 0x1F4) = (s16) -((lbl_80388218 * (f32) temp_r0_2 * lbl_80385B00) - (f32) temp_r0_2);
        }
    } else {
        M2C_FIELD(arg0, s16 *, 0x1F4) = (s16) ((lbl_80388204 * (f32) -M2C_FIELD(arg0, s16 *, 0x1F2) * lbl_80385B00) + (f32) M2C_FIELD(arg0, s16 *, 0x1F4));
        temp_r0_3 = M2C_FIELD(arg0, s16 *, 0x1F4);
        M2C_FIELD(arg0, s16 *, 0x1F4) = (s16) -((lbl_80388218 * (f32) temp_r0_3 * lbl_80385B00) - (f32) temp_r0_3);
    }
    M2C_FIELD(arg0, s16 *, 0x1F2) = (s16) (M2C_FIELD(arg0, s16 *, 0x1F2) + M2C_FIELD(arg0, s16 *, 0x1F4));
    temp_r0_4 = M2C_FIELD(arg0, s16 *, 0x1F2);
    if (temp_r0_4 > 0x1800) {
        M2C_FIELD(arg0, s16 *, 0x1F2) = 0x1800;
    } else if (temp_r0_4 < -0x1800) {
        M2C_FIELD(arg0, s16 *, 0x1F2) = -0x1800;
    }
    sp8 = 0;
    spA = M2C_FIELD(arg0, s16 *, 0x1F2);
    spC = 0;
    fn_800139B8((s32) &sp10, (s32) &sp8, 4, 0);
    temp_f1_2 = M2C_BITWISE(f32, fn_800134B4(M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)));
    if ((arg0 + 0x32C) != 0) {
        fn_800134B4(temp_f1_2, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
        fn_80014854(M2C_FIELD(arg0, s32 *, 0x32C) + 0xDC8);
    }
    sp8 = (s16) ((s16) M2C_FIELD(arg0, s16 *, 0x1E6) >> 1);
    temp_r0_5 = (s16) M2C_FIELD(arg0, s16 *, 0x1E8) >> 1;
    spA = (s16) temp_r0_5;
    spC = (s16) ((s16) M2C_FIELD(arg0, s16 *, 0x1EA) >> 1);
    spA = (s16) temp_r0_5 - ((s16) M2C_FIELD(arg0, s16 *, 0x1F2) >> 1);
    fn_800139B8((s32) &sp10, (s32) &sp8, 4, 0);
    return fn_800134B4(M2C_BITWISE(f32, fn_800134B4(M2C_BITWISE(f32, fn_800134B4(M2C_BITWISE(f32, fn_80014340(M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */))), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */))), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */))), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
}
