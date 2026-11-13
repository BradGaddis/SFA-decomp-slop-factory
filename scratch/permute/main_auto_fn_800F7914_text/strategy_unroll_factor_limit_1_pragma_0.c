#pragma ppc_unroll_factor_limit 1
#include "types.h"

M2C_UNK fn_800159AC(s32, s32);                      /* extern */
__declspec(section ".data") extern M2C_UNK lbl_8025B8A0;
__declspec(section ".data") extern M2C_UNK lbl_8025B90C;
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
extern M2C_UNK lbl_80385708;
extern s32 lbl_80385AF4;
extern f32 lbl_80385AF8;
extern f32 lbl_803862D0;
extern f32 lbl_803862D4;
extern const f32 lbl_80389BA8;
extern const f32 lbl_80389BAC;
extern const f32 lbl_80389BB0;
extern const f32 lbl_80389BB4;
extern volatile f32 lbl_80389BB8;
extern const f32 lbl_80389BBC;
extern const f32 lbl_80389BC0;
extern f32 lbl_80389BC4;

u32 fn_800F7914(u32 arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5) {
    f32 sp50;
    f32 sp4C;
    f32 sp48;
    f32 sp44;
    f32 sp40;
    f32 sp3C;
    f32 sp38;
    f32 sp34;
    f32 sp30;
    s32 sp20;
    s32 sp18;
    s32 sp14;
    s32 sp10;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f0_4;
    f32 temp_f0_5;
    f32 temp_f0_6;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f30;
    f32 temp_f31;
    f32 temp_f4;
    f32 temp_f4_2;
    f32 temp_f4_3;
    f32 temp_f4_4;
    f32 temp_f5;
    f32 temp_f5_2;
    f32 temp_f5_3;
    f32 temp_f6;
    f32 var_f1;
    f32 var_f1_2;
    f64 temp_f1_5;
    s16 temp_r3;
    s32 temp_r4;
    s32 var_r28;
    s32 var_r28_2;
    s32 var_r29;
    s32 var_r30;
    s32 var_r31;
    s32 var_r4;
    u8 temp_r0;
    void *temp_r28;
    void *temp_r29;
    void *temp_r30;
    u8 *temp_r31;
    u8 *temp_r4_2;
    u8 *temp_r5;
    void *var_r31_2;
    void *var_r5;

    u32 saved_reg_f31;
    u32 saved_reg_f30;
    u32 sp24;
    u32 sp28;
    u32 saved_reg_lr;
    M2C_FIELD(M2C_ERROR(/* Read from unset register $r12 */), s32 *, 4) = (s32) saved_reg_lr;
    M2C_FIELD(M2C_ERROR(/* Read from unset register $r12 */), f64 *, -0x10) = (f64) saved_reg_f31;
    M2C_FIELD(M2C_ERROR(/* Read from unset register $r12 */), f64 *, -0x20) = (f64) saved_reg_f30;
    M2C_FIELD(arg0, s32 *, 0x20C) = (s32) M2C_FIELD(M2C_FIELD(arg0, void **, 0x120), s32 *, 0xC);
    lbl_803862D4 = M2C_FIELD(M2C_FIELD(arg0, void **, 0x120), f32 *, 0x38);
    M2C_FIELD(arg0, s32 *, 0x1F0) = 1;
    M2C_FIELD(arg0, s32 *, 0x1EC) = 0;
    M2C_FIELD(arg0, f32 *, 0x1E8) = (f32) lbl_80389BAC;
    M2C_FIELD(arg0, u8 *, 0x1A0) = (u8) M2C_FIELD(M2C_FIELD(arg0, void **, 0x120), u8 *, 0x14);
    M2C_FIELD(arg0, u8 *, 0x1A1) = (u8) M2C_FIELD(M2C_FIELD(arg0, void **, 0x120), u8 *, 0x15);
    M2C_FIELD(arg0, s16 *, 0x2A2) = 1;
    M2C_FIELD(arg0, s16 *, 0x2A4) = 0;
    M2C_FIELD(arg0, u8 *, 0x1A2) = (u8) M2C_FIELD(M2C_FIELD(arg0, void **, 0x120), u8 *, 0x16);
    M2C_FIELD(arg0, f32 *, 0x1A4) = (f32) M2C_FIELD(M2C_FIELD(arg0, void **, 0x120), f32 *, 0x24);
    M2C_FIELD(arg0, f32 *, 0x1A8) = (f32) M2C_FIELD(M2C_FIELD(arg0, void **, 0x120), f32 *, 0x28);
    M2C_FIELD(arg0, f32 *, 0x1AC) = (f32) M2C_FIELD(M2C_FIELD(arg0, void **, 0x120), f32 *, 0x2C);
    M2C_FIELD(arg0, s32 *, 0x1B0) = (s32) M2C_FIELD(M2C_FIELD(arg0, void **, 0x120), s16 *, 0x40);
    M2C_FIELD(arg0, s32 *, 0x1B4) = (s32) M2C_FIELD(M2C_FIELD(arg0, void **, 0x120), s16 *, 0x42);
    M2C_FIELD(arg0, s32 *, 0x1B8) = (s32) M2C_FIELD(M2C_FIELD(arg0, void **, 0x120), s16 *, 0x44);
    M2C_FIELD(arg0, s32 *, 0x1C0) = (s32) ((s32) (M2C_FIELD(M2C_FIELD(arg0, void **, 0x120), s16 *, 0x30) * 0x3C) / (s32) lbl_80385AF4);
    M2C_FIELD(arg0, s32 *, 0x1C4) = (s32) ((s32) (M2C_FIELD(M2C_FIELD(arg0, void **, 0x120), s16 *, 0x32) * 0x3C) / (s32) lbl_80385AF4);
    M2C_FIELD(arg0, s32 *, 0x1C8) = (s32) ((s32) (M2C_FIELD(M2C_FIELD(arg0, void **, 0x120), s16 *, 0x34) * 0x3C) / (s32) lbl_80385AF4);
    var_f1 = M2C_FIELD(M2C_FIELD(arg0, void **, 0x120), f32 *, 0x3C);
    M2C_FIELD(arg0, f32 *, 0x19C) = var_f1;
    M2C_FIELD(arg0, f32 *, 0x228) = (f32) lbl_80389BA8;
    M2C_FIELD(arg0, f32 *, 0x238) = (f32) M2C_FIELD(M2C_FIELD(arg0, void **, 0x120), f32 *, 0x48);
    M2C_FIELD(arg0, f32 *, 0x23C) = (f32) M2C_FIELD(M2C_FIELD(arg0, void **, 0x120), f32 *, 0x4C);
    M2C_FIELD(arg0, f32 *, 0x240) = (f32) M2C_FIELD(M2C_FIELD(arg0, void **, 0x120), f32 *, 0x50);
    M2C_FIELD(arg0, f32 *, 0x244) = (f32) M2C_FIELD(M2C_FIELD(arg0, void **, 0x120), f32 *, 0x54);
    if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x153) == 4) {
        M2C_FIELD(arg0, s32 *, 0x248) = (s32) *((u8 *)&lbl_8025B8A0 + (M2C_FIELD(M2C_FIELD(arg0, void **, 0x120), s32 *, 0x6C) * 4));
        M2C_FIELD(arg0, s32 *, 0x24C) = (s32) *((u8 *)&lbl_8025B8A0 + (M2C_FIELD(M2C_FIELD(arg0, void **, 0x120), s32 *, 0x70) * 4));
        M2C_FIELD(arg0, s32 *, 0x250) = (s32) *((u8 *)&lbl_8025B8A0 + (M2C_FIELD(M2C_FIELD(arg0, void **, 0x120), s32 *, 0x74) * 4));
        M2C_FIELD(arg0, s32 *, 0x254) = (s32) *((u8 *)&lbl_8025B90C + (M2C_FIELD(M2C_FIELD(arg0, void **, 0x120), s32 *, 0x78) * 4));
        M2C_FIELD(arg0, s32 *, 0x258) = (s32) *((u8 *)&lbl_80385708 + (M2C_FIELD(M2C_FIELD(arg0, void **, 0x120), s32 *, 0x7C) * 4));
    } else {
        M2C_FIELD(arg0, s32 *, 0x248) = (s32) *((u8 *)&lbl_8025B8A0 + (M2C_FIELD(M2C_FIELD(arg0, void **, 0x120), s32 *, 0x58) * 4));
        M2C_FIELD(arg0, s32 *, 0x24C) = (s32) *((u8 *)&lbl_8025B8A0 + (M2C_FIELD(M2C_FIELD(arg0, void **, 0x120), s32 *, 0x5C) * 4));
        M2C_FIELD(arg0, s32 *, 0x250) = (s32) *((u8 *)&lbl_8025B8A0 + (M2C_FIELD(M2C_FIELD(arg0, void **, 0x120), s32 *, 0x60) * 4));
        M2C_FIELD(arg0, s32 *, 0x254) = (s32) *((u8 *)&lbl_8025B90C + (M2C_FIELD(M2C_FIELD(arg0, void **, 0x120), s32 *, 0x64) * 4));
        M2C_FIELD(arg0, s32 *, 0x258) = (s32) *((u8 *)&lbl_80385708 + (M2C_FIELD(M2C_FIELD(arg0, void **, 0x120), s32 *, 0x68) * 4));
    }
    var_r30 = 0;
    var_r31 = 0;
