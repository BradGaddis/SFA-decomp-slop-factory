#include "types.h"
extern u32 sp54;
extern u32 sp50;
extern u32 sp4C;
extern u32 sp44;

M2C_UNK fn_800D1E94(u32 **, M2C_UNK, u32 *);        /* extern */
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern f32 lbl_803855A0;
extern volatile f32 lbl_80385B08;
extern const f32 lbl_8038972C;
extern const f32 lbl_8038974C;
extern const f32 lbl_80389790;
extern f32 lbl_80389794;
extern const f32 lbl_80389798;
extern s32 lbl_8038B6C8;
extern u16 lbl_8038B6CC;

extern M2C_UNK unksp32;
u32 fn_800E98B4(u32 arg0) {
    M2C_UNK sp38;
    u16 sp34;
    s32 sp30;                                       /* compiler-managed */
    u32 sp2C;
    u32 *sp28;
    M2C_UNK sp20;
    u32 sp1C;
    u32 *sp18;
    u32 sp14;
    u32 *sp10;
    u32 spC;
    u32 *sp8;
    f32 temp_f1;
    f32 temp_f2;
    s32 var_r30;
    u32 temp_r31;
    u32 temp_ret;
    u32 var_r3;
    u8 var_r4;

    *((s32 *) &var_r3) = arg0;
    temp_r31 = var_r3;
    M2C_FIELD(var_r3, f32 *, 0xC0) = (f32) (M2C_FIELD(var_r3, f32 *, 0xC0) + lbl_80385B08);
    if (!(M2C_FIELD(var_r3, f32 *, 0xC0) < lbl_803855A0)) {
        M2C_FIELD(temp_r31, f32 *, 0xDC) = (f32) M2C_FIELD(temp_r31, f32 *, 0x80);
        var_r30 = 0;
        M2C_FIELD(temp_r31, f32 *, 0xE0) = (f32) M2C_FIELD(temp_r31, f32 *, 0x84);
        M2C_FIELD(temp_r31, f32 *, 0xE4) = (f32) M2C_FIELD(temp_r31, f32 *, 0x88);
        M2C_FIELD(temp_r31, f32 *, 0xC4) = (f32) ((lbl_80389790 * lbl_80385B08) + M2C_FIELD(temp_r31, f32 *, 0xC4));
        temp_f2 = M2C_FIELD(temp_r31, f32 *, 0xC4);
        M2C_FIELD(temp_r31, f32 *, 0x84) = (f32) -((temp_f2 * lbl_80385B08) - M2C_FIELD(temp_r31, f32 *, 0x84));
        M2C_FIELD(temp_r31, f32 *, 0x70) = (f32) M2C_FIELD(temp_r31, f32 *, 0x80);
        M2C_FIELD(temp_r31, f32 *, 0x74) = (f32) M2C_FIELD(temp_r31, f32 *, 0x84);
        M2C_FIELD(temp_r31, f32 *, 0x78) = (f32) M2C_FIELD(temp_r31, f32 *, 0x88);
        M2C_FIELD(temp_r31, f32 *, 0xE8) = (f32) M2C_FIELD(temp_r31, f32 *, 0x80);
        M2C_FIELD(temp_r31, f32 *, 0xEC) = (f32) M2C_FIELD(temp_r31, f32 *, 0x84);
        M2C_FIELD(temp_r31, f32 *, 0xF0) = (f32) M2C_FIELD(temp_r31, f32 *, 0x88);
        temp_ret = fn_80025774(temp_r31 + 0xD8, (u32) &sp38, lbl_80385B08, temp_f2);
        var_r3 = temp_ret;
        if ((s32) var_r3 != 0) {
            var_r30 = 1;
            M2C_FIELD(temp_r31, f32 *, 0x84) = sp44;
            M2C_FIELD(temp_r31, f32 *, 0x74) = sp44;
            M2C_FIELD(temp_r31, u32 *, 0x104) = 0x17CU;
            M2C_FIELD(temp_r31, f32 *, 0xCC) = sp4C;
            M2C_FIELD(temp_r31, f32 *, 0xD0) = sp50;
            M2C_FIELD(temp_r31, f32 *, 0xD4) = sp54;
        } else {
            temp_f1 = M2C_FIELD(temp_r31, f32 *, 0xC8);
            if (M2C_FIELD(temp_r31, f32 *, 0x84) < temp_f1) {
                M2C_FIELD(temp_r31, f32 *, 0x84) = temp_f1;
                var_r30 = 1;
                M2C_FIELD(temp_r31, f32 *, 0x74) = temp_f1;
            }
        }
        if (var_r30) {
            sp30 = lbl_8038B6C8;
            sp34 = lbl_8038B6CC;
            fn_801FFC80(lbl_8038B6C8, (s32) (u32) (u64) temp_ret, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */));
            sp30 = (s16) ((lbl_8038974C * (f32) M2C_ERROR(/* Read from unset register $f1 */)) / lbl_80389794);
            unksp32 = fn_8015F1BC(M2C_FIELD(temp_r31, f32 *, 0xCC), M2C_FIELD(temp_r31, f32 *, 0xD4), M2C_ERROR(/* Read from unset register $f3 */));
            sp28 = NULL;
            sp2C = -1U;
            fn_800D335C((u32) &sp20, (u32) &sp28, 0U, M2C_FIELD(temp_r31, u32 *, 0x104), temp_r31 + 0x80, (u32) &sp30, 4U, 1U, lbl_8038972C);
            var_r4 = 0;
            if ((sp28 != NULL) && ((u32) *sp28 == sp2C)) {
                var_r4 = 1;
            }
            if (var_r4 != 0) {
                sp18 = sp28;
                sp1C = sp2C;
                fn_800D22B4(lbl_8038972C, lbl_80389798);
                sp10 = sp28;
                sp14 = sp2C;
                fn_800D1E94(&sp10, 1, sp28);
                sp8 = sp28;
                spC = sp2C;
                fn_800D1700(&sp8, 1, -1);
            }
            /* add `extern f32 fn_8003CFD0(s32);` at file scope if retail shows a bare `bl` with no conversion */
            var_r3 = fn_8003CFD0((u32) &lbl_802B2900, temp_r31);
        }
    }
}
