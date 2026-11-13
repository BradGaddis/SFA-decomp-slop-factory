#include "types.h"

__declspec(section ".data") extern const f32 lbl_18_rodata_74;
__declspec(section ".data") extern f32 lbl_18_rodata_7C;
__declspec(section ".data") extern f32 lbl_18_rodata_E0;
extern void *lbl_80385B10;

void fn_18_541C(u8 *arg0, f32 farg1, f32 farg2, f32 farg3) {
    f32 sp10;
    f32 spC;
    f32 sp8;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f2;
    f32 var_f0;

    __typeof__(fn_8015ECE4(temp_f1, farg1, farg2, farg3)) __m2c_bw1;
    if (!(M2C_FIELD(arg0, f32 *, 0x114) > lbl_18_rodata_74)) {
        goto block_11;
    }
    sp8 = M2C_FIELD(lbl_80385B10, f32 *, 0x100) - M2C_FIELD(arg0, f32 *, 0x70);
    spC = M2C_FIELD(lbl_80385B10, f32 *, 0x104) - M2C_FIELD(arg0, f32 *, 0x74);
    temp_f1 = M2C_FIELD(lbl_80385B10, f32 *, 0x108);
    sp10 = temp_f1 - M2C_FIELD(arg0, f32 *, 0x78);
    __m2c_bw1 = (fn_8015ECE4(temp_f1, farg1, farg2, farg3));
    temp_f1_2 = (*( f32 *)(void *)&__m2c_bw1);
    temp_f2 = M2C_FIELD(arg0, f32 *, 0x114);
    *((s32 *) &var_f0) = lbl_18_rodata_7C;
    if (!(temp_f2 > var_f0)) {
        goto block_3;
    }
    goto block_4;
block_3:
    var_f0 = temp_f2;
block_4:
    M2C_FIELD(arg0, f32 *, 0x114) = var_f0;
    /* add `extern f32 fn_8003C180(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_f1_3 = fn_8003C180(0, (s32) &lbl_18_rodata_E0, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */));
    if (!(lbl_18_rodata_74 > temp_f1_3)) {
        goto block_6;
    }
    goto block_7;
block_6:
block_7:
    if (!(M2C_FIELD(lbl_80385B10, f32 *, 0x80) > (lbl_18_rodata_E0 + temp_f1_3))) {
        goto block_9;
    }
    goto block_10;
block_9:
block_10:
    fn_80162610(1);
    fn_8016255C(0, M2C_ERROR(/* Read from unset register $r4 */), M2C_ERROR(/* Read from unset register $r5 */));
    fn_801625C0((s32) &lbl_18_rodata_7C, M2C_ERROR(/* Read from unset register $r4 */), M2C_ERROR(/* Read from unset register $r5 */));
    fn_8015D214((s32) (arg0 + 0x40));
    fn_801621B0(M2C_FIELD(arg0, s32 *, 0xA8), M2C_ERROR(/* Read from unset register $r4 */));
    fn_8008ABB4();
    fn_80162610(0);
    return;
block_11:
    fn_8001FD28(arg0);
    fn_8015D214((s32) (arg0 + 0x40));
    fn_801621B0(M2C_FIELD(arg0, s32 *, 0xA8), M2C_ERROR(/* Read from unset register $r4 */));
    fn_8001FCF0(arg0);
    return;
}