loop_16:
    temp_r4 = M2C_FIELD(M2C_FIELD(arg0, void **, 0x120), s32 *, 8);
    if (var_r30 < temp_r4) {
        temp_r4_2 = M2C_FIELD(arg0, void **, 0x124);
        temp_r29 = temp_r4_2 + var_r31;
        temp_r28 = temp_r4_2 + ((var_r30 + 1) * 0x50);
        if (var_r30 < (s32) (temp_r4 - 1)) {
            temp_f1 = M2C_FIELD(temp_r29, f32 *, 0x18);
            sp3C = temp_f1;
            temp_f4 = M2C_FIELD(temp_r29, f32 *, 0x1C);
            sp40 = temp_f4;
            temp_f5 = M2C_FIELD(temp_r29, f32 *, 0x20);
            sp44 = temp_f5;
            temp_f0 = M2C_FIELD(temp_r28, f32 *, 0xC);
            sp30 = temp_f0;
            temp_f1_2 = M2C_FIELD(temp_r28, f32 *, 0x10);
            temp_f2 = (temp_f1 + temp_f0) * lbl_80389BB0;
            sp34 = temp_f1_2;
            temp_f4_2 = M2C_FIELD(temp_r28, f32 *, 0x14);
            var_f1 = (temp_f4 + temp_f1_2) * lbl_80389BB0;
            sp38 = temp_f4_2;
            sp48 = temp_f2;
            temp_f0_2 = (temp_f5 + temp_f4_2) * lbl_80389BB0;
            sp4C = var_f1;
            sp50 = temp_f0_2;
            M2C_FIELD(temp_r29, f32 *, 0x24) = temp_f2;
            M2C_FIELD(temp_r29, f32 *, 0x28) = sp4C;
            M2C_FIELD(temp_r29, f32 *, 0x2C) = temp_f0_2;
            M2C_FIELD(temp_r28, f32 *, 0) = sp48;
            M2C_FIELD(temp_r28, f32 *, 4) = sp4C;
            M2C_FIELD(temp_r28, f32 *, 8) = temp_f0_2;
        }
        if (((s8) M2C_FIELD(arg0, u8 *, 0x1A0) != 0) && (var_r30 == (s32) (M2C_FIELD(M2C_FIELD(arg0, void **, 0x120), s32 *, 8) - 1))) {
            temp_f1_3 = M2C_FIELD(temp_r29, f32 *, 0x18);
            sp3C = temp_f1_3;
            temp_f4_3 = M2C_FIELD(temp_r29, f32 *, 0x1C);
            sp40 = temp_f4_3;
            temp_f5_2 = M2C_FIELD(temp_r29, f32 *, 0x20);
            sp44 = temp_f5_2;
            temp_f0_3 = M2C_FIELD(temp_r4_2, f32 *, 0xC);
            sp30 = temp_f0_3;
            temp_f1_4 = M2C_FIELD(temp_r4_2, f32 *, 0x10);
            temp_f2_2 = (temp_f1_3 + temp_f0_3) * lbl_80389BB0;
            sp34 = temp_f1_4;
            temp_f4_4 = M2C_FIELD(temp_r4_2, f32 *, 0x14);
            var_f1 = (temp_f1_4 + temp_f4_3) * lbl_80389BB0;
            sp38 = temp_f4_4;
            sp48 = temp_f2_2;
            temp_f0_4 = (temp_f5_2 + temp_f4_4) * lbl_80389BB0;
            sp4C = var_f1;
            sp50 = temp_f0_4;
            M2C_FIELD(temp_r29, f32 *, 0x24) = temp_f2_2;
            M2C_FIELD(temp_r29, f32 *, 0x28) = sp4C;
            M2C_FIELD(temp_r29, f32 *, 0x2C) = temp_f0_4;
            M2C_FIELD(temp_r4_2, f32 *, 0) = sp48;
            M2C_FIELD(temp_r4_2, f32 *, 4) = sp4C;
            M2C_FIELD(temp_r4_2, f32 *, 8) = temp_f0_4;
        }
        if (var_r30 == 0) {
            sp3C = M2C_FIELD(temp_r29, f32 *, 0);
            sp40 = M2C_FIELD(temp_r29, f32 *, 4);
            sp44 = M2C_FIELD(temp_r29, f32 *, 8);
            sp30 = M2C_FIELD(temp_r29, f32 *, 0xC);
            sp34 = M2C_FIELD(temp_r29, f32 *, 0x10);
            sp38 = M2C_FIELD(temp_r29, f32 *, 0x14);
            fn_8015E8A8(var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */));
            var_f1 = M2C_BITWISE(f32, fn_800F98F0((u32) &sp48, (u32) &sp20, M2C_BITWISE(f32, fn_8015E904(&sp48, &sp48))));
            M2C_FIELD(temp_r29, s16 *, 0x36) = (s16) sp20;
            M2C_FIELD(temp_r29, s16 *, 0x38) = (s16) sp24;
            M2C_FIELD(temp_r29, s16 *, 0x3A) = (s16) sp28;
        }
        if (var_r30 < (s32) (M2C_FIELD(M2C_FIELD(arg0, void **, 0x120), s32 *, 8) - 1)) {
            sp3C = M2C_FIELD(temp_r29, f32 *, 0x18);
            sp40 = M2C_FIELD(temp_r29, f32 *, 0x1C);
            sp44 = M2C_FIELD(temp_r29, f32 *, 0x20);
            sp30 = M2C_FIELD(temp_r28, f32 *, 0xC);
            sp34 = M2C_FIELD(temp_r28, f32 *, 0x10);
            sp38 = M2C_FIELD(temp_r28, f32 *, 0x14);
            fn_8015E8A8(var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */));
            var_f1 = M2C_BITWISE(f32, fn_800F98F0((u32) &sp48, (u32) &sp20, M2C_BITWISE(f32, fn_8015E904(&sp48, &sp48))));
            M2C_FIELD(temp_r28, s16 *, 0x36) = (s16) sp20;
            M2C_FIELD(temp_r29, s16 *, 0x3C) = (s16) sp20;
            M2C_FIELD(temp_r28, s16 *, 0x38) = (s16) sp24;
            M2C_FIELD(temp_r29, s16 *, 0x3E) = (s16) sp24;
            M2C_FIELD(temp_r28, s16 *, 0x3A) = (s16) sp28;
            M2C_FIELD(temp_r29, s16 *, 0x40) = (s16) sp28;
        }
        if (var_r30 == (s32) (M2C_FIELD(M2C_FIELD(arg0, void **, 0x120), s32 *, 8) - 1)) {
            sp3C = M2C_FIELD(temp_r29, f32 *, 0x18);
            sp40 = M2C_FIELD(temp_r29, f32 *, 0x1C);
            sp44 = M2C_FIELD(temp_r29, f32 *, 0x20);
            sp30 = M2C_FIELD(temp_r29, f32 *, 0x24);
            sp34 = M2C_FIELD(temp_r29, f32 *, 0x28);
            sp38 = M2C_FIELD(temp_r29, f32 *, 0x2C);
            fn_8015E8A8(var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */));
            var_f1 = M2C_BITWISE(f32, fn_800F98F0((u32) &sp48, (u32) &sp20, M2C_BITWISE(f32, fn_8015E904(&sp48, &sp48))));
            M2C_FIELD(temp_r29, s16 *, 0x3C) = (s16) sp20;
            M2C_FIELD(temp_r29, s16 *, 0x3E) = (s16) sp24;
            M2C_FIELD(temp_r29, s16 *, 0x40) = (s16) sp28;
        }
        var_r31 += 0x50;
        var_r30 += 1;
        goto loop_16;
    }
    fn_800F9378(arg0);
    M2C_FIELD(arg0, s32 *, 0x200) = (s32) M2C_FIELD(M2C_FIELD(arg0, void **, 0x120), s16 *, 0x40);
    M2C_FIELD(arg0, s32 *, 0x204) = (s32) M2C_FIELD(M2C_FIELD(arg0, void **, 0x120), s16 *, 0x42);
    M2C_FIELD(arg0, s32 *, 0x208) = (s32) M2C_FIELD(M2C_FIELD(arg0, void **, 0x120), s16 *, 0x44);
    M2C_FIELD(arg0, s32 *, 0x90) = (s32) M2C_FIELD(arg0, s32 *, 0x200);
    M2C_FIELD(arg0, s32 *, 0x94) = (s32) M2C_FIELD(arg0, s32 *, 0x204);
    M2C_FIELD(arg0, s32 *, 0x98) = (s32) M2C_FIELD(arg0, s32 *, 0x208);
    fn_8015D1C4();
    fn_8015D840(M2C_FIELD(arg0, f32 *, 0x80), M2C_FIELD(arg0, f32 *, 0x84), M2C_FIELD(arg0, f32 *, 0x88), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    sp10 = M2C_FIELD(arg0, s32 *, 0x200);
    sp14 = M2C_FIELD(arg0, s32 *, 0x204);
    sp18 = M2C_FIELD(arg0, s32 *, 0x208);
    fn_800FB840(&sp10);
    var_f1_2 = M2C_BITWISE(f32, fn_8015D25C(M2C_ERROR(/* Read from unset register $f1 */)));
    if ((s32) M2C_FIELD(arg0, s32 *, 0x254) != 0) {
        fn_800159AC(arg0 + 0xE0, arg0 + 0x40);
        var_f1_2 = M2C_BITWISE(f32, fn_80067D2C((u32) M2C_FIELD(arg0, s32 *, 0x254), arg0, 0U, arg0 + 0xE0, 0x17FFU));
    }
    lbl_803862D0 = lbl_80389BA8;
    temp_r0 = M2C_FIELD(arg0, u8 *, 0x1A0);
    switch ((s8) temp_r0) {                         /* irregular */
    default:
    case 1:
        var_r28 = 0;
loop_27:
        if (var_r28 < (s32) M2C_FIELD(M2C_FIELD(arg0, void **, 0x120), s32 *, 8)) {
            M2C_FIELD(arg0, s32 *, 0x20C) = var_r28;
            var_r28 += 1;
            lbl_803862D0 += M2C_BITWISE(f32, fn_800FA5C8(arg0 + 0x130, arg0 + 0x150, arg0 + 0x160, arg0 + 0x140, M2C_BITWISE(f32, fn_800F9378(arg0)), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)));
            goto loop_27;
        }
        M2C_FIELD(arg0, s32 *, 0x210) = (s32) ((lbl_80385AF8 * (lbl_803862D0 / ((lbl_80389BB8 * lbl_803862D4) / lbl_80389BBC))) + lbl_80389BB4);
        M2C_FIELD(arg0, f32 *, 0x228) = (f32) (lbl_803862D0 / (f32) M2C_FIELD(arg0, s32 *, 0x210));
        M2C_FIELD(arg0, s32 *, 0x20C) = (s32) M2C_FIELD(M2C_FIELD(arg0, void **, 0x120), s32 *, 0xC);
        M2C_FIELD(arg0, f32 *, 0x22C) = M2C_BITWISE(f32, fn_800FA5C8(arg0 + 0x130, arg0 + 0x150, arg0 + 0x160, arg0 + 0x140, M2C_BITWISE(f32, fn_800F9378(arg0)), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)));
        break;
    case 2:
        var_r29 = 0;
        temp_f30 = lbl_80389BB8;
        temp_f31 = lbl_80389BBC;
        var_r28_2 = 0;
