#include "types.h"

M2C_UNK memset(u32 *, M2C_UNK, M2C_UNK);            /* extern */
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802A3050;
extern const f32 lbl_803870B8;
extern const f64 lbl_803870C0;
extern const f32 lbl_803870C8;
extern f32 lbl_803870E8;

u32 fn_80026CA0(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4) {
    s8 sp32;
    f32 sp10;
    s32 sp2C;
    s8 sp28;
    f32 sp18;
    f32 sp14;
    s16 sp30;
    f32 spC;
    u32 sp8;
    s32 temp_r31;

    memset(&sp8, 0, 0x2C);
    temp_r31 = arg3 * 0x28;
    *((s32 *) &sp8) = arg0;
    sp2C = 0xF70;
    sp28 = 1;
    spC = M2C_FIELD(arg1, f32 *, 0);
    sp10 = M2C_FIELD(arg1, f32 *, 4);
    sp14 = M2C_FIELD(arg1, f32 *, 8);
    sp18 = (f32) M2C_FIELD(((u8 *)&lbl_802A3050 + temp_r31), s16 *, 6);
    sp30 = (s16) arg3;
    sp32 = 5;
    if (fn_80025494((u32) &sp8, (f32) lbl_803870C0) > 0) {
        fn_8009145C(0x82U, arg1, 0U, 0U, M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */), lbl_803870C8, lbl_803870B8);
        fn_800CDEF4(0U, arg3, 0x1EU, arg1, 0U, 1U, lbl_803870C8, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */));
        return M2C_BITWISE(u32, ((f32) M2C_FIELD(((u8 *)&lbl_802A3050 + temp_r31), s16 *, 0x20) / lbl_803870E8));
    }
    return M2C_BITWISE(u32, M2C_BITWISE(f32, fn_80026E94(M2C_FIELD(&lbl_802A2B60, u32 *, 0x190), arg0, arg1, arg2, arg3, arg4)));
}
