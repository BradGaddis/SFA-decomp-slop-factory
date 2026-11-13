#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802A2D20;
extern const f32 lbl_80387A9C;
extern const f32 lbl_80387AD0;
extern f32 lbl_80387AD4;
extern volatile $f32 $lbl_80387AD8;
extern const f32 lbl_80387ADC;
extern const f32 lbl_80387AE0;

u32 fn_8005872C(f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4) {
    f32 temp_f1;
    s32 temp_r4;
    s32 var_r9;
    void *__restrict temp_r10;

    var_r9 = 0x57E3F;
    temp_r10 = M2C_FIELD(M2C_ERROR(/* Read from unset register $r3 */), void **, 0x10);
    temp_r4 = (s32) M2C_FIELD(&lbl_802A2D20, f32 *, 0x1C);
    if ((s32) (temp_r4 & ~(temp_r4 >> 0x1F)) <= 0x57E3F) {
        goto block_2;
    }
    goto block_3;
block_2:
    var_r9 = temp_r4 & ~(temp_r4 >> 0x1F);
block_3:
    M2C_FIELD(M2C_ERROR(/* Read from unset register $r3 */), f32 *, 0x50) = (f32) (lbl_80387AD0 * (f32) ((var_r9 / 36000) % 10));
    M2C_FIELD(M2C_ERROR(/* Read from unset register $r3 */), f32 *, 0xA0) = (f32) (lbl_80387AD0 * (f32) ((var_r9 / 3600) % 10));
    M2C_FIELD(M2C_ERROR(/* Read from unset register $r3 */), f32 *, 0xF0) = (f32) (lbl_80387AD0 * (f32) ((var_r9 / 600) % 6));
    M2C_FIELD(M2C_ERROR(/* Read from unset register $r3 */), f32 *, 0x140) = (f32) (lbl_80387AD0 * (f32) ((var_r9 / 60) % 10));
    M2C_FIELD(M2C_ERROR(/* Read from unset register $r3 */), f32 *, 0x190) = (f32) (lbl_80387AD0 * (f32) ((var_r9 / 10) % 6));
    M2C_FIELD(M2C_ERROR(/* Read from unset register $r3 */), f32 *, 0x1E0) = (f32) (lbl_80387AD0 * (f32) (var_r9 % 10));
    M2C_FIELD(M2C_ERROR(/* Read from unset register $r3 */), f32 *, 0x40) = (f32) ((lbl_80387A9C + (M2C_FIELD(temp_r10, f32 *, 0x48) + lbl_80387A9C)) - lbl_80387AD4);
    M2C_FIELD(M2C_ERROR(/* Read from unset register $r3 */), f32 *, 0x44) = (f32) (lbl_80387AD8 + M2C_FIELD(temp_r10, f32 *, 0x4C));
    M2C_FIELD(M2C_ERROR(/* Read from unset register $r3 */), f32 *, 0x90) = (f32) ((lbl_80387A9C + (M2C_FIELD(temp_r10, f32 *, 0x48) + lbl_80387AD0)) - lbl_80387AD4);
    M2C_FIELD(M2C_ERROR(/* Read from unset register $r3 */), f32 *, 0x94) = (f32) (lbl_80387AD8 + M2C_FIELD(temp_r10, f32 *, 0x4C));
    M2C_FIELD(M2C_ERROR(/* Read from unset register $r3 */), f32 *, 0xE0) = (f32) ((lbl_80387ADC + (M2C_FIELD(temp_r10, f32 *, 0x48) + lbl_80387A9C)) - lbl_80387AD4);
    M2C_FIELD(M2C_ERROR(/* Read from unset register $r3 */), f32 *, 0xE4) = (f32) (lbl_80387AD8 + M2C_FIELD(temp_r10, f32 *, 0x4C));
    M2C_FIELD(M2C_ERROR(/* Read from unset register $r3 */), f32 *, 0x130) = (f32) ((lbl_80387ADC + (M2C_FIELD(temp_r10, f32 *, 0x48) + lbl_80387AD0)) - lbl_80387AD4);
    M2C_FIELD(M2C_ERROR(/* Read from unset register $r3 */), f32 *, 0x134) = (f32) (lbl_80387AD8 + M2C_FIELD(temp_r10, f32 *, 0x4C));
    M2C_FIELD(M2C_ERROR(/* Read from unset register $r3 */), f32 *, 0x180) = (f32) ((lbl_80387AE0 + (M2C_FIELD(temp_r10, f32 *, 0x48) + lbl_80387A9C)) - lbl_80387AD4);
    M2C_FIELD(M2C_ERROR(/* Read from unset register $r3 */), f32 *, 0x184) = (f32) (lbl_80387AD8 + M2C_FIELD(temp_r10, f32 *, 0x4C));
    M2C_FIELD(M2C_ERROR(/* Read from unset register $r3 */), f32 *, 0x1D0) = (f32) ((lbl_80387AE0 + (M2C_FIELD(temp_r10, f32 *, 0x48) + lbl_80387AD0)) - lbl_80387AD4);
    temp_f1 = M2C_FIELD(temp_r10, f32 *, 0x4C);
    M2C_FIELD(M2C_ERROR(/* Read from unset register $r3 */), f32 *, 0x1D4) = (f32) (lbl_80387AD8 + temp_f1);
    return M2C_BITWISE(u32, temp_f1);
}