loop_40:
        if (var_r29 < (s32) M2C_FIELD(M2C_FIELD(arg0, void **, 0x120), s32 *, 8)) {
            M2C_FIELD(arg0, s32 *, 0x20C) = var_r29;
            temp_r31 = M2C_FIELD(arg0, u8 **, 0x124) + var_r28_2;
            temp_r30 = temp_r31;
            fn_800F9378(arg0);
            M2C_FIELD(temp_r30, f32 *, 0x48) = M2C_BITWISE(f32, fn_800FA400(arg0 + 0x130, arg0 + 0x150, arg0 + 0x160, arg0 + 0x140, lbl_80389BB4, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)));
            temp_f6 = ((temp_f30 * M2C_FIELD(temp_r30, f32 *, 0x44)) / temp_f31) / lbl_80385AF8;
            if ((s32) (M2C_FIELD(arg0, s32 *, 0x20C) + 1) < (s32) M2C_FIELD(M2C_FIELD(arg0, void **, 0x120), s32 *, 8)) {
                var_r31_2 = temp_r31 + 0x50;
            } else {
                var_r31_2 = M2C_FIELD(arg0, void **, 0x124);
            }
            temp_f0_5 = ((temp_f30 * M2C_FIELD(var_r31_2, f32 *, 0x44)) / temp_f31) / lbl_80385AF8;
            if (temp_f6 != temp_f0_5) {
                temp_f5_3 = M2C_FIELD(temp_r30, f32 *, 0x48);
                var_r4 = 0;
loop_35:
                var_r4 += 1;
                temp_f0_6 = ((f32) var_r4 * (lbl_80389BB0 * (((temp_f0_5 * temp_f0_5) - (temp_f6 * temp_f6)) / (lbl_80389BC0 * temp_f5_3)) * (f32) var_r4)) + (temp_f6 * (f32) var_r4);
                M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
                if (temp_f0_6 != (lbl_80389BC4 * temp_f5_3)) {
                    if (var_r4 <= 0x3E8) {
                        goto loop_35;
                    }
                }
                M2C_FIELD(temp_r30, f32 *, 0x48) = temp_f0_6;
                M2C_FIELD(temp_r30, s32 *, 0x4C) = var_r4;
            } else {
                M2C_FIELD(temp_r30, s32 *, 0x4C) = (s32) (lbl_80389BB4 + (M2C_FIELD(temp_r30, f32 *, 0x48) / temp_f6));
            }
            var_r28_2 += 0x50;
            var_r29 += 1;
            goto loop_40;
        }
        M2C_FIELD(arg0, f32 *, 0x234) = (f32) lbl_80389BA8;
        M2C_FIELD(arg0, s32 *, 0x20C) = (s32) M2C_FIELD(M2C_FIELD(arg0, u8 **, 0x120), s32 *, 0xC);
        temp_r5 = M2C_FIELD(arg0, u8 **, 0x124) + (M2C_FIELD(arg0, s32 *, 0x20C) * 0x50);
        M2C_FIELD(arg0, f32 *, 0x1E8) = (f32) M2C_FIELD(temp_r5, s16 *, 0x42);
        if ((s16) M2C_FIELD(temp_r5, s16 *, 0x42) != 0) {
            M2C_FIELD(arg0, s32 *, 0x1EC) = 3;
        } else {
            M2C_FIELD(arg0, s32 *, 0x1EC) = 0;
        }
        M2C_FIELD(arg0, s32 *, 0x210) = (s32) M2C_FIELD(temp_r5, s32 *, 0x4C);
        M2C_FIELD(arg0, f32 *, 0x21C) = (f32) (((lbl_80389BB8 * M2C_FIELD(temp_r5, f32 *, 0x44)) / lbl_80389BBC) / lbl_80385AF8);
        if ((s32) (M2C_FIELD(arg0, s32 *, 0x20C) + 1) < (s32) M2C_FIELD(M2C_FIELD(arg0, void **, 0x120), s32 *, 8)) {
            var_r5 = temp_r5 + 0x50;
        } else {
            var_r5 = M2C_FIELD(arg0, void **, 0x124);
        }
        M2C_FIELD(arg0, f32 *, 0x220) = (f32) (((lbl_80389BB8 * M2C_FIELD(var_r5, f32 *, 0x44)) / lbl_80389BBC) / lbl_80385AF8);
        break;
    case 0:
        temp_f1_5 = M2C_BITWISE(f64, fn_8015ECE4(M2C_BITWISE(f32, fn_8015E8A8(var_f1_2, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */))), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */)));
        lbl_803862D0 = (f32) temp_f1_5;
        M2C_FIELD(arg0, s32 *, 0x210) = (s32) (lbl_80389BB4 + ((f32) temp_f1_5 / (((lbl_80389BB8 * lbl_803862D4) / lbl_80389BBC) / lbl_80385AF8)));
        break;
    }
    M2C_FIELD(arg0, s32 *, 0x214) = 0;
    temp_r3 = fn_800911D4(0x7DU, arg0 + 0x80, 0U, 0U, M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */), lbl_80389BB4, lbl_80389BA8);
    M2C_FIELD(arg0, s16 *, 0x2A0) = temp_r3;
    return (u32) temp_r3;
}
