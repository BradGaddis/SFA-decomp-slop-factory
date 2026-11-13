#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_8029B2F0;
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
extern const f32 lbl_803887B0;
extern const f32 lbl_803887B4;
extern const f32 lbl_803887B8;
extern const f32 lbl_803887BC;
extern f32 lbl_803887C0;
extern const f32 lbl_803887C4;
extern const f32 lbl_803887C8;
extern const f32 lbl_803887CC;
extern const f32 lbl_803887D0;
extern volatile f32 lbl_803887D4;
extern f32 lbl_803887D8;

u32 fn_800985AC(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4) {
    f32 sp2C;
    f32 sp28;
    f32 sp24;
    f32 sp20;
    f32 sp1C;
    f32 temp_f31;
    s16 sp14;
    s16 sp12;
    s16 sp10;
    f32 spC;
    s32 sp8;
    f32 sp18;
    f32 temp_f3;
    s32 temp_ret;
    u32 phi_r3;

    phi_r3 = (u32) &lbl_802A2B60;
    if ((u16) M2C_FIELD(&lbl_802A2B60, u16 *, 0x148) == 0) {
        fn_80106DBC(&sp8, &spC);
        temp_f3 = M2C_FIELD(arg0, f32 *, 0x40);
        temp_f31 = (f32) sp8 + spC;
        phi_r3 = (u32) sp8;
        if ((temp_f31 > temp_f3) && (temp_f31 > M2C_FIELD(arg0, f32 *, 0x44)) && (temp_f31 < lbl_803887B0)) {
            M2C_FIELD(arg0, f32 *, 0x44) = (f32) ((lbl_803887B4 * (lbl_803887B8 - temp_f31)) + temp_f31);
            sp24 = lbl_803887BC;
            *((s32 *) &sp28) = lbl_803887C0;
            sp2C = lbl_803887C4 + M2C_FIELD(&lbl_8029B2F0, f32 *, 8);
            sp18 = lbl_803887C8 * (f32) (fn_80015AFC(4) - 0x80) * lbl_803887CC;
            sp1C = lbl_803887C8 * (f32) (fn_80015AFC(4) - 0x80) * lbl_803887CC;
            sp20 = (lbl_803887D0 * (f32) fn_80015AFC(4) * lbl_803887D4) + lbl_803887D0;
            sp10 = (fn_80015AFC(4) - 0x80) * 0x10;
            sp12 = fn_80015AFC(4) << 8;
            sp14 = (fn_80015AFC(4) - 0x80) * 0x10;
            /* add `extern f32 fn_80015AFC(s32);` at file scope if retail shows a bare `bl` with no conversion */
            temp_ret = fn_80015AFC(4);
            phi_r3 = fn_80099F6C(arg0, (u32) &sp24, (u32) &sp10, (u32) &sp18, (temp_ret & 1) + 1, (*( f32 *)(void *)&(temp_ret)), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */));
        } else if (temp_f31 < temp_f3) {
            M2C_FIELD(arg0, f32 *, 0x44) = (f32) lbl_803887D8;
        }
        M2C_FIELD(arg0, f32 *, 0x40) = temp_f31;
    }
    return phi_r3;
}
