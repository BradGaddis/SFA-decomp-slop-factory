#include "types.h"

u64 fn_80011CCC(s32, s32);                          /* extern */
__declspec(section ".data") extern M2C_UNK lbl_80234558;
extern f32 lbl_80385B00;
extern f32 lbl_80388780;
extern const f32 lbl_80388788;
extern f32 lbl_8038878C;

u32 fn_80098028(u32 arg0) {
    M2C_UNK sp14;
    f32 sp10;
    f32 spC;
    f32 sp8;
    f32 temp_f1;
    f32 temp_f2;
    f32 temp_f6;
    s16 temp_r0;
    u32 temp_r3;
    u32 temp_r4;
    u8 *temp_r31;
    void *temp_r4_2;
    void *temp_r3_2;

    temp_r31 = (u8 *)&lbl_80234558 + (M2C_FIELD(arg0, s16 *, 0xE0) * 0x54);
    temp_r3 = fn_8001DBB8(0U);
    if (temp_r3 != 0) {
        sp8 = M2C_FIELD(temp_r3, f32 *, 0x13C) - M2C_FIELD(arg0, f32 *, 0x15C);
        spC = M2C_FIELD(temp_r3, f32 *, 0x140) - M2C_FIELD(arg0, f32 *, 0x160);
        sp10 = M2C_FIELD(temp_r3, f32 *, 0x144) - M2C_FIELD(arg0, f32 *, 0x164);
        fn_80013160(&sp8, &sp8, arg0 + 0x138);
        if (((s16) M2C_FIELD(arg0, s16 *, 0xE4) == 0) && !(M2C_FIELD(temp_r31, s16 *, 0x4C) & 2)) {
            if ((fabs(sp8) < M2C_FIELD(temp_r31, f32 *, 0x34)) && (fabs(spC) < M2C_FIELD(temp_r31, f32 *, 0x38)) && (fabs(sp10) < M2C_FIELD(temp_r31, f32 *, 0x3C))) {
                M2C_FIELD(arg0, s16 *, 0xE4) = 1;
            }
        } else if (!(M2C_FIELD(temp_r31, s16 *, 0x4C) & 1) && ((fabs(sp8) > M2C_FIELD(temp_r31, f32 *, 0x40)) || (fabs(spC) > M2C_FIELD(temp_r31, f32 *, 0x44)) || (fabs(sp10) > M2C_FIELD(temp_r31, f32 *, 0x48)))) {
            M2C_FIELD(arg0, s16 *, 0xE4) = 0;
        }
    }
    temp_f6 = M2C_FIELD(arg0, f32 *, 0xEC);
    temp_r3_2 = temp_r31 + (M2C_FIELD(arg0, s16 *, 0xE4) * 0xC);
    temp_f2 = M2C_FIELD(temp_r3_2, f32 *, 4) - temp_f6;
    *((s32 *) &sp8) = temp_f2;
    spC = M2C_FIELD(temp_r3_2, f32 *, 8) - M2C_FIELD(arg0, f32 *, 0xF0);
    sp10 = M2C_FIELD(temp_r3_2, f32 *, 0xC) - M2C_FIELD(arg0, f32 *, 0xF4);
    M2C_FIELD(arg0, f32 *, 0xEC) = (f32) ((temp_f2 * (lbl_80388788 * lbl_80385B00)) + temp_f6);
    M2C_FIELD(arg0, f32 *, 0xF0) = (f32) ((spC * (lbl_80388788 * lbl_80385B00)) + M2C_FIELD(arg0, f32 *, 0xF0));
    M2C_FIELD(arg0, f32 *, 0xF4) = (f32) ((sp10 * (lbl_80388788 * lbl_80385B00)) + M2C_FIELD(arg0, f32 *, 0xF4));
    temp_r0 = M2C_FIELD(arg0, s16 *, 0xF8);
    temp_r4_2 = temp_r31 + (M2C_FIELD(arg0, s16 *, 0xE4) * 0xC);
    M2C_FIELD(arg0, s16 *, 0xF8) = (s16) (((M2C_FIELD(temp_r4_2, f32 *, 0x1C) - (f32) temp_r0) * (lbl_80388788 * lbl_80385B00)) + (f32) temp_r0);
    M2C_FIELD(arg0, s16 *, 0xFA) = (s16) (((M2C_FIELD(temp_r4_2, f32 *, 0x20) - (f32) M2C_FIELD(arg0, s16 *, 0xFA)) * (lbl_80388788 * lbl_80385B00)) + (f32) M2C_FIELD(arg0, s16 *, 0xFA));
    M2C_FIELD(arg0, s16 *, 0xFC) = (s16) (((M2C_FIELD(temp_r4_2, f32 *, 0x24) - (f32) M2C_FIELD(arg0, s16 *, 0xFC)) * (lbl_80388788 * lbl_80385B00)) + (f32) M2C_FIELD(arg0, s16 *, 0xFC));
    fn_800139B8((s32) &sp14, arg0 + 0xF8, 4, arg0 + 0xEC);
    fn_800134B4(M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    temp_r4 = (u32) fn_80011CCC(arg0 + 0x40, arg0 + 0x108);
    if (M2C_FIELD(temp_r31, s16 *, 0x4C) & 4) {
        temp_f1 = M2C_FIELD(arg0, f32 *, 0x100);
        M2C_FIELD(arg0, f32 *, 0x100) = (f32) ((lbl_80385B00 * (lbl_8038878C * ((lbl_80388780 - (f32) M2C_FIELD(arg0, s16 *, 0xE4)) - temp_f1))) + temp_f1);
        if ((s16) M2C_FIELD(arg0, s16 *, 0xE4) == 0) {
            return fn_800679D4((u32) M2C_FIELD(arg0, s16 *, 0xE2), temp_r4, M2C_ERROR(/* Read from unset register $r5 */));
        }
        return fn_80067A14((u32) M2C_FIELD(arg0, s16 *, 0xE2), temp_r4, M2C_ERROR(/* Read from unset register $r5 */));
    }
    M2C_FIELD(arg0, f32 *, 0x100) = (f32) lbl_80388780;
    return fn_800679D4((u32) M2C_FIELD(arg0, s16 *, 0xE2), temp_r4, M2C_ERROR(/* Read from unset register $r5 */));
}
