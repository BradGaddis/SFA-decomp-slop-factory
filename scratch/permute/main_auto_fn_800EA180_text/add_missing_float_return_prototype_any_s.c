#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802D3FE0;
extern s32 lbl_80386228;
extern u8 lbl_803862B4[];
extern u8 lbl_803862C0[];
extern const f32 lbl_803897A4;
extern const f32 lbl_803897A8;
extern f32 lbl_803897AC;
extern f32 lbl_803897B0;
extern const f32 lbl_803897B4;
extern const f32 lbl_803897B8;
extern const f32 lbl_803897BC;

u32 fn_800EA180(u32 arg0, f32 farg0, f32 farg1, f32 farg2) {
    f32 sp10;
    f32 spC;
    f32 sp8;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f22;
    f32 temp_f23;
    f32 temp_f24;
    f32 temp_f25;
    f32 temp_f26;
    f32 temp_f28;
    f32 temp_f29;
    f32 temp_f30;
    f32 temp_f31;
    s32 temp_r29;
    s32 temp_ret;
    s32 var_r3;
    u32 temp_ret_2;
    void *temp_r28;
    void *temp_r3;
    u32 b0;

    fn_800D4BA4(arg0, farg0, farg1, farg2, M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */));
    var_r3 = M2C_FIELD(arg0, s32 *, 0);
    if ((u32) (var_r3 + 0x10000) != -1U) {
        *((s32 *) &temp_f26) = lbl_803897A4;
        *((s32 *) &temp_f28) = lbl_803897A8;
        temp_f29 = lbl_803897AC;
        temp_f30 = lbl_803897B0;
        temp_f31 = lbl_803897B4;
        temp_f23 = lbl_803897B8;
        temp_r3 = lbl_803862C0 + (M2C_FIELD(M2C_FIELD(lbl_803862B4 + (M2C_FIELD(&lbl_802D3FE0, u16 *, 0x380) * 4), M2C_UNK *, 0), s16 *, 4) * 0xF0);
        temp_f24 = lbl_803897BC;
        lbl_80386228 = (s32) (M2C_FIELD(temp_r3, f32 *, 0x24) * M2C_FIELD(temp_r3, f32 *, 0));
        temp_r28 = M2C_FIELD(arg0, void **, 0x1D8);
loop_3:
        var_r3 = (s32) M2C_FIELD(temp_r28, s16 *, 0x20);
        if (var_r3 > (s32) M2C_FIELD(arg0, s32 *, 0x3F8)) {
            temp_f22 = (temp_f26 / (f32) lbl_80386228) / temp_f28;
            temp_f25 = (temp_f29 / (f32) lbl_80386228) / temp_f28;
            temp_ret = fn_801F9500();
            temp_f1 = (f32) M2C_FIELD(arg0, s32 *, 0x3F8);
            temp_r29 = (s32) ((temp_f31 * (((temp_f26 / (f32) lbl_80386228) * temp_f1) + M2C_FIELD(arg0, f32 *, 0x3FC) + (temp_f25 + (((temp_f22 - temp_f25) * (f32) temp_ret) / temp_f30)))) / temp_f26);
            /* add `extern f32 fn_8015F068(s32);` at file scope if retail shows a bare `bl` with no conversion */
            temp_ret_2 = fn_8015F068((u32) temp_r29, (u32) (u64) temp_ret, temp_f1);
            temp_f1_2 = M2C_BITWISE(f32, temp_ret_2);
            temp_f1_3 = (f32) M2C_BITWISE(f64, fn_8015EFD0((u32) temp_r29, (u32) (u64) temp_ret_2, temp_f1_2));
            sp10 = temp_f23;
            sp8 = temp_f1_3;
            spC = (f32) temp_f1_2;
            fn_800D8DF0((u32) temp_r28, (u32) M2C_FIELD(arg0, s32 *, 0x3F8), (u32) &sp8, M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */));
            M2C_FIELD(arg0, s32 *, 0x3F8) = (s32) (M2C_FIELD(arg0, s32 *, 0x3F8) + 1);
            goto loop_3;
        }
    }
    return (u32) var_r3;
}
